/* @(#)limit.h	1.8 11/07/16 Copyright 1995-2008 J. Schilling */
/*
 * limit.c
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

extern	void	blimit(Argvec *vp, FILE **std, int flag);
extern	void	prtime(FILE **std, long sec, long usec);
extern	void	getpruself(struct rusage *prusage);
extern	void	getpruchld(struct rusage *prusage);
extern	void	btime(Argvec *vp, FILE **std, int flag);
extern	void	inittime(void);
extern	void	setstime(void);
extern	void	prtimes(FILE **std, struct rusage *prusage);
extern	void	rusagesub(struct rusage *pru1, struct rusage *pru2);
extern	void	rusageadd(struct rusage *pru1, struct rusage *pru2);

/*
 * in getrusage.c
 */
#ifndef	HAVE_GETRUSAGE
extern	int	getrusage(int who, struct rusage *rusage);
#endif
