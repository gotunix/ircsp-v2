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
//  p_stats ()
//------------------------------------------------------------------------

//@(#) - (s_parse.c:101) s_parse(): Read: ACAAA R u :A


void m_stats (char *sBuf)
{
	LOG (MAINLOG, "[%s:%d:%s()]:  Starting STATS parser\n",
		__FILE__, __LINE__, __FUNCTION__);

	if (IsProtocolUndernet (config))
	{
		User *userp;
		Server *myserverp;

		char *argv[4];

		argv[0] = strtok(sBuf, " ");  // Nickname
		strtok(NULL, " "); // Command
		argv[1] = strtok(NULL, " "); // Stats Paramater


		myserverp = findServerByNumeric(config->server_numeric);

		userp = findUserByNumeric (argv[0]);
		if (!userp)
		{
			LOG (MAINLOG, "[%s:%d:%s()]:  Command received from non-existant user [Numeric: %s]\n",
				__FILE__, __LINE__, __FUNCTION__, argv[0]);
			return ;
		}

		if (!strcasecmp(argv[1], "U"))
		{
			int days, hours, mins, secs;
			time_t curtime, uptime;

			LOG (MAINLOG, "[%s:%d:%s()]:  UPTIME\n",
				__FILE__, __LINE__, __FUNCTION__);
	
			curtime = time(NULL);
			uptime = curtime - service->uptime;

			days = uptime/86400;
			hours = (uptime/3600)%24;
			mins = (uptime/60)%60;
			secs = uptime%60;

			ssprintf (s, 
				"%s O %s :\002%s\002 has been up for \002%d days, %d hours %d mins %d seconds\002\n", 
				myserverp->numeric, argv[0], config->server, days, hours, 
				mins, secs);
		}

		else if (!strcasecmp(argv[1], "M"))
		{
			ssprintf (s, 
				"%s O %s :MEMORY USAGE\n",
				myserverp->numeric, argv[0]);

			ssprintf (s,
				"%s O %s :Config - [%u]Bytes\n",
				myserverp->numeric, argv[0],
				sizeof(Config));

			ssprintf (s,
				"%s O %s :Nicknames [%d] - [%u]Bytes\n",
				myserverp->numeric, argv[0],
				status->numUsers, status->numUsers*sizeof(User));

			ssprintf (s,
				"%s O %s :Hostnames [%d] - [%u]Bytes\n",
				myserverp->numeric, argv[0],
				status->numHosts, status->numHosts*sizeof(Hostname));

			ssprintf (s,
				"%s O %s :Channels [%d] - [%u]Bytes\n",
				myserverp->numeric, argv[0],
				status->numChannels, status->numChannels*sizeof(Channel));

			ssprintf(s, 
				"%s O %s :Admins [%d] - [%u]Bytes\n",
				myserverp->numeric, argv[0],
				status->numAdmins, status->numAdmins*sizeof(Admin));

			ssprintf (s,
				"%s O %s :GLines [%d] - [%u]Bytes\n",
				myserverp->numeric, argv[0],
				status->numGlines, status->numGlines*sizeof(Gline));

			ssprintf (s,
				"%s O %s :Servers [%d] - [%u]Bytes\n",
				myserverp->numeric, argv[0],
				status->numServers, status->numServers*sizeof(Server));
		}
	}

	LOG (MAINLOG, "[%s:%d:%s()]:  Finished STATS parser\n",
		__FILE__, __LINE__, __FUNCTION__);
}
