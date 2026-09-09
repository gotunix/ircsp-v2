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

//  Socket(READ): ACAAA SQ irc2.gotunix.net 123688   2105 :irc1

void m_squit (char *sBuf)
{
	LOG (MAINLOG, "[%s:%d:%s()}:  Starting SQUIT parser\n",
		__FILE__, __LINE__, __FUNCTION__);

	if (IsProtocolUndernet (config))
	{
		Server *myserverp; // IRCSP Server
		Server *serverp;  // Squited Server
		Server *check;

		char *argv[2];

		strtok(sBuf, " ");
		strtok(NULL, " ");
		argv[0] = strtok(NULL, " ");

		myserverp = findServerByNumeric(config->server_numeric);
	
		serverp = findServer(argv[0]);
		if (!serverp)
		{
			LOG (MAINLOG, "[%s:%d:%s()]:  Received SQUIT for non-existant server [%s]\n",
				__FILE__, __LINE__, __FUNCTION__, serverp->name);
			return ;
		}

		// Check and see if there were any servers linked to argv[0]

		LOG (MAINLOG, "[%s:%d:%s()]:  SQUIT on server [%s] numeric [%s]\n",
			__FILE__, __LINE__, __FUNCTION__, serverp->name,
			serverp->numeric);

		for (check = serverHEAD; check; check = check->next)
		{
			if (!strcasecmp(check->uplink, serverp->numeric))
			{
				LOG (MAINLOG, "[%s:%d:%s()]:  Server [%s] had Server [%s] linked to it\n",
					__FILE__, __LINE__, __FUNCTION__, serverp->name, check->name);

				delUserByServer(check->numeric);
				delServer(check->name);
			}
		}

		delUserByServer(serverp->numeric);
		delServer(serverp->name);
	}


	LOG (MAINLOG, "[%s:%d:%s()]:  Finished SQUIT parser\n",
		__FILE__, __LINE__, __FUNCTION__);
}
