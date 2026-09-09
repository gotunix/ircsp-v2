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

//------------------------------------------------------------------------
// m_join ()
//
//
//  Note that only m_create or m_burst will call addChanel.
//
//  [NUM] J <#channel> <ts>
//------------------------------------------------------------------------





void m_join (char *sBuf)
{
	User *myuserp;
	User *userp;
	Channel *channelp;
	ChanList *chanlistp;
	NickList *nicklistp;

	char *argv[4];

	LOG (MAINLOG, "[%s:%d:%s()]:  Starting JOIN parser\n",
		__FILE__, __LINE__, __FUNCTION__);

	if (IsProtocolUndernet (config))
	{
		argv[0] = strtok(sBuf, " ");  // Nick Numeric
		strtok(NULL, " ");
		argv[1] = strtok(NULL, " ");  // Channel

		myuserp = findUser (config->uworld_nickname);
		if (!myuserp)
		{
			LOG (MAINLOG, "[%s:%d:%s()]:  Failed to locate UWORLD nickname\n",
				__FILE__, __LINE__, __FUNCTION__);
			return ;
		}

		userp = findUserByNumeric (argv[0]);
		if (!userp)
		{
			LOG (MAINLOG, "[%s:%d:%s()]:  Failed to locate USER nickname\n",
				__FILE__, __LINE__, __FUNCTION__);

			return ;
		}

		channelp = findChannel(argv[1]);
		if (!channelp)
		{
			LOG (MAINLOG, "[%s:%d:%s()]:  Channel [%s] was not found.  Creating\n",
				__FILE__, __LINE__, __FUNCTION__);

			channelp = addChannel (argv[1], 0, time(NULL), NULL, 0);
			nicklistp = addChannelNick (channelp, userp);
			chanlistp = addNickChannel (userp, channelp);
			nicklistp->flags |= IS_CHANOP;
			chanlistp->flags |= IS_CHANOP;

			return ;
		}
		else
		{
			LOG (MAINLOG, "[%s:%d:%s()]:  User has joined, adding to list\n",
				__FILE__, __LINE__, __FUNCTION__);

			nicklistp = addChannelNick (channelp, userp);
			chanlistp = addNickChannel (userp, channelp);

		}
	}
}
