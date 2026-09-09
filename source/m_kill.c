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


//@(#) - (s_parse.c:98) s_parse(): Read: ACAAA D ADAAE :irc.gotunix.net!evilicey (meep)

void m_kill (char *sBuf)
{
	User *myuserp;
	User *userp;
	Hostname *hostp;
	Server *serverp;
	Admin *adminp;
	Channel *channelp;
	ChanList *chanlistp;

	char *argv[4];

	LOG (MAINLOG, "[%s:%d:%s()]:  Starting KILL parser\n",
		__FILE__, __LINE__, __FUNCTION__);


	if (IsProtocolUndernet (config))
	{
		argv[0] = strtok(sBuf, " "); // Killer Nickname Numeric
		strtok(NULL, " ");
		argv[1] = strtok(NULL, " "); // Killed Nickname Numeric

		myuserp = findUser(config->uworld_nickname);
		if (!myuserp)
		{
			LOG (MAINLOG, "[%s:%d:%s()]:  Failed to find UWORLD nickname\n",
				__FILE__, __LINE__, __FUNCTION__);
			return ;
		}

		userp = findUserByNumeric(argv[1]);
		if (!userp)
		{
			LOG (MAINLOG, "[%s:%d:%s()]:  Received KILL for non-existant nick\n",
				__FILE__, __LINE__, __FUNCTION__);

			return ;
		}


		LOG (MAINLOG, "[%s:%d:%s()]:  Received KILL for nickname [%s]\n",
			__FILE__, __LINE__, __FUNCTION__, userp->nickname);


		// Check host list first.

		hostp = findHostname (userp->hostp->hostname);
		if (!hostp)
		{
			LOG (MAINLOG, "[%s:%d:%s()]:  Hostname [%s] not found\n",
				__FILE__, __LINE__, __FUNCTION__, userp->hostp->hostname);
		}
		else
		{
			if (hostp->numHosts > 1)
			{
				LOG (MAINLOG, "[%s:%d:%s()]:  Hostname [%s] found at [%p], lowering host count\n",
					__FILE__, __LINE__, __FUNCTION__, hostp->hostname, hostp->hostname);

				hostp->numHosts--;
			}
			else
			{
				LOG (MAINLOG, "[%s:%d:%s()]:  Deleting hostname [%s] found at [%p]\n",
					__FILE__, __LINE__, __FUNCTION__, hostp->hostname, 
					hostp->hostname);

				delHostname (hostp->hostname);
				status->numHosts--;
			}
		}

		serverp = findServerByNumeric(userp->server);
		if (!serverp)
		{
			LOG (MAINLOG, "[%s:%d:%s()]:  SERVER not found\n",
				__FILE__, __LINE__, __FUNCTION__);
			return ;
		}
	
		if (IsAdministrator(userp))
		{
			adminp = findAdmin (userp->adminp->nickname);
			if (IsAdminLogin (adminp))
			{
				DelAdminLogin (adminp);
			}
			DelAdministrator (userp);

			userp->adminp = NULL;
			adminp->userp = NULL;
		}
	

		serverp->numUsers--;
		status->numUsers--;


		if (IsOperator(userp))
		{
			serverp->numOpers--;
			status->numOpers--;
		}

		// Remove from channels.

		chanlistp = userp->chanhead;
		while (chanlistp)
		{
			channelp = chanlistp->channelp;
			delChannelNick (channelp, userp);
			delNickChannel (userp, channelp);
			chanlistp = chanlistp->next;
		}

		delUser (userp->nickname);

	}
	
	LOG (MAINLOG, "[%s:%d:%s()]:  Finishing KILL parser\n",
		__FILE__, __LINE__, __FUNCTION__);
}
