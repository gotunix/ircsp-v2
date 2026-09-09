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
#include <stdarg.h>
#include <string.h>
#include <time.h>
#include <ctype.h>


#include "debug.h"
#include "socket.h"
#include "ircsp.h"
#include "conf.h"
#include "users.h"
#include "write.h"
#include "misc.h"
#include "macros.h"
#include "flags.h"
#include "uworld.h"
#include "log.h"


//
// ircsp_warning ()
//
//  Send out warning notices... 
//

void ircsp_warning (char *format, ...)
{
	User *myuserp;

	char buf[256];
	va_list msg;

	va_start(msg, format);
	vsprintf(buf, format, msg);

	myuserp = findUser (config->uworld_nickname);
	if (myuserp)
		ssprintf(s, "%s O %s :\002WARNING\002 - %s\n",
			myuserp->numeric, config->operchannel_name, buf);
}
	
//
// ircsp_notice ()
//
//  Send out notices
//

void ircsp_notice (char *format, ...)
{
	User *myuserp;

	char buf[256];
	va_list msg;

	va_start(msg, format);
	vsprintf(buf, format, msg);


	myuserp = findUser (config->uworld_nickname);

	if (config->operchannel_notice == 1)
	{
		if (myuserp)
		{
			ssprintf(s, 
				"%s O %s :\002NOTICE\002 - %s\n",
				myuserp->numeric, config->operchannel_name, buf);
		}
	}

	else if (config->operchannel_notice == 2)
	{
		if (myuserp)
		{
			ssprintf (s,
				"%s WA :\002NOTICE\002 - %s\n",
				config->server_numeric, buf);
		}
	}
}


//
// checkGline ()
//
//  Check for expired glines and remove them.

void checkGlines (void)
{
	Gline *glinep;
	time_t curtime;

	LOG (MAINLOG, "[%s:%d:%s()]:  Checking for expired glines\n",
		__FILE__, __LINE__, __FUNCTION__);

	curtime = time(NULL);

	for (glinep = glineHEAD; glinep; glinep = glinep->next)
	{
		if (glinep->expires < curtime)
		{
			LOG (MAINLOG, "[%s:%d:%s()]:  Removing expired GLINE for [%s]\n",
				__FILE__, __LINE__, __FUNCTION__, glinep->mask);
			ssprintf(s, "%s WA :Removing Expired GLINE for [%s]\n",
				config->server_numeric, glinep->mask);


			ssprintf(s, "%s GL * -%s %lu %lu\n",
				config->server_numeric, glinep->mask, (time(NULL) - 60), 
				time(NULL));

			delGline(glinep->mask);
		}
	}

	uw_saveGlineDB ();

	LOG (MAINLOG, "[%s:%d:%s()]:  Expired GLINEs removed\n",
		__FILE__, __LINE__, __FUNCTION__);
}


