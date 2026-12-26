/* @(#)mkstemp.c	1.2 14/05/15 Copyright 2011-2014 J. Schilling */
/*
 *	Copyright (c) 2011-2014 J. Schilling
 */
/*
 * The contents of this file are subject to the terms of the
 * Common Development and Distribution License, Version 1.0 only
 * (the "License").  You may not use this file except in compliance
 * with the License.
 *
 * See the file CDDL.Schily.txt in this distribution for details.
 * A copy of the CDDL is also available via the Internet at
 * http://www.opensource.org/licenses/cddl1.txt
 *
 * When distributing Covered Code, include this CDDL HEADER in each
 * file and include the License file CDDL.Schily.txt from this distribution.
 */

#include <schily/mconfig.h>
#include <schily/standard.h>
#include <schily/stdlib.h>
#include <schily/string.h>
#include <schily/unistd.h>
#include <schily/types.h>
#include <schily/time.h>
#include <schily/fcntl.h>
#include <schily/stat.h>
#include <schily/errno.h>

#ifndef	HAVE_MKSTEMP

#define	MKSTEMP_TRIES	100

EXPORT int
mkstemp(char *path)
{
	static const char	chars[] =
		"0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
	static unsigned long	seq = 0;
	unsigned long		val;
	size_t			len;
	char			*p;
	int			fd;
	int			i;
	int			tryno;
#if !defined(O_CREAT) || !defined(O_EXCL)
	struct stat		sb;
#endif

	if (path == NULL) {
		seterrno(EINVAL);
		return (-1);
	}
	len = strlen(path);
	if (len < 6 || strcmp(&path[len - 6], "XXXXXX") != 0) {
		seterrno(EINVAL);
		return (-1);
	}
	p = &path[len - 6];

	val = (unsigned long)time(NULL);
	val ^= ((unsigned long)getpid() << 16);
	val += ++seq;

	for (tryno = 0; tryno < MKSTEMP_TRIES; tryno++) {
		for (i = 0; i < 6; i++) {
			/*
			 * Classic ANSI C / POSIX.1-2001 example LCG;
			 * use upper bits to avoid low-bit periodicity.
			 */
			val = val * 1103515245UL + 12345UL;
			p[i] = chars[(val >> 16) % (sizeof (chars) - 1)];
		}

#if defined(O_CREAT) && defined(O_EXCL)
		fd = open(path, O_CREAT|O_EXCL|O_RDWR|O_BINARY, S_IRUSR|S_IWUSR);
		if (fd >= 0)
			return (fd);
		if (geterrno() != EEXIST)
			return (-1);
#else
		if (stat(path, &sb) == 0) {
			/* Already exists; try another name. */
		} else if (geterrno() != ENOENT) {
			return (-1);
		} else {
#ifdef	O_CREAT
			fd = open(path, O_CREAT|O_TRUNC|O_RDWR|O_BINARY,
							S_IRUSR|S_IWUSR);
#else
			fd = creat(path, S_IRUSR|S_IWUSR);
			if (fd >= 0) {
				close(fd);
				fd = open(path, O_RDWR|O_BINARY);
			}
#endif
			return (fd);
		}
#endif
	}

	seterrno(EEXIST);
	return (-1);
}
#endif
