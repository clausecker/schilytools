/* @(#)btab.h	1.11 08/03/27 Copyright 1986-2008 J. Schilling */
/*
 *	Copyright (c) 1986-2008 J. Schilling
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

typedef struct {
	char	*b_name;
	int	b_argc;
	void	(*b_func)(Argvec * vp, FILE ** std, int flag);
	char	*b_help;
} btab;

extern btab	bitab[];
extern int	n_builtin;

/*
 * alias.c
 */
extern	void	balias(Argvec * vp, FILE ** std, int flag);
extern	void	bunalias(Argvec * vp, FILE ** std, int flag);

/*
 * builtin.c
 */
extern	void	wrong_args(Argvec * vp, FILE ** std);
extern	void	unimplemented(Argvec * vp, FILE ** std);
extern	BOOL	busage(Argvec * vp, FILE ** std);
extern	BOOL	toint(FILE **std, char *s, int *i);
extern	void	bnallo(Argvec * vp, FILE ** std, int flag);
extern	void	bdummy(Argvec * vp, FILE ** std, int flag);
extern	void	bsetcmd(Argvec * vp, FILE ** std, int flag);
extern	void	bunset(Argvec * vp, FILE ** std, int flag);
extern	void	bsetenv(Argvec * vp, FILE ** std, int flag);
extern	void	bunsetenv(Argvec * vp, FILE ** std, int flag);
extern	void	bconcat(Argvec * vp, FILE ** std, int flag);
extern	void	bmap(Argvec * vp, FILE ** std, int flag);
extern	void	bunmap(Argvec * vp, FILE ** std, int flag);
extern	void	bexit(Argvec * vp, FILE ** std, int flag);
extern	void	beval(Argvec * vp, FILE ** std, int flag);
extern	void	bdo(Argvec * vp, FILE ** std, int flag);
extern	void	benv(Argvec * vp, FILE ** std, int flag);
extern	void	bwait(Argvec * vp, FILE ** std, int flag);
extern	void	bkill(Argvec * vp, FILE ** std, int flag);
extern	void	bsuspend(Argvec * vp, FILE ** std, int flag);
extern	void	bresume(Argvec * vp, FILE ** std, int flag);
extern	void	bfg(Argvec * vp, FILE ** std, int flag);
extern	void	bpgrp(Argvec * vp, FILE ** std, int flag);
extern	void	bsync(Argvec * vp, FILE ** std, int flag);
extern	void	bumask(Argvec * vp, FILE ** std, int flag);
extern	void	bsetmask(Argvec * vp, FILE ** std, int flag);
extern	void	blogout(Argvec * vp, FILE ** std, int flag);
extern	void	becho(Argvec * vp, FILE ** std, int flag);
extern	void	bshift(Argvec * vp, FILE ** std, int flag);
extern	void	bremap(Argvec * vp, FILE ** std, int flag);
#ifdef	INTERACTIVE
extern	void	bsavehist(Argvec * vp, FILE ** std, int flag);
#endif
extern	void	bhistory(Argvec * vp, FILE ** std, int flag);
extern	void	bsource(Argvec * vp, FILE ** std, int flag);
extern	void	brepeat(Argvec * vp, FILE ** std, int flag);
extern	void	bexec(Argvec * vp, FILE ** std, int flag);
extern	void	blogin(Argvec * vp, FILE ** std, int flag);
extern	void	berrstr(Argvec * vp, FILE ** std, int flag);
extern	void	btype(Argvec * vp, FILE ** std, int flag);
extern	void	btrue(Argvec * vp, FILE ** std, int flag);
extern	void	bfalse(Argvec * vp, FILE ** std, int flag);
#ifdef	DO_FIND
extern	void	bfind(Argvec * vp, FILE ** std, int flag);
#endif
extern	BOOL	builtin(Argvec * vp, FILE ** std, int flag);

/*
 * call.c
 */
extern	void	bsignal(Argvec * vp, FILE ** std, int flag);
extern	void	bfunc(Argvec * vp, FILE ** std, int flag);
extern	void	breturn(Argvec * vp, FILE ** std, int flag);

/*
 * cond.c
 */
extern	void	bif(Argvec * vp, FILE ** std, int flag);
extern	void	bfor(Argvec * vp, FILE ** std, int flag);
extern	void	bloop(Argvec * vp, FILE ** std, int flag);
extern	void	bread(Argvec * vp, FILE ** std, int flag);
extern	void	bswitch(Argvec * vp, FILE ** std, int flag);

/*
 * dirs.c
 */
extern	void	bpwd(Argvec * vp, FILE ** std, int flag);
extern	void	bdirs(Argvec * vp, FILE ** std, int flag);
extern	void	bcd(Argvec * vp, FILE ** std, int flag);

/*
 * test.c
 */
extern	void	bcompute(Argvec * vp, FILE ** std, int flag);
extern	void	btest(Argvec * vp, FILE ** std, int flag);
extern	void	bexpr(Argvec * vp, FILE ** std, int flag);

/*
 * idops.c
 */
#ifdef	DO_SUID
extern	void	bsuid(Argvec * vp, FILE ** std, int flag);
#endif

/*
 * limit.c
 */
extern	void	blimit(Argvec * vp, FILE ** std, int flag);
extern	void	btime(Argvec * vp, FILE ** std, int flag);
