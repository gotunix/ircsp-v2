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
#if !defined (__CONFIG_H__)
#define __CONFIG_H__

#define __CONFIG_FILE__	"conf/ircsp.conf"
#define __CONFIG_PATH__ "conf"

typedef struct _Config
{
	int		protocol;
	char		*server;
	char		*server_comment;
	char		*server_numeric;

	char		*uplink;
	int		 uplink_port;
	char		*uplink_pass;

	char		*uworld_nickname;
	char		*uworld_username;
	char		*uworld_hostname;
	char		*uworld_realname;
	char		*uworld_ircmodes;
	int		uworld_enable;

	char		*cserve_nickname;
	char		*cserve_username;
	char		*cserve_hostname;
	char		*cserve_realname;
	char		*cserve_ircmodes;
	int		cserve_enable;

	char		*nserve_nickname;
	char		*nserve_username;
	char		*nserve_hostname;
	char		*nserve_realname;
	char		*nserve_ircmodes;
	int		nserve_enable;

	char		*operchannel_name;
	char		*operchannel_modes;
	int		operchannel_notice;

	char		*debugchannel_name;
	char		*debugchannel_modes;

	char		*deny_message;
	
	
	char		*jupe_username;
	char		*jupe_hostname;
	char		*jupe_realname;
	char		*jupe_ircmodes;
	char		*jupe_database;


	int		fork;
	int		xPos;
	int		yPos;
	int		yyPos;

	int		 clone_warn;
	int		 clone_ban;

	char		*admin_db;	// Services Admin DB
	char		*gline_db;	// GLine DB
	char		*uw_cmddb;	// UWorld Command Levels

	int		 save_cycle;
	int		 gline_cycle;
	int		nick_cycle;

	int		 gline_auto_len;
} Config;

Config *config;


// Prototypes

extern int ircsp_loadConfig (void);
extern int ircsp_parseConfig (int, char *[]);

// Defines

#define CHANLEN 1024
#define NICKLEN 15
#define USERLEN 10
#define HOSTLEN 256
#define SERVLEN 1024
#define KEYLEN 28
#define PASSLEN 20
#define COMMLEN 2096

#endif // __CONFIG_H__

