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
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <assert.h>

#include "ircsp.h"
#include "debug.h"
#include "ircsp.h"
#include "memory.h"
#include "log.h"

long runtime = 0;
long allocated = 0;


void ircsp_initmemory (void)
{
	runtime = allocated;

	LOG (MAINLOG, "[%s:%d:%s()]:  Memory initialized\n",
		__FILE__, __LINE__, __FUNCTION__);
}


void ircsp_showleaks (void)
{
	if (runtime >= 0 && (allocated - runtime) > 0)
	{
		LOG (MAINLOG, "[%s:%d:%s()]:  There were [%ld] bytes leaked on exit\n",
			__FILE__, __LINE__, __FUNCTION__, (allocated - runtime));
	}
	else
	{
		LOG (MAINLOG, "[%s:%d:%s()]:  There were [0] bytes leaked on exit\n",
			__FILE__, __LINE__, __FUNCTION__);
	}
}


void *ircsp_malloc (long size)
{
	MemBlock *mb;

	if (size == 0)
	{
		LOG (MAINLOG, "[%s:%d:%s()]:  Attempt to allocate [0 bytes]\n",
			__FILE__, __LINE__, __FUNCTION__);

		return NULL;
	}

	mb = malloc (size + sizeof(MemBlock));
	assert (mb != NULL);
	if (mb == NULL)
	{
		LOG (MAINLOG, "[%s:%d:%s()]:  Unable to allocate [%ld] bytes\n",
			__FILE__, __LINE__, __FUNCTION__, size);

		return NULL;
	}

	mb->size = size;
	mb->sig = SIGNATURE;
	mb->data = (void *)((char *)(mb) + sizeof(MemBlock));
	allocated += size;

	LOG (MAINLOG, "[%s:%d:%s()]:  Allocated [%ld] bytes at [%p]\n",
		__FILE__, __LINE__, __FUNCTION__, mb->size, mb->data);

	return mb->data; 
}


void *ircsp_calloc (long num, long size)
{
	MemBlock *mb;

	if (num == 0 || size == 0)
	{
		LOG (MAINLOG, "[%s:%d:%s()]:  Attempt to allocate [0 bytes]\n",
			__FILE__, __LINE__, __FUNCTION__);

		return NULL;
	}

	mb = malloc (num * size + sizeof(MemBlock));
	if (mb == NULL)
	{
		LOG (MAINLOG, "[%s:%d:%s()]:  Unable to allocate [%ld] bytes\n",
			__FILE__, __LINE__, __FUNCTION__, size);

		return NULL;
	}

	mb->size = num * size;
	mb->sig = SIGNATURE;
	mb->data = (void *)((char *)(mb) + sizeof(MemBlock));
	memset (mb->data, 0, num * size);
	allocated += mb->size;

	LOG (MAINLOG, "[%s:%d:%s()]:  Allocated [%ld] bytes at [%p]\n",
		__FILE__, __LINE__, __FUNCTION__, mb->size, mb->data);

	return mb->data;
}


void ircsp_free (void *ptr)
{
	MemBlock *mb;

	if (ptr == NULL)
	{
		LOG (MAINLOG, "[%s:%d:%s()]:  Attempt to free a NULL pointer\n",
			__FILE__, __LINE__, __FUNCTION__);

		return ;
	}

	mb = (MemBlock *)((char *)(ptr) - sizeof(MemBlock));
	if (mb->sig != SIGNATURE)
	{
		LOG (MAINLOG, "[%s:%d:%s()]:  Attempt to free an invalid pointer at [%p]\n",
			__FILE__, __LINE__, __FUNCTION__, mb->data);
	}

	allocated -= mb->size;

	LOG (MAINLOG, "[%s:%d:%s()]:  Released [%ld] bytes at [%p]\n",
		__FILE__, __LINE__, __FUNCTION__, mb->size, mb->data);

	mb->sig = FREE_SIGNATURE;
	free ((mb)); 
}
