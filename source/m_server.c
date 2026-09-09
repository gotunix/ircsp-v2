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


void m_server (char *sBuf)
{
	LOG (MAINLOG, "[%s:%d:%s()]:  Starting SERVER parser\n",
		__FILE__, __LINE__, __FUNCTION__);


	if (IsProtocolUndernet (config))
	{
		Server *serverp;
		char *argv[2];
		char *server, *proto, uplink = '\0', *numeric, *num;
		int hops;
		time_t stamp;

		argv[0] = strtok(sBuf, " ");
		if (!strcasecmp(argv[0], "SERVER"))
		{
			LOG (MAINLOG, "[%s:%d:%s()]:  UPLINK SERVER\n",
				__FILE__, __LINE__, __FUNCTION__);

			server = strtok(NULL, " ");
			hops = atoi(strtok(NULL, " "));
			strtok(NULL, " ");
			stamp = atoi(strtok(NULL, " "));
			proto = strtok(NULL, " ");
		}
		else
		{
			LOG (MAINLOG, "[%s:%d:%s()]:  LEAF SERVER\n",
				__FILE__, __LINE__, __FUNCTION__);

			uplink = sBuf[0];
			strtok(NULL, " ");
			server = strtok(NULL, " ");
			hops = atoi(strtok(NULL, " "));
			strtok(NULL, " ");
			stamp = atoi(strtok(NULL, " "));
			proto = strtok(NULL, " ");
		}

		if ((!strcmp(proto, "J10")) && (!strcmp(proto, "P10")))
		{
			// SQUIT Server - Invalid Protocol
			return ;
		}

		numeric = strtok(NULL, " ");
		num = (char *)ircsp_calloc(1, 30);
		sprintf(num, "%c%c", numeric[0], numeric[1]);

		LOG (MAINLOG, "[%s:%d:%s()]:  Server [%s]  Protocol [%s]  Numeric [%s]  Uplink [%s]\n",
			__FILE__, __LINE__, __FUNCTION__, server, proto, num, argv[0]);

		serverp = addServer (server, num, stamp);

		if (uplink == '\0')
		{
			Server *myserverp;

			myserverp = findServer(config->server);

			strncpy(myserverp->uplink, num, strlen(num));
			serverp->flags |= SERVER_IS_MY_UPLINK;
		}
		else
		{
			strncpy(serverp->uplink, argv[0], strlen(argv[0]));
		}

		ircsp_free (num);
	}

	LOG (MAINLOG, "[%s:%d:%s()]:  Finished SERVER parser\n",
		__FILE__, __LINE__, __FUNCTION__);
}


