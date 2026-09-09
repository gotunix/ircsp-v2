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
#if !defined (__USERS_H__)
#define __USERS_H__

typedef struct _user
{
	char		*nickname;
	char		*username;
	struct	_hostname		*hostp;
	char		*server;
	char		*numeric;
	int		 flags;
	time_t	 stamp;
	time_t	 lastsent;
	int		 numChans;
	int		 flood;

	int	nservice_kill;
	struct _chanlist *chanhead;
	struct _user *next;
	struct _admin *adminp;
} User;


User *userHEAD;


typedef struct _chanlist
{
	struct  _channel *channelp;
	int	flags;
	struct _chanlist *next;
} ChanList;


typedef struct _hostname
{
	char *hostname;
	int  numHosts;

	struct _hostname *next;
} Hostname;

Hostname *hostHEAD;


// Structures

typedef struct _admin
{
	char		*nickname;
	char		*hostmask;
	char		*password;
	int		 level;
	int		 flags;
	time_t	 lastseen;
	int		 suspended;
	int		 numHosts;

	struct	 _user *userp;
	struct	 _admin *next;
} Admin;

Admin *adminHEAD;

// Prototypes

extern	User		*addUser		(char *, char *, struct _hostname *, char *, char *, time_t);
extern	User		*findUser		(char *);
extern	User		*findUserByNumeric	(char *);
extern	void		delUser		(char *);
extern	void		delUserByServer	(char *);

extern	ChanList	*addNickChannel		(User *, struct _channel *);
extern	ChanList	*findNickChannel	(User *, struct _channel *);
extern	void		delNickChannel		(User *, struct _channel *);

extern	Hostname	*addHostname		(char *);
extern	Hostname	*findHostname		(char *);
extern	void		delHostname		(char *);

extern	int		loadAdminDB		(void);


extern	Admin		*addAdmin		(char *, int, char *, int, time_t, int, char *);
extern	Admin		*findAdmin		(char *);
extern	void		delAdmin		(char *);




#endif // __USERS_H__
