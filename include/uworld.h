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
#if !defined (__UWORLD_H__)
#define __UWORLD_H__

#define UWORLD_VERSION	"1.1.3 - PRERELEASE"

#define UW_NUM_CMDS 35


struct uworld_comtab
{
	char	command[20];
	int (*func)(int, char *[]);
	int minlevel;
	int minargs;
	int disabled;
	char *reason;
};


typedef struct _gline
{
	char		*mask;
	char		*reason;
	char		*setby;
	time_t	 setwhen;
	time_t	 expires;

	struct	_gline *next;
} Gline;

Gline *glineHEAD;

typedef struct _nickjupe
{
	char	*nickname;
	char	*reason;
	
	int	flags;
	
	struct _nickjupe *next;
} NickJupe;

NickJupe *nickjupeHEAD;


// Prototypes

extern	Gline		*addGline		(char *, time_t, time_t, char *, char *);
extern	Gline		*findGline		(char *);
extern	void		delGline		(char *);

extern	NickJupe	*addNickJupe		(char *, char *, int);
extern	NickJupe	*findNickJupe		(char *);
extern	void		delNickJupe		(char *);


extern	void		do_uworld		(char *);
extern	int		loadUWCmd		(void);
extern	int		writeUWCmd		(void);

extern	int		uw_loadCommand		(void);
extern	int		uw_saveCommand		(void);
extern	int		uw_loadGlineDB		(void);
extern	int		uw_saveGlineDB		(void);
extern	int		uw_loadNickJupe		(void);
extern	int		uw_saveNickJupe		(void);

// Level 0000 Commands

extern	int		uw_version		(int, char *[]);
extern	int		uw_help			(int, char *[]);
extern	int		uw_operlist		(int, char *[]);
extern	int		uw_verify		(int, char *[]);

// Level 0001 Commands

extern	int		uw_servlist		(int, char *[]);
extern	int		uw_nicklist		(int, char *[]);
extern	int		uw_hostlist		(int, char *[]);
extern	int		uw_adminlist		(int, char *[]);
extern	int		uw_glinelist		(int, char *[]);
extern	int		uw_chanlist		(int, char *[]);
extern	int		uw_uptime		(int, char *[]);
extern	int		uw_auth			(int, char *[]);
extern	int		uw_deauth		(int, char *[]);
extern	int		uw_banlist		(int, char *[]);
extern	int		uw_gline		(int, char *[]);
extern	int		uw_remgline		(int, char *[]);
extern	int		uw_whoison		(int, char *[]);
extern	int		uw_xlate		(int, char *[]);
extern	int		uw_whois		(int, char *[]);

// Level 0100 Commands

extern	int		uw_clearbans		(int, char *[]);
extern	int		uw_opermsg		(int, char *[]);
extern	int		uw_clearops		(int, char *[]);
extern	int		uw_opcom		(int, char *[]);
extern	int		uw_clearmodes		(int, char *[]);
extern	int		uw_scan			(int, char *[]);
extern	int		uw_mode			(int, char *[]);

// Level 0900 Commands

extern	int	uw_masskill		(int, char *[]);

// Level 1000 Commands


extern	int		uw_disablecmd		(int, char *[]);
extern	int		uw_enablecmd		(int, char *[]);
extern	int		uw_cmdlist		(int, char *[]);
extern	int		uw_save			(int, char *[]);
extern	int		uw_die			(int, char *[]);
extern	int		uw_restart		(int, char *[]);
extern	int		uw_rehash		(int, char *[]);
extern	int		uw_chlevel		(int, char *[]);

#endif // __UWORLD_H__
