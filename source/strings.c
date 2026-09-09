// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 1995-2026 The IRCSP authors
// =============================================================================================== //
//                                                                                                 //
//                         /$$$$$$ /$$$$$$$   /$$$$$$   /$$$$$$  /$$$$$$$                          //
//                        |_  $$_/| $$__  $$ /$$__  $$ /$$__  $$| $$__  $$                         //
//                          | $$  | $$  \ $$| $$  \__/| $$  \__/| $$  \ $$                         //
//                          | $$  | $$$$$$$/| $$      |  $$$$$$ | $$$$$$$/                         //
//                          | $$  | $$__  $$| $$       \____  $$| $$____/                          //
//                          | $$  | $$  \ $$| $$    $$ /$$  \ $$| $$                               //
//                         /$$$$$$| $$  | $$|  $$$$$$/|  $$$$$$/| $$                               //
//                        |______/|__/  |__/ \______/  \______/ |__/                               //
//                                                                                                 //
// =============================================================================================== //
//              This program is free software: you can redistribute it and/or modify               //
//              it under the terms of the GNU General Public License as published by               //
//              the Free Software Foundation, either version 3 of the License, or                  //
//              (at your option) any later version.                                                //
//                                                                                                 //
//              This program is distributed in the hope that it will be useful,                    //
//              but WITHOUT ANY WARRANTY; without even the implied warranty of                     //
//              MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the                      //
//              GNU General Public License for more details.                                       //
//                                                                                                 //
//              You should have received a copy of the GNU General Public License                  //
//              along with this program.  If not, see <https://www.gnu.org/licenses/>.             //
// =============================================================================================== //
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdarg.h>
#include <signal.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <ctype.h>
#include <time.h>
#include <errno.h>
#include <netinet/in.h>


#include "conf.h"
#include "flags.h"
#include "users.h"
#include "macros.h"
#include "memory.h"
#include "numeric.h"
#include "m_create.h"
#include "m_kill.h"
#include "m_nick.h"
#include "m_ping.h"
#include "m_quit.h"
#include "m_squit.h"
#include "rehash.h"
#include "m_parse.h"
#include "synch.h"
#include "write.h"
#include "debug.h"
#include "ircsp.h"
#include "channels.h"
#include "servers.h"
#include "match.h"
#include "misc.h"
#include "m_burst.h"
#include "m_join.h"
#include "m_mode.h"
#include "m_part.h"
#include "m_privmsg.h"
#include "m_server.h"
#include "m_stats.h"
#include "socket.h"
#include "strings.h"
#include "uworld.h"

int isComment (const char *string)
{
	if ((string[0] == ';') || (string[0] == '#'))
	{
		return 1;
	}
	return 0;
}


int isBlank (const char *string)
{
	int i = 0;
	while (string[i])
	{
		if ((string[i] != ' ') && (string[i] != '\n') && (string[i] != '\t'))
		{
			return 0;
		}
		i++;
	}
	return 1;
}


char *lrange (char *tokenlist, int from)
{
	static char      token[1024];
	unsigned int	    curtok=1, tokenpos=0, curpos=0;

	while (curtok < from)
	{
		if (tokenlist[curpos++] == ' ')
			curtok++;
		else if ((tokenlist[curpos] == '\n') || (tokenlist[curpos] == '\0'))
			return NULL;
	}

	while ((tokenlist[curpos] != '\n') && 
	       (tokenlist[curpos] != '\0') &&
	       (tokenlist[curpos] != '\r'))
	{
		token[tokenpos++] = tokenlist[curpos++];
	}
	token[tokenpos] = '\0';
	return (char *)token;
}


/*
** Translate certain control characters into fields from the help
** files.
**
**     ^U       Nickname of UWorld
**     ^N	Nickname of NService
**     ^C	Nickname of CService
**     ^B       Bold.
*/

char *translate(char *inBuf, char *outBuf)
{
	int inBufPos = -1, outBufPos = -1;
	int pos = -1;
	int cmd;

//	char level[ 8 ];

	while(inBuf[ ++inBufPos ] != '\0')
	{
		if(inBuf[ inBufPos ] == '^')
		{
			switch(inBuf[ ++inBufPos ])
			{
				case 'U': // UWorld Nickname
					while(config->uworld_nickname[++pos] != '\0')
						outBuf[++outBufPos] = config->uworld_nickname[pos];
					break;

				case 'C': // CService Nickname
					while(config->cserve_nickname[++pos] != '\0')
						outBuf[++outBufPos] = config->cserve_nickname[pos];
					break;

				case 'N': // NService Nickname
					while(config->nserve_nickname[++pos] != '\0')
						outBuf[++outBufPos] = config->nserve_nickname[pos];
					break;

				case 'B': 
					outBuf[ ++outBufPos ] = '\002';
					break;
			}
		}
		else
			outBuf[ ++outBufPos ] = inBuf[ inBufPos ];
	}
	outBuf[ outBufPos ] = '\0';
	return outBuf;
}


char *token (char *tokenlist, int index)
{
	static char token[512];
	unsigned int curtok=1, curpos=0, tokenpos=0;

	while (curtok < index)
	{
		if (tokenlist[curpos++] == ' ')
		{
			curtok++;
		}
		if (tokenlist[curpos] == '\n')
		{
			return NULL;
		}
	}

	while ((tokenlist[curpos] != ' ')  && (tokenlist[curpos] != '\r') &&
		(tokenlist[curpos] != '\n') && (tokenlist[curpos] != '\0'))
	{
		token[tokenpos++] = tokenlist[curpos++];
	}

	token[tokenpos] = '\0';
	return (char *)token;
}


int tokenize (char *inlist, char sep)
{
	char outlist[ 1024 ];
	int  pos=0, num=1;

	while ((inlist[pos] != '\n') && (inlist[pos] != '\0'))
	{
		if (inlist[pos] == sep)
		{
			outlist[pos] = ' ';
			++num;
		}
		else
		{
			outlist[pos] = inlist[pos];
		}
		++pos;
	}

	outlist[pos] = '\0';

	strncpy(inlist, outlist, strlen(inlist));
	return num;
}

char *strtoupper(char *string)
{
	int i=0;
	while(i < strlen(string))
	{
		string[i] = toupper(string[i++]);
	}
	return string;
}

int numtokens(char *line)
{
	int pos=0, num_tok = 1;
	for (;pos<strlen(line); ++pos)
	{
		if (line[pos] == ' ')
		{
			num_tok += 1;
		}
	}

	return num_tok;
}

int strcascmp (char *in1, char *in2)
{
	unsigned int pos = 0;

	while((in1[pos] != '\n') && (in1[pos] != '\0'))
	{
		if (tolower(in1[pos]) != tolower(in2[pos]))
		{
			return 1;
		}
		++pos;
	}
	if (strlen(in1) == strlen(in2))
	{
		return 0;
	}
	else
	{
		return 1;
	}
}


char *chop (char *chopme)
{
	int x = strlen(chopme) - 1;

	if((chopme[ x ] == '\n') || (chopme[ x ] == '\r'))
	{
		chopme[ x ] = '\0';
	}

	return chopme;
}
   
