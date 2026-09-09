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
#if !defined (__FLAGS_H__)
#define __FLAGS_H__

// Protocol Flags

#define		PROTOCOL_IS_UNDERNET	0x0001
#define		PROTOCOL_IS_DALNET	0x0002
#define		PROTOCOL_IS_EFNET	0x0004

// Nickname FLAGS

#define		NICK_IS_JUPE		0x0000000000001
#define		NICK_IS_OPER		0x0000000000002
#define		NICK_IS_ADMIN		0x0000000000004
#define		NICK_IS_SERVICE		0x0000000000008


// Server FLAGS

#define		SERVER_IN_BURST		0x0000000000001
#define		SERVER_IS_HUB		0x0000000000002
#define		SERVER_IS_MY_UPLINK	0x0000000000004
#define		SERVER_IS_JUPED		0x0000000000008


// Admin FLAGS

#define		ADMIN_LOGIN		0x0000000000001
#define		ADMIN_INMEM		0x0000000000002
#define		ADMIN_SUSPENDED		0x0000000000004


// Channel FLAGS

#define		CHANNEL_HAS_LIMIT	0x0000000000001
#define		CHANNEL_HAS_KEY		0x0000000000002
#define		CHANNEL_LOCKED		0x0000000000004


// NickList & ChanList FLAGS

#define		IS_CHANOP		0x0000000000001
#define		IS_CHANVOICE		0x0000000000002


// NickJUPE FLAGS

#define		JUPE_IS_CS		0x0000000000001
#define		JUPE_IS_NS		0x0000000000002
#define		JUPE_IS_UW		0x0000000000004

#endif // __FLAGS_H__
