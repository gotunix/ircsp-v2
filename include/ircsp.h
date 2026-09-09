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
#if !defined (__IRCSP_H__)
#define __IRCSP_H__

#define		TRUE	1
#define		FALSE	0


typedef struct _service
{
	int		argc;
	char**		argv;
	pid_t		pid;
	uid_t		uid;
	uid_t		euid;
	time_t		uptime;
	int		connected;
	int		initial_burst;
	time_t		last_save_cycle;
	time_t		last_gline_cycle;
	time_t		last_nick_cycle;
	int		rehashing;
} Service;

Service *service;



typedef struct _status
{
	int		numUsers;
	int		numServers;
	int		numChannels;
	int		numOpers;
	int		numAdmins;
	int		numHosts;
	int		numGlines;
	int		numNumeric;
} Status;

Status *status;


// Prototypes

extern	void	ircsp_startup		(int, char *[]);
extern	void	ircsp_exit		(int, char *, char *);
extern	void	ircsp_panic		(char *);
extern	void	ircsp_login		(void);
extern	void	ircsp_spawnUW		(void);
extern	void	ircsp_spawnCS		(void);
extern	void	ircsp_spawnNS		(void);

extern	int	ircsp_signals		(void);
extern	void	ircsp_sighup		(int);
extern	void	ircsp_sigsegv		(int);
extern	void	ircsp_sigint		(int);
extern	void	ircsp_sigterm		(int);


#endif // __IRCSP_H__
