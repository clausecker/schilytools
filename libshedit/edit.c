/* @(#)edit.c	1.40 19/04/27 Copyright 2006-2019 J. Schilling */
#include <schily/mconfig.h>
#ifndef lint
static	UConst char sccsid[] =
	"@(#)edit.c	1.40 19/04/27 Copyright 2006-2019 J. Schilling";
#endif
/*
 *	Copyright (c) 2006-2019 J. Schilling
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

#include <schily/unistd.h>
#include <schily/varargs.h>
#include <schily/fcntl.h>
#include <schily/stat.h>
#include <schily/stdio.h>
#include "bsh.h"
#include "strsubs.h"
#include <schily/fstream.h>
#include <schily/shedit.h>
#define	toint		shell_toint

LOCAL fstream	*instrm = (fstream *) NULL;	/* Aliasexpanded input stream */
LOCAL fstream	*rawstrm = (fstream *) NULL;	/* Unexpanded input stream */

LOCAL	void	einit(void);
LOCAL	int	readchar(fstream *fsp);
EXPORT	int	shedit_egetc(void);
EXPORT	int	shedit_getdelim(void);
EXPORT	void	shedit_treset(void);
EXPORT	void	shedit_bhist(int **ctlcpp);
EXPORT	void	shedit_bshist(int **ctlcpp);
LOCAL	int	lstatat(char *name, struct stat *buf, int flag);

/*
 * Set up file from where the inout should be read,
 * returns the old FILE * value.
 */
EXPORT FILE *
setinput(FILE *f)
{
	if (rawstrm == (fstream *) NULL)
		rawstrm = mkfstream(f,
				(fstr_fun)0, readchar, (fstr_efun)berror);
	else
		f = fssetfile(rawstrm, f);

	if (instrm == (fstream *) NULL)			/* Pfusch in sgetc */
		instrm = mkfstream((FILE *)rawstrm,
				NULL, (fstr_rfun)0, (fstr_efun)berror);
	return (f);
}

extern  char    **environ;
extern	int	delim;
extern	int	prompt;
extern	char	*inithome;

#ifndef	LIB_SHEDIT
int
main(int ac, char *av[], char *ev[])
{
	editloop();
}
#endif

LOCAL	int	__init;

LOCAL void
einit(void)
{
	char	*p;
	FILE	*f;

	gstd[0] = stdin;
	gstd[1] = stdout;
	gstd[2] = stderr;
	evarray = environ;

	p = getcurenv("HOME");
	if (p)
		inithome = p;

	/*
	 * Use stdin only as a fallback if the input was not yet set.
	 */
	f = setinput(stdin);
	if (f != stdin)
		setinput(f);
	init_input();
	read_init_history();
	__init = TRUE;
}

LOCAL int
readchar(register fstream *fsp)
{
#ifdef	INTERACTIVE
extern	int	ttyflg;
extern	int	prflg;

	prflg = ttyflg = isatty(fdown(fsp->fstr_file));
	pushline(get_line(prompt++, fsp->fstr_file));
	return (fsgetc(fsp));
#else
	return (getc(fsp->fstr_file));	/* read from FILE */
#endif
}

EXPORT int
shedit_egetc(void)
{
	if (!__init)
		einit();
	return (fsgetc(rawstrm));
}

EXPORT size_t
shedit_getlen(void)
{
	if (!__init)
		einit();
	return (fsgetlen(rawstrm));
}

EXPORT int
shedit_getdelim(void)
{
	return (delim);
}

#ifndef	LIB_SHEDIT
int
editloop(void)
{
	int	c;
	int	i = 0;

	while (c = shedit_egetc()) {
		printf("%c %o\n", c, c);
		if (c == '\r' || c == '\n') {
			printf("prompt %d\n", prompt);
			prompt = 0;
		}
	if (++i > 100)
		break;
	}
	exitbsh(0);
	return (0);
}
#endif

EXPORT BOOL
toint(FILE *std[], char *s, int *i)
{
	if (*s == '\0' || *astoi(s, i)) {
		fprintf(std[2], "Not a number: %s.\n", s);
		ex_status = 1;
		return (FALSE);
	}
	return (TRUE);
}

char *
myhome(void)
{
	return (makestr(inithome));
}

/* VARARGS1 */
EXPORT int
berror(const char *s, ...)
{
	va_list	args;
	int	ret;

	va_start(args, s);
	ret = fprintf(stderr, "%r\n", s, args);
	va_end(args);
	(void) fflush(stderr);
	return (ret);
}


#if defined(__BEOS__) || defined(__HAIKU__)
#define	silent_error(e)		((e) < 0 && (e) >= -1024)
#else
#define	silent_error(e)		((e) < 0)
#endif

EXPORT char *
errstr(int err)
{
	static	char	errbuf[12];
	char	*estr;

	if (silent_error(err)) {
		return ("");
	} else {
		estr = errmsgstr(err);
		if (estr == NULL) {
			sprintf(errbuf, "%d", err);
			estr = errbuf;
		}
		return (estr);
	}
}

/*
 * Push back a complete line
 */
EXPORT void
pushline(char *s)
{
	if (s && rawstrm != (fstream *) NULL) {
		fspushcha(rawstrm, delim);
		fspushstr(rawstrm, s);
	}
}

/*
 * Check the current environment array against name and tval.
 */
EXPORT BOOL
ev_eql(char *name, char *tval)
{
	char	*val;

	if ((val = getcurenv(name)) != NULL)
		return (streql(val, tval));
	return (FALSE);
}

EXPORT BOOL
is_dir(char *name)
{
	struct	stat	buf;

	if (lstatat(name, &buf, 0) < 0)
		return (FALSE);

	return ((buf.st_mode & S_IFMT) == S_IFDIR);
}


EXPORT void
exitbsh(int excode)
{
int	sflg = 1;

	if (sflg) {
						/* see if its a top level */
						/* run final file */
#ifdef	INTERACTIVE
		save_history(HI_NOINTR);
#endif
	}

#ifdef	INTERACTIVE
	reset_tty_modes();
	reset_line_disc();		/* Line discipline */
	reset_tty_pgrp();
#endif
	exit(excode);
}

EXPORT void
shedit_treset(void)
{
	save_history(HI_NOINTR);
	reset_tty_modes();
	reset_line_disc();		/* Line discipline */
	reset_tty_pgrp();
}

EXPORT void
shedit_bhist(int **ctlcpp)
{
	if (ctlcpp)
		*ctlcpp = &ctlc;
	ctlc = 0;
	put_history(gstd[1], HI_INTR, 0, 0, NULL);
}

EXPORT int
shedit_history(FILE *f, int **ctlcpp, int flags, int first, int last,
		char *subst)
{
	if (ctlcpp)
		*ctlcpp = &ctlc;
	ctlc = 0;
	return (put_history(f?f:gstd[1], flags, first, last, subst));
}

EXPORT int
shedit_search_history(int **ctlcpp, int flags, int first, char *pat)
{
	if (ctlcpp)
		*ctlcpp = &ctlc;
	ctlc = 0;
	return (search_history(flags, first, pat));
}

EXPORT int
shedit_remove_history(int **ctlcpp, int flags, int first, char *pat)
{
	if (ctlcpp)
		*ctlcpp = &ctlc;
	ctlc = 0;
	return (remove_history(flags, first, pat));
}

EXPORT int
shedit_read_history(FILE *f, int **ctlcpp, int flags)
{
	if (ctlcpp)
		*ctlcpp = &ctlc;
	ctlc = 0;
	shell_readhistory(f);
	return (0);
}

EXPORT void
shedit_bshist(int **ctlcpp)
{
	if (ctlcpp)
		*ctlcpp = &ctlc;
	ctlc = 0;
	save_history(HI_INTR);
}

EXPORT char *
shell_getenv(char *name)
{
	extern	char	*(*__get_env)(char *__name);

	if (name == NULL)
		return ((char *)NULL);
	if (__get_env != NULL)
		return (__get_env(name));
	return (getenv(name));
}

EXPORT void
shell_putenv(char *name)
{
	extern	void	(*__put_env)(char *__name);

	if (name == NULL)
		return;
	if (__put_env != NULL)
		__put_env(name);
	else
		putenv(name);
}

EXPORT void
shedit_getenv(char *(*genv)(char *name))
{
	extern	char	*(*__get_env)(char *__name);

	__get_env = genv;
}

EXPORT void
shedit_putenv(void (*penv)(char *name))
{
	extern	void	(*__put_env)(char *__name);

	__put_env = penv;
}

EXPORT void
shedit_igneof(BOOL (*ieof)(void))
{
	extern	BOOL	(*__ign_eof)(void);

	__ign_eof = ieof;
}

EXPORT void
shedit_setprompts(int promptidx, int nprompts, char *newprompts[])
{
	int	i;

	prompt = promptidx;

	if (nprompts > SHEDIT_NPROMPTS)
		nprompts = SHEDIT_NPROMPTS;

	for (i = 0; i < nprompts; i++)
		prompts[i] = newprompts[i];
}

EXPORT void
shedit_spromptidx(int promptidx)
{
	prompt = promptidx;

	if (prompt >= SHEDIT_NPROMPTS)
		prompt = SHEDIT_NPROMPTS-1;
}

EXPORT int
shedit_gpromptidx(void)
{
	return (prompt);
}

LOCAL int
lstatat(char *name, struct stat *buf, int flag)
{
#ifdef	HAVE_FCHDIR
	char	*p;
	int	fd;
	int	err;
#endif
	int	ret;

	if ((ret = fstatat(AT_FDCWD, name, buf, flag)) < 0 &&
	    geterrno() != ENAMETOOLONG) {
		return (ret);
	}

#ifdef	HAVE_FCHDIR
	if (ret >= 0)
		return (ret);

	fd = bsh_hop_dirs(name, &p);
	ret = fstatat(fd, p, buf, flag);
	err = geterrno();
	close(fd);
	seterrno(err);
#endif
	return (ret);
}
