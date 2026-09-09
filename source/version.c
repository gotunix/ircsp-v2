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
#include "version.h"

#define BUILD   "564"

const char program_name[] = "IRCSP";
const char code_name[] = "Pheonix";
const char version_number[] = "1.0.02";
const char version_build[] = "build #" BUILD ", compiled Tue Aug  5 14:13:02 CDT 2014";


/* Look folks, please leave this INFO reply intact and unchanged.  If you do
 * have the urge to mention yourself, please simply add your name to the list.
 * The other people listed below have just as much right, if not more, to be
 * mentioned.  Leave everything else untouched.  Thanks.
 */

const char *info_text[] = {
	"IRCSP [Internet Relay Chat Service Package]",
	"Copyright (C) 1998 - 2009 GOTUNIX Networks",
	"           All rights reserved.",
	" ",
	"IRCSP is developed by Justin Ovens <jovens@gotunix.net>.",
	"Parts written by Anthony Soriano and others.",
	"IRCSP may be freely redistributed under the GNU",
	"General Public License, version 2 or later.",
	" ",
	"Many people have contributed to the ongoing development of",
	"IRCSP Particularly noteworthy contributors include:",
	"    Matt Holmes",
	"    Jim Johnson",
	"    Chris Olsen",
	"    Carsten Haitzler",
	"A full list of contributors and their contributions can be",
	"found in the AUTHORS file included in the IRCSP",
	"distribution archive.  Many thanks to all of them!",
	" ",
	"For more information and a list of distribution sites,",
	"please visit: http://justinovens.info/?Project=IRCSP",
	0
};
