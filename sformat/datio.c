/* @(#)datio.c	1.28 20/08/15 Copyright 1988-2020 J. Schilling */
#include <schily/mconfig.h>
#ifndef lint
static	UConst char sccsid[] =
	"@(#)datio.c	1.28 20/08/15 Copyright 1988-2020 J. Schilling";
#endif
/*
 *	IO routines for database
 *
 *	Copyright (c) 1988-2020 J. Schilling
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

#include <schily/stdio.h>
#include <schily/standard.h>
/*#include <errno.h>*/
#include <schily/varargs.h>
#include <schily/unistd.h>	/* Include sys/types.h to make off_t available */
#include <schily/string.h>
#include <schily/utypes.h>
#include <schily/schily.h>
#include <schily/ctype.h>

#include "fmt.h"

extern	int	xdebug;

LOCAL FILE	*dat_file;
LOCAL char	*dat_fname;
LOCAL int	line;
LOCAL char	linebuf[512];
LOCAL char	*linep;
LOCAL char	*wordendp;
LOCAL char	wordendc;
LOCAL BOOL	initial_tab;
LOCAL BOOL	found_sig;

LOCAL	char	worddelim[] = "=:,";
LOCAL	char	nulldelim[] = "";

EXPORT	BOOL	opendatfile(char *);
EXPORT	char	*datfilename(void);
EXPORT	BOOL	past_df_sig(void);
EXPORT	BOOL	closedatfile(void);
EXPORT	int	rewinddatfile(void);
EXPORT	BOOL	datfile_chksum(void);
LOCAL	char	*setup_line(void);
EXPORT	char	*nextline(void);
EXPORT	BOOL	firstitem(void);
EXPORT	int	getlineno(void);
EXPORT	char	*curword(void);
EXPORT	char	*peekword(void);
LOCAL	char	*markword(char *);
LOCAL	char	*getnextitem(char *);
EXPORT	char	*nextword(void);
EXPORT	char	*nextitem(void);
LOCAL	char	*next_table(char *);
EXPORT	char	*scanforline(char *, char *);
EXPORT	BOOL	scanfortable(char *, char *);
EXPORT	BOOL	checkequal(void);
EXPORT	BOOL	checkcomma(void);
EXPORT	BOOL	garbage(char *);
EXPORT	BOOL	isval(char *);
EXPORT	void	skip_illvar(char *, char *);
EXPORT	BOOL	set_stringvar(char *, char *, int);
EXPORT	int	datfileerr(char *, ...);

char	*datpath[] = {
		"",
		"/opt/schily/etc/",
		"/usr/bert/etc/",
		"/etc/",
		"/usr/etc/",
		"/opt/csw/etc/",
		"/opt/schily/etc/",
		NULL
	};

EXPORT BOOL
opendatfile(char *filename)
{
	FILE	*f	= (FILE *)NULL;
	static char	namebuf[128];
	char	*pp;
	int	pi	= -1;

	if (filename == NULL)
		filename = "sformat.dat";

	while (f == (FILE *)NULL) {
		if ((pp = datpath[++pi]) == NULL)
			break;
		sprintf(namebuf, "%s%.80s", pp, filename);
		if (xdebug)
			printf("namebuf: %s\n", namebuf);
		f = fileopen(namebuf, "r");
	}

	if (f == (FILE *)NULL) {
		errmsg("Can't open '%s'.\n", namebuf);
		return (FALSE);
	}
	dat_file = f;
	dat_fname = namebuf;
	line = 0;
	return (TRUE);
}

EXPORT char *
datfilename(void)
{
	return (dat_fname);
}

EXPORT BOOL
past_df_sig(void)
{
	return (found_sig);
}

EXPORT BOOL
closedatfile(void)
{
	if (fclose(dat_file) != 0)
		return (FALSE);

	dat_file = (FILE *)NULL;
	dat_fname = NULL;
	return (TRUE);
}

EXPORT int
rewinddatfile(void)
{
	if (dat_file == NULL)
		return (-1);
	if (fileseek(dat_file, 0L) < 0)
		return (-1);
	line = 0;
	found_sig = FALSE;
	return (0);
}

#define	sum1(s, x, p)	((x) ^= (*p), (x)++, (s) += (*p++))
#define	sum8(s, x, p)	{	sum1((s), (x), (p)); sum1((s), (x), (p)); \
				sum1((s), (x), (p)); sum1((s), (x), (p)); \
				sum1((s), (x), (p)); sum1((s), (x), (p)); \
				sum1((s), (x), (p)); sum1((s), (x), (p)); }

EXPORT BOOL
datfile_chksum(void)
{
	char	*word;
	register unsigned char	*p;
	register long	sum = 0L;
	register long	xsum = 0L;
	register long	n;
	BOOL	chksum_ok = FALSE;

	while ((n = fgetline(dat_file, linebuf, sizeof (linebuf))) >= 0) {
		line++;
		p = (unsigned char *)linebuf;
		if (*p == 's') {
			if (strncmp((char *)p, "signature", 9) == 0)
				break;
		}
		while (n >= 8) {
			sum8(sum, xsum, p);
			n -= 8;
		}
		while (--n >= 0)
			sum1(sum, xsum, p);
	}
	n = sum|(xsum<<24);
	p = (unsigned char *)bmap(bcrypt(n));
	(void) setup_line();
	word = nextword();
	if (streql(word, "signature")) {
		word = nextword();
		if (streql(word, "=")) {
			word = nextword();
			if (streql(word, (char *)p))
				chksum_ok = TRUE;
		}
	}

	if (bsecurity(1))
		fprintf(stderr, "sum: %ld xsum: %ld n: %ld '%s' ok: %d (%s)\n",
							sum, xsum, n,
							p, chksum_ok, word);
	rewinddatfile();
	return (chksum_ok);
}

LOCAL char *
setup_line(void)
{
	register char	*p;

	initial_tab = linebuf[0] == '\t';

	if ((p = strchr(linebuf, '#')) != NULL)
		*p = '\0';

	if (linebuf[0] == 's' && strncmp(linebuf, "signature", 8) == 0)
		found_sig = TRUE;

	wordendp = linep = linebuf;
	wordendc = *linep;
	return (linebuf);
}

EXPORT char *
nextline(void)
{
	do {
		fillbytes(linebuf, sizeof (linebuf), '\0');
		if (fgetline(dat_file, linebuf, sizeof (linebuf)) < 0)
			return (NULL);
		line++;
	} while (linebuf[0] == '#');

	return (setup_line());
}

EXPORT BOOL
firstitem(void)
{
	return (wordendp == linebuf);
}

EXPORT int
getlineno(void)
{
	return (line);
}

EXPORT char *
curword(void)
{
	return (linep);
}


EXPORT char *
peekword(void)
{
	return (&wordendp[1]);
}

LOCAL char *
markword(char *delim)
{
	register	BOOL	quoted = FALSE;
	register	Uchar	c;
	register	Uchar	*s;

	for (s = (Uchar *)linep; (c = *s) != '\0'; s++) {
		if (c == '"') {
			quoted = !quoted;
			ovstrcpy((char *)s, (char *)&s[1]);
			c = *s;
		}
		if (!quoted && isspace(c))
			break;
		if (!quoted && strchr(delim, c) && s > (Uchar *)linep)
			break;
	}
	wordendp = (char *)s;
	wordendc = (char)*s;
	*s = '\0';

	return (linep);
}

LOCAL char *
getnextitem(char *delim)
{
	*wordendp = wordendc;

	linep = skipwhite(wordendp);
	return (markword(delim));
}

EXPORT char *
nextword(void)
{
	return (getnextitem(worddelim));
}

EXPORT char *
nextitem(void)
{
	return (getnextitem(nulldelim));
}

LOCAL char *
next_table(char *name)
{
	do {
		if (!nextline())
			return (NULL);

		if (initial_tab)
			continue;

		markword(worddelim);

	} while (!streql(linep, name));
	return (linep);
}

EXPORT char *
scanforline(char *wanted, char *stopon)
{
	char	*word;

	do {
		if (!initial_tab)
			return ((char *)0);
		if (firstitem())
			word = nextitem();
		else
			word = linep;
		if (*word == 0)
			continue;
		if (!wanted)
			return (word);
		if (streql(word, wanted))
			break;
		if (stopon && streql(word, stopon))
			return (word);
		datfileerr("Expecting '%s' found : '%s'", wanted, word);
	} while ((word = nextline()) != NULL);

	return (word);
}

EXPORT BOOL
scanfortable(char *table, char *name)
{
	char	*word;

	while ((word = next_table(table)) != NULL) {
		if (xdebug)
			printf("curword: '%s' wordendp: '%c%s'\n",
				curword(), wordendc, peekword());
		if (!checkequal())
			continue;
		word = nextword();
		if (*word == '\0') {
			datfileerr("missing arg for '%s'", table);
			continue;
		}
		if (name == NULL)
			return (TRUE);
		if (streql(word, name))
			break;
	}
	if (!word)
		return (FALSE);

	(void) garbage(skipwhite(peekword()));
	return (TRUE);
}

EXPORT BOOL
checkequal(void)
{
	char	*word;

	word = nextword();
	if (!streql(word, "=")) {
		datfileerr("expected '=', got '%s'", word);
		return (FALSE);
	}
	return (TRUE);
}

EXPORT BOOL
checkcomma(void)
{
	char	*word;

	word = nextword();
	if (!streql(word, ",")) {
		datfileerr("expected ',', got '%s'", word);
		return (FALSE);
	}
	return (TRUE);
}

EXPORT BOOL
garbage(char *word)
{
	if (*word) {
		datfileerr("Garbage '%s'", word);
		return (TRUE);
	}
	return (FALSE);

}

EXPORT BOOL
isval(char *word)
{
	if (!*word) {
		datfileerr("Missing val");
		return (FALSE);
	}
	return (TRUE);
}

EXPORT void
skip_illvar(char *name, char *word)
{
	datfileerr("illegal %s var '%s'", name, word);

	if (xdebug) printf("skip_illvar: B: peekword() = '%s'\n", peekword());
	word = skipwhite(peekword());
	if (word && *word == '=') {
		(void) nextword();			/* skip '=' */
		for (;;) {
			word = skipwhite(peekword());
			if (word && *word != ':')
				(void) nextword();	/* skip args */
			else
				break;
		}
	}
	if (xdebug) printf("skip_illvar: E: peekword() = '%s'\n", peekword());
}

EXPORT BOOL
set_stringvar(char *name, char *np, int len)
{
	char	*word;

	if (!checkequal())
		return (FALSE);
	word = nextword();
	if (xdebug) printf("%s: '%s'\n", name, word);

	if ((int)strlen(word) > len) {
		datfileerr("%s '%s' too long\n", name, word);
		return (FALSE);
	}
	strcpy(np, word);
	return (TRUE);
}

/* VARARGS1 */
EXPORT int
datfileerr(char *fmt, ...)
{
	va_list	args;
	int	ret;

	va_start(args, fmt);
	ret = errmsgno(EX_BAD, "%r on line %d in file '%s'.\n", fmt, args,
							line, dat_fname);
	va_end(args);
	return (ret);
}
