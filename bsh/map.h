/* @(#)map.h	1.4 03/10/23 Copyright 1986-2003 J. Schilling */
/*
 *	Copyright (c) 1986-2003 J. Schilling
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

#define	rmap(c)		(maptab[c] && rxmap(c))

extern	unsigned char	maptab[];

extern	int	mapgetc(void);
extern	void	map_init(void);
extern	int	rxmap(int c);
extern	int	gmap(void);
extern	void	remap(void);
extern	BOOL	add_map(char *from, char *to, char *comment);
extern	BOOL	del_map(char *from);
extern	void	list_map(FILE *f);
