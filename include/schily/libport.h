/* @(#)libport.h	1.52 21/06/16 Copyright 1995-2021 J. Schilling */
/*
 *	Prototypes for POSIX standard functions that may be missing on the
 *	local platform and thus are implemented inside libschily.
 *
 *	Copyright (c) 1995-2021 J. Schilling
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


#ifndef _SCHILY_LIBPORT_H
#define	_SCHILY_LIBPORT_H

#ifndef	_SCHILY_MCONFIG_H
#include <schily/mconfig.h>
#endif
#ifndef _SCHILY_TYPES_H
#include <schily/types.h>
#endif

#ifndef _SCHILY_UNISTD_H
#include <schily/unistd.h>
#endif

#ifdef	__cplusplus
extern "C" {
#endif

#if	defined(_INCL_SYS_TYPES_H) || defined(_INCL_TYPES_H) || defined(size_t)
#	ifndef	FOUND_SIZE_T
#	define	FOUND_SIZE_T
#	endif
#endif
#if	defined(_MSC_VER) && !defined(_SIZE_T_DEFINED)
#	undef	FOUND_SIZE_T
#endif

#ifdef	OPENSERVER
/*
 * Don't use the usleep() from libc on SCO's OPENSERVER.
 * It will kill our processes with SIGALRM.
 */
/*
 * Don't #undef HAVE_USLEEP in this file, SCO has a
 * usleep() prototype in unistd.h
 */
/* #undef	HAVE_USLEEP */
#endif

#ifdef	FOUND_SIZE_T
/*
 * We currently cannot define this here because there IRIX has a definition
 * than violates the standard.
 */
#ifndef	HAVE_SNPRINTF
/*PRINTFLIKE3*/
extern	int	snprintf(char *, size_t, const char *, ...)
					__printflike__(3, 4);
#endif
#ifndef	HAVE_VSNPRINTF
#ifdef	_SCHILY_VARARGS_H
extern	int	vsnprintf(char *, size_t, const char *, va_list);
#endif
#endif
#endif

#ifdef	EOF		/* stdio.h has been included */
#ifdef	FOUND_SIZE_T
#ifndef	HAVE_GETDELIM
extern	ssize_t	getdelim(char **, size_t *, int, FILE *);
#endif
#endif
#endif

#ifndef	HAVE_GETHOSTID
extern	long		gethostid(void);
#endif
#ifndef	HAVE_GETPAGESIZE
extern	int		getpagesize(void);
#endif
#ifndef	HAVE_USLEEP
extern	int		usleep(int usec);
#endif

#ifndef	HAVE_STRCASECMP
extern	int		strcasecmp(const char *, const char *);
#endif
#ifdef	FOUND_SIZE_T
#ifndef	HAVE_STRNCASECMP
extern	int		strncasecmp(const char *, const char *, size_t);
#endif
#endif

#ifndef	HAVE_STRCAT
extern	char		*strcat(char *s1, const char *s2);
#endif
#ifndef	HAVE_STRCHR
extern	char		*strchr(const char *s1, int c);
#endif
#ifndef	HAVE_STRCMP
extern	int		strcmp(const char *s1, const char *s2);
#endif
#ifndef	HAVE_STRCPY
extern	char		*strcpy(char *s1, const char *s2);
#endif
#if	!defined(HAVE_STRDUP) || defined(__SVR4)
extern	char		*strdup(const char *s);
#endif
#ifdef	FOUND_SIZE_T
#ifndef	HAVE_STRNDUP
extern	char		*strndup(const char *s, size_t len);
#endif
#ifndef	HAVE_STRLEN
extern	size_t		strlen(const char *s);
#endif
#ifndef	HAVE_STRNLEN
extern	size_t		strnlen(const char *s, size_t len);
#endif
#ifndef	HAVE_STRLCAT
extern	size_t		strlcat(char *s1, const char *s2, size_t len);
#endif
#ifndef	HAVE_STRLCPY
extern	size_t		strlcpy(char *s1, const char *s2, size_t len);
#endif
#ifndef	HAVE_STRNCAT
extern	char		*strncat(char *s1, const char *s2, size_t len);
#endif
#ifndef	HAVE_STRNCMP
extern	int		strncmp(const char *s1, const char *s2, size_t len);
#endif
#ifndef	HAVE_STRNCPY
extern	char		*strncpy(char *s1, const char *s2, size_t len);
#endif
#endif	/* FOUND_SIZE_T */
#ifndef	HAVE_STRRCHR
extern	char		*strrchr(const char *s1, int c);
#endif

#ifndef	HAVE_STRSTR
extern	char		*strstr(const char *s1, const char *s2);
#endif

#ifdef	_SCHILY_WCHAR_H
#ifndef	HAVE_WCSCAT
extern	wchar_t		*wcscat(wchar_t *s1, const wchar_t *s2);
#endif
#ifndef	HAVE_WCSCHR
extern	wchar_t		*wcschr(const wchar_t *s1, wchar_t c);
#endif
#ifndef	HAVE_WCSCMP
extern	int		wcscmp(const wchar_t *s1, const wchar_t *s2);
#endif
#ifndef	HAVE_WCSCPY
extern	wchar_t		*wcscpy(wchar_t *s1, const wchar_t *s2);
#endif
#ifndef	HAVE_WCSDUP
extern	wchar_t		*wcsdup(const wchar_t *s);
#endif
#ifdef	FOUND_SIZE_T
#ifndef	HAVE_WCSNDUP
extern	wchar_t		*wcsndup(const wchar_t *s, size_t len);
#endif
#ifndef	HAVE_WCSLEN
extern	size_t		wcslen(const wchar_t *s);
#endif
#ifndef	HAVE_WCSNLEN
extern	size_t		wcsnlen(const wchar_t *s, size_t len);
#endif
#ifndef	HAVE_WCSLCAT
extern	size_t		wcslcat(wchar_t *s1, const wchar_t *s2, size_t len);
#endif
#ifndef	HAVE_WCSLCPY
extern	size_t		wcslcpy(wchar_t *s1, const wchar_t *s2, size_t len);
#endif
#ifndef	HAVE_WCSNCAT
extern	wchar_t		*wcsncat(wchar_t *s1, const wchar_t *s2, size_t len);
#endif
#ifndef	HAVE_WCSNCMP
extern	int		wcsncmp(const wchar_t *s1, const wchar_t *s2,
					size_t len);
#endif
#ifndef	HAVE_WCSNCPY
extern	wchar_t		*wcsncpy(wchar_t *s1, const wchar_t *s2, size_t len);
#endif
#endif	/* FOUND_SIZE_T */
#ifndef	HAVE_WCSRCHR
extern	wchar_t		*wcsrchr(const wchar_t *s1, wchar_t c);
#endif

#ifndef	HAVE_WCSSTR
extern	wchar_t		*wcsstr(const wchar_t *s1, const wchar_t *s2);
#endif
#ifndef	HAVE_WCSTOL
extern	long		wcstol(const wchar_t *nptr, wchar_t **endptr,
					int base);
#endif
#endif	/* _SCHILY_WCHAR_H */

#ifndef	HAVE_RENAME
extern	int		rename(const char *__old, const char *__new);
#endif

/*
 * XXX Note: libgen.h / -lgen on Solaris contain eaccess()
 */
#ifndef	HAVE_EACCESS
extern	int		eaccess(const char *name, int mode);
#endif

/*
 * See also libgen.h
 */
#ifndef	HAVE_BASENAME
extern	char		*basename(char *name);
#endif
#ifndef	HAVE_DIRNAME
extern	char		*dirname(char *name);
#endif

#ifndef	HAVE_TIMEGM
#if	defined(_SCHILY_TIME_H)
extern	time_t		timegm(struct tm *);
#endif
#endif

#ifndef	HAVE_GETUID
extern	uid_t	getuid(void);
#endif
#ifndef	HAVE_GETEUID
extern	uid_t	geteuid(void);
#endif
#ifndef	HAVE_SETUID
extern	int	setuid(uid_t uid);
#endif
#ifndef	HAVE_SETEUID
extern	int	seteuid(uid_t uid);
#endif

#ifndef	HAVE_GETGID
extern	gid_t	getgid(void);
#endif
#ifndef	HAVE_GETEGID
extern	gid_t	getegid(void);
#endif
#ifndef	HAVE_SETGID
extern	int	setgid(gid_t gid);
#endif
#ifndef	HAVE_SETEGID
extern	int	setegid(gid_t gid);
#endif

#ifndef	HAVE_GETPWNAM
extern	struct passwd *getpwnam(const char *name);
#endif
#ifndef	HAVE_GETPWENT
extern	struct passwd *getpwent(void);
#endif
#ifndef	HAVE_GETPWUID
extern	struct passwd *getpwuid(uid_t uid);
#endif
#ifndef	HAVE_SETPWENT
extern	void		setpwent(void);
#endif
#ifndef	HAVE_ENDPWENT
extern	void		endpwent(void);
#endif


#ifndef	HAVE_GETGRNAM
extern	struct group	*getgrnam(const char *name);
#endif
#ifndef	HAVE_GETGRENT
extern	struct group	*getgrent(void);
#endif
#ifndef	HAVE_GETGRGID
extern	struct group	*getgrgid(gid_t gid);
#endif
#ifndef	HAVE_SETGRENT
extern	void		setgrent(void);
#endif
#ifndef	HAVE_ENDGRENT
extern	void		endgrent(void);
#endif

#ifndef	HAVE_FCHDIR
extern	int		fchdir(int fd);
#endif
#ifndef	HAVE_OPENAT
#if	defined(HAVE_LARGEFILES)
#	define	openat		openat64
#endif
extern	int		openat(int fd, const char *name, int oflag, ...);
#endif


#ifndef	HAVE_GETTIMEOFDAY
#ifdef	_SCHILY_TIME_H
extern	int		gettimeofday(struct timeval *__tp, void *__tzp);
#endif
#endif

#ifndef	HAVE_FACCESSAT
extern	int		faccessat(int fd, const char *name,
					int amode, int flag);
#endif
#ifndef	HAVE_FCHMODAT
extern	int		fchmodat(int fd, const char *name,
					mode_t mode, int flag);
#endif
#ifndef	HAVE_LCHMOD
extern	int		lchmod(const char *name, mode_t mode);
#endif

#ifndef	HAVE_FCHOWNAT
extern	int		fchownat(int fd, const char *name,
					uid_t owner, gid_t group, int flag);
#endif

#ifndef	HAVE_FDOPENDIR
#ifdef _SCHILY_DIRENT_H
extern	DIR		*fdopendir(int fd);
#endif
#endif

#ifdef	_SCHILY_STAT_H
#ifndef	HAVE_FSTATAT
#if	defined(HAVE_LARGEFILES)
#	define	fstatat		fstatat64
#endif
extern	int		fstatat(int fd, const char *name,
					struct stat *sbuf, int flag);
#endif
#endif	/* _SCHILY_STAT_H */
#ifdef	_SCHILY_TIME_H
#ifndef	HAVE_FUTIMENS
extern	int		futimens(int fd, const struct timespec __times__[2]);
#endif
#ifndef	HAVE_FUTIMESAT
extern	int		futimesat(int fd, const char *name,
					const struct timeval __times__[2]);
#endif
#ifndef	HAVE_LUTIMENS
extern	int		lutimens(const char *name,
					const struct timespec __times__[2]);
#endif
#endif	/* _SCHILY_TIME_H */
#ifndef	HAVE_LINKAT
extern	int		linkat(int fd1, const char *name1,
					int fd2, const char *name2, int flag);
#endif
#ifndef	HAVE_MKDIRAT
extern	int		mkdirat(int fd, const char *name, mode_t mode);
#endif
#ifndef	HAVE_MKFIFO
extern	int		mkfifo(const char *name, mode_t mode);
#endif
#ifndef	HAVE_MKFIFOAT
extern	int		mkfifoat(int fd, const char *name, mode_t mode);
#endif
#ifndef	HAVE_MKNODAT
extern	int		mknodat(int fd, const char *name,
					mode_t mode, dev_t dev);
#endif
#ifndef	HAVE_READLINKAT
extern	ssize_t		readlinkat(int fd, const char *name,
					char *lbuf, size_t lbufsize);
#endif
#ifndef	HAVE_RENAMEAT
extern	int		renameat(int oldfd, const char *__old,
					int newfd, const char *__new);
#endif
#ifndef	HAVE_SYMLINKAT
extern	int		symlinkat(const char *content,
					int fd, const char *name);
#endif
#ifndef	HAVE_UNLINKAT
extern	int		unlinkat(int fd, const char *name, int flag);
#endif
#ifdef	_SCHILY_TIME_H
#ifndef	HAVE_UTIMENS
extern	int		utimens(const char *name,
					const struct timespec __times__[2]);
#endif
#ifndef	HAVE_UTIMENSAT
extern	int		utimensat(int fd, const char *name,
					const struct timespec __times__[2],
					int flag);
#endif
#endif	/* _SCHILY_TIME_H */

#ifndef	HAVE_PUTENV
extern	int		putenv(char *new);
#endif
#ifndef	HAVE_UNSETENV
extern	int		unsetenv(const char *name);
#endif

#ifndef	HAVE_WAITID
#ifdef	_SCHILY_WAIT_H
#define	waitid		js_waitid
extern	int		waitid(idtype_t idtype, id_t id,
					siginfo_t *infop, int opts);
#endif
#endif

#ifdef	__SUNOS4
/*
 * Define prototypes for POSIX standard functions that are missing on SunOS-4.x
 * to make compilation smooth.
 */
#include <schily/sunos4_proto.h>

#endif	/* __SUNOS4 */

#ifdef	__cplusplus
}
#endif

#endif	/* _SCHILY_LIBPORT_H */
