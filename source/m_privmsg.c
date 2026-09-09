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
#include "log.h"


//@(#) - (s_parse.c:101) s_parse(): Read: ACAAA P AEA :hi

void m_privmsg (char *sBuf)
{
	LOG (MAINLOG, "[%s:%d:%s()]:  Starting PRIVMSG parser\n",
		__FILE__, __LINE__, __FUNCTION__);

	if (IsProtocolUndernet (config))
	{
		User *userp;
		User *myuserp;

		if (token(sBuf, 3)[0] == '#')
		{
			LOG (MAINLOG, "[%s:%d:%s()]:  Channel message ignored\n",
				__FILE__, __LINE__, __FUNCTION__);
			return ;
		}

		myuserp = findUserByNumeric(token(sBuf, 3));	
		if (!myuserp)
		{
			LOG (MAINLOG, "[%s:%d:%s()]:  Failed to find receiver by NUMERIC [%s]\n",
				__FILE__, __LINE__, __FUNCTION__, token(sBuf, 3));
			return ;
		}

		userp = findUserByNumeric(token(sBuf, 1));
		if (!userp)
		{
			LOG (MAINLOG, "[%s:%d:%s()]:  Failed to find sender by NUMERIC [%s]\n",
				__FILE__, __LINE__, __FUNCTION__, token(sBuf, 1));
			return ;
		}

		if (IsNickJupe(myuserp))
		{
			NickJupe *njupep;
	
			njupep = findNickJupe(myuserp->nickname);
			
			if (IsJupeUW(njupep))
			{
				do_uworld(sBuf);
			}
			else
			{
				ssprintf (s,
					"%s O %s :%s\n",
					myuserp->numeric, userp->numeric, njupep->reason);
			}
		}

		if (!strcasecmp(myuserp->nickname, config->uworld_nickname))
		{
			LOG (MAINLOG, "[%s:%d:%s()]:  UWORLD PRIVMSG\n",
				__FILE__, __LINE__, __FUNCTION__);

			do_uworld(sBuf);
		}

		else if (!strcasecmp(myuserp->nickname, config->cserve_nickname))
		{
			LOG (MAINLOG, "[%s:%d:%s()]:  CSERVICE PRIVMSG\n",
				__FILE__, __LINE__, __FUNCTION__);
		} 

		else if (!strcasecmp(myuserp->nickname, config->nserve_nickname))
		{
			LOG (MAINLOG, "[%s:%d:%s()]:  NSERVICE PRIVMSG\n",
				__FILE__, __LINE__, __FUNCTION__);
		}
	}

	LOG (MAINLOG, "[%s:%d:%s()]:  Finished PRIVMSG parser\n",
		__FILE__, __LINE__, __FUNCTION__);
}
