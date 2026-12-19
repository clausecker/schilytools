/* @(#)librmt.h	1.24 18/06/09 Copyright 1995,1996,2000-2018 J. Schilling */
/*
 *	Prototypes for rmt client subroutines
 *
 *	Copyright (c) 1995,1996,2000-2018 J. Schilling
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

#ifndef	_SCHILY_LIBRMT_H
#define	_SCHILY_LIBRMT_H

#ifndef _SCHILY_MCONFIG_H
#include <schily/mconfig.h>
#endif
#ifndef	_SCHILY_TYPES_H
#include <schily/types.h>
#endif

#include <schily/rmtio.h>

#ifdef	__cplusplus
extern "C" {
#endif

/*
 * remote.c
 */
extern	void		rmtinit(int (*errmsgn)(int, const char *, ...),
					void (*eexit)(int));
extern	int		rmtdebug(int dlevel);
extern	const char	*rmtrmt(const char *rmt_name);
extern	const char	*rmtrsh(const char *rsh_name);
extern	char		*rmtfilename(char *name);
extern	char		*rmthostname(char *hostname, int hnsize,
					char *rmtspec);
extern	int		rmtgetconn(char *host, int trsize, int excode);
extern	int		rmtopen(int fd, char *fname, int fmode);
extern	int		rmtclose(int fd);
extern	int		rmtread(int fd, char *buf, int count);
extern	int		rmtwrite(int fd, char *buf, int count);
extern	off_t		rmtseek(int fd, off_t offset, int whence);
extern	int		rmtioctl(int fd, int cmd, int count);
#ifdef	MTWEOF
extern	int		rmtstatus(int fd, struct mtget *mtp);
#endif
extern	int		rmtxstatus(int fd, struct rmtget *mtp);
#ifdef	MTWEOF
extern	void		_rmtg2mtg(struct mtget *mtp, struct rmtget *rmtp);
extern	int		_mtg2rmtg(struct rmtget *rmtp, struct mtget *mtp);
#endif

#ifdef	__cplusplus
}
#endif

#endif	/* _SCHILY_LIBRMT_H */
