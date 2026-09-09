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
// ircsp_rehash ()
//
//  Signal HUP Handler
//
//  Lets drop all glines and admins from memory, reload them from db, and
//  eventually do the same with our config file. however
//  some config options will require a restart.
//------------------------------------------------------------------------


void ircsp_rehash (void)
{
	User *myuserp;
	User *userp;
	Admin *adminp;
	Gline *glinep;

	LOG (MAINLOG, "[%s:%d:%s()]:  Signal HUP (Rehash) received from SHELL\n",
		__FILE__, __LINE__, __FUNCTION__);


	// This shouldn't be an issue but lets make sure we are connected
	// and that we are already done with our initial burst.

	if (service->connected)
	{
		if (service->initial_burst)
		{
			myuserp = findUser (config->uworld_nickname);
			if (!myuserp)
			{
				LOG (MAINLOG, "[%s:%d:%s()]:  Failed to find UWORLD nickname\n",
					__FILE__, __LINE__, __FUNCTION__);
				return ;
			}

			ircsp_notice (
				"@(#) - (%s:%d) %s():  Signal HUP Received.  (Rehashing)\n",
				__FILE__, __LINE__, __FUNCTION__);

			service->rehashing = 1;

			// Remove Admins from memory and sent out a notice

			for (adminp = adminHEAD; adminp; adminp = adminp->next)
			{
				if (IsAdminLogin(adminp))
				{
					userp = findUser(adminp->userp->nickname);

					ssprintf(s, 
						"%s O %s :\002NOTICE\002 - IRCSP is REHASHING - You will have to re-authenticate\n",
						myuserp->numeric, userp->numeric);

					userp->adminp = NULL;
					adminp->userp = NULL;

					DelAdminLogin (adminp);
					DelAdministrator (userp);
				}
				delAdmin (adminp->nickname);
			}

			// Remove GLINES from memory

			for (glinep = glineHEAD; glinep; glinep = glinep->next)
			{
				delGline (glinep->mask);
			}

			// Reload Administrators from DB

			loadAdminDB ();

			// Reload GLINES from DB

			uw_loadGlineDB ();

			// Sync !

			synch ();

			service->rehashing = 0;
		}
	}

	LOG (MAINLOG, "[%s:%d:%s()]:  End of signal HUP\n",
		__FILE__, __LINE__, __FUNCTION__);
}
