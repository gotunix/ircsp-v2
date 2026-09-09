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
#if !defined (__MACROS_H__)
#define __MACROS_H__

// Config Macros

#define		IsProtocolUndernet(x)		((x)->protocol & PROTOCOL_IS_UNDERNET)
#define		SetProtocolUndernet(x)		((x)->protocol |= PROTOCOL_IS_UNDERNET)

#define		IsProtocolDalnet(x)		((x)->protocol & PROTOCOL_IS_DALNET)
#define		SetProtocolDalnet(x)		((x)->protocol |= PROTOCOL_IS_DALNET)

#define		IsProtocolEfnet(x)		((x)->protocol & PROTOCOL_IS_EFNET)
#define		SetProtocolEfnet(x)		((x)->protocol |= PROTOCOL_IS_EFNET)



// Nickname

#define IsOperator(x)				((x)->flags & NICK_IS_OPER)
#define SetOperator(x)				((x)->flags |= NICK_IS_OPER)
#define DelOperator(x)				((x)->flags &= ~NICK_IS_OPER)

#define SetService(x)				((x)->flags |= NICK_IS_SERVICE)
#define IsService(x)				((x)->flags & NICK_IS_SERVICE)
#define DelService(x)				((x)->flags &= ~NICK_IS_SERVICE)

#define SetAdministrator(x)			((x)->flags |= NICK_IS_ADMIN)
#define IsAdministrator(x)			((x)->flags & NICK_IS_ADMIN)
#define DelAdministrator(x)			((x)->flags &= ~NICK_IS_ADMIN)


#define SetNickJupe(x)				((x)->flags |= NICK_IS_JUPE)
#define IsNickJupe(x)				((x)->flags & NICK_IS_JUPE)
#define DelNickJupe(x)				((x)->flags &= ~NICK_IS_JUPE)
// Admin

#define SetAdminSuspended(x)			((x)->flags |= ADMIN_SUSPENDED)
#define IsAdminSuspended(x)			((x)->flags & ADMIN_SUSPENDED)
#define DelAdminSuspended(x)			((x)->flags &= ~ADMIN_SUSPENDED)

#define SetAdminLogin(x)			((x)->flags |= ADMIN_LOGIN)
#define IsAdminLogin(x)				((x)->flags & ADMIN_LOGIN)
#define DelAdminLogin(x)			((x)->flags &= ~ADMIN_LOGIN)


// Channel

#define SetChannelOp(x)				((x)->flags |= IS_CHANOP)
#define IsChannelOp(x)				((x)->flags & IS_CHANOP)
#define DelChannelOp(x)				((x)->flags &= ~IS_CHANOP)

#define SetChannelVoice(x)			((x)->flags |= IS_CHANVOICE)
#define IsChannelVoice(x)			((x)->flags & IS_CHANVOICE)
#define DelChannelVoice(x)			((x)->flags &= ~IS_CHANVOICE)

// Nick Service

#define	SetNServAuth(x)				((x)->flags |= NICK_IS_REGISTERED)
#define IsNServAuth(x)				((x)->flags & NICK_IS_REGISTERED)
#define DelNServAuth(x)				((x)->flags &= ~NICK_IS_REGISTERED)


// Jupe Flags


#define		IsJupeCS(x)			((x)->flags & JUPE_IS_CS)
#define		IsJupeNS(x)			((x)->flags & JUPE_IS_NS)
#define		IsJupeUW(x)			((x)->flags & JUPE_IS_UW)


#endif // __MACROS_H__
