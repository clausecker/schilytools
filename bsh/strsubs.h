/* @(#)strsubs.h	1.8 04/06/18 Copyright 1986-2004 J. Schilling */
/*
 *	header for string support routines
 *
 *	Copyright (c) 1986-2004 J. Schilling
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

extern	char	*makestr(char *s);
extern	char	*concat(char *, ...);
extern	char	*concatv(char **s);
extern	int	streql(const char *s1, const char *s2);
extern	int	streqln(char *s1, char *s2, int n);
extern	char	*strindex(char *x, char *y);
extern	int	strbeg(char *x, char *y);
extern	int	wordeql(char *s1, char *s2);
extern	char	*quote_string(char *s, char *spec);
extern	char	*pretty_string(unsigned char *s);
extern	char	*fbasename(char *n);
