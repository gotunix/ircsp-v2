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
#if !defined (CHANNELS_H__)
#define __CHANNELS_H__

// Structures

typedef struct _channel
{
	char		*name;
	char		*key;

	int		 flags;
	int		 limit;
	time_t	 created;

	int		 numBans;
	int		 numUsers;

	struct _ban *banhead;
	struct _nicklist *nickhead;
	struct _channel *next;
} Channel;



typedef struct _nicklist
{
	struct 	_user *userp;
	int	flags;
	struct _nicklist *next;
} NickList;


typedef struct _ban
{
		char		*mask;
		struct	_ban	*next;
} Ban;

Channel *channelHEAD;


// Prototypes

extern	Channel		*addChannel		(char *, int, time_t, char *, int);
extern	Channel		*findChannel		(char *);
extern	void		delChannel		(char *);


extern	NickList *addChannelNick (struct _channel *channelp, struct _user *userp);
extern	NickList *findChannelNick (struct _channel *channelp, struct _user *userp);
extern	void delChannelNick (struct _channel *channelp, struct _user *userp);



extern	Ban		*addChannelBan		(Channel *, char *);
extern	Ban		*findChannelBan		(Channel *, char *);
extern	void		delChannelBan		(Channel *, char *);


#endif // __CHANNELS_H__
