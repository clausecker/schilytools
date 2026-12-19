/*
 *	Open a readable controlling terminal stream.
 *
 *	Copyright (c) 2026 the schilytools team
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

#include "schilyio.h"

#ifndef	ENOTTY
#define	ENOTTY	EBADF
#endif

LOCAL int
ttyerrno(int serrno, int deflt)
{
	int	err;

	if (serrno != 0)
		return (serrno);
	err = geterrno();
	return (err != 0 ? err : deflt);
}

EXPORT FILE *
opentty(void)
{
	FILE	*f;
	int	errfd;
	int	nfd;
	int	oerrno;
	int	serrno = 0;
#ifdef	F_GETFL
	int	fl;
#endif

	oerrno = geterrno();

#ifdef	HAVE__DEV_TTY
	seterrno(0);
	f = fileopen("/dev/tty", "r");
	if (f != (FILE *)NULL) {
		seterrno(oerrno);
		return (f);
	}
	serrno = geterrno();
#endif
	/*
	 * Fall back to a readable stderr terminal fd if available (preserving
	 * historical UNIX/DOS/JOS behavior where fd 2 is opened read-write on
	 * the console, without reading directly from write-only FILE *stderr).
	 */
	if (stderr == (FILE *)NULL) {
		serrno = ttyerrno(serrno, EBADF);
		goto fail;
	}
	seterrno(0);
	errfd = fileno(stderr);
	if (errfd < 0) {
		serrno = ttyerrno(serrno, EBADF);
		goto fail;
	}
	seterrno(0);
	if (!isatty(errfd)) {
		serrno = ttyerrno(serrno, ENOTTY);
		goto fail;
	}
#ifdef	F_GETFL
	seterrno(0);
	fl = fcntl(errfd, F_GETFL, 0);
	if (fl < 0 ||
	    ((fl & O_ACCMODE) != O_RDONLY && (fl & O_ACCMODE) != O_RDWR)) {
		serrno = ttyerrno(serrno, EBADF);
		goto fail;
	}
#endif
	seterrno(0);
	nfd = dup(errfd);
	if (nfd < 0) {
		serrno = ttyerrno(serrno, EBADF);
		goto fail;
	}
	seterrno(0);
	f = fileluopen(nfd, "r");
	if (f != (FILE *)NULL) {
		seterrno(oerrno);
		return (f);
	}
	serrno = ttyerrno(serrno, EBADF);
	close(nfd);

fail:
	seterrno(serrno != 0 ? serrno : EBADF);
	return ((FILE *)NULL);
}
