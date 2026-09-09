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
#include <unistd.h>

#include "log.h"

void	LOG	(FILE *, char *, ...);
void	ERROR	(int, char *, int);


//------------------------------------------------------------------------
// LOG ()
//
//------------------------------------------------------------------------


void LOG (FILE *logfile, char *format, ...)
{
	char buf[256], entry[256];
	va_list msg;
	time_t logtime;

	va_start (msg, format);
	vsprintf (buf, format, msg);

	time (&logtime);
	sprintf (entry, "[%s] %s", lrange(ctime(&logtime), 1), buf);

	fprintf (logfile, "%s", entry);
	fflush (logfile);
}


//------------------------------------------------------------------------
// ERROR ()
//
//------------------------------------------------------------------------

void ERROR (int errNum, char *errMsg, int fatal)
{
	if (fatal)
	{
		LOG (MAINLOG, "[%s:%d:%s()]:  FATAL ERROR(%d): %s", 
			__FILE__, __LINE__, __FUNCTION__, errNum, errMsg);
		ircsp_panic (errMsg);
	}
	else
	{
		LOG (MAINLOG, "[%s:%d:%s()]:  ERROR(%d): %s\n",
			__FILE__, __LINE__, __FUNCTION__, errNum, errMsg);
	}
}
