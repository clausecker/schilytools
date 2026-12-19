/* @(#)schily.h	1.131 19/10/16 Copyright 1985-2018 J. Schilling */
/*
 *	Definitions for libschily
 *
 *	This file should be included past:
 *
 *	schily/mconfig.h / config.h
 *	schily/standard.h
 *	stdio.h
 *	stdlib.h	(better use schily/stdlib.h)
 *	unistd.h	(better use schily/unistd.h) needed f. LARGEFILE support
 *	schily/string.h
 *	sys/types.h
 *
 *	If you need stdio.h, you must include it before schily/schily.h
 *
 *	NOTE: If you need ctype.h and did not include stdio.h you need to
 *	include ctype.h past schily/schily.h as OpenBSD does not follow POSIX
 *	and defines EOF in ctype.h
 *
 *	Copyright (c) 1985-2018 J. Schilling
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

#ifndef _SCHILY_SCHILY_H
#define	_SCHILY_SCHILY_H

#ifndef _SCHILY_MCONFIG_H
#include <schily/mconfig.h>
#endif

#ifndef _SCHILY_STANDARD_H
#include <schily/standard.h>
#endif
#ifndef _SCHILY_CCOMDEFS_H
#include <schily/ccomdefs.h>
#endif

#ifdef	__cplusplus
extern "C" {
#endif

#if	defined(_INCL_SYS_TYPES_H) || defined(_INCL_TYPES_H) || defined(off_t)
#	ifndef	FOUND_OFF_T
#	define	FOUND_OFF_T
#	endif
#endif
#if	defined(_INCL_SYS_TYPES_H) || defined(_INCL_TYPES_H) || defined(size_t)
#	ifndef	FOUND_SIZE_T
#	define	FOUND_SIZE_T
#	endif
#endif
#if	defined(_MSC_VER) && !defined(_SIZE_T_DEFINED)
#	undef	FOUND_SIZE_T
#endif

#ifdef	__never_def__
/*
 * It turns out that we cannot use the folloginw definition because there are
 * some platforms that do not behave application friendly. These are mainly
 * BSD-4.4 based systems (which #undef a definition when size_t is available.
 * We actually removed this code because of a problem with QNX Neutrino.
 * For this reason, it is important not to include <sys/types.h> directly but
 * via the Schily SING include files so we know whether it has been included
 * before we come here.
 */
#if	defined(_SIZE_T)	|| defined(_T_SIZE_)	|| defined(_T_SIZE) || \
	defined(__SIZE_T)	|| defined(_SIZE_T_)	|| \
	defined(_GCC_SIZE_T)	|| defined(_SIZET_)	|| \
	defined(__sys_stdtypes_h) || defined(___int_size_t_h) || defined(size_t)

#ifndef	FOUND_SIZE_T
#	define	FOUND_SIZE_T	/* We already included a size_t definition */
#endif
#endif
#endif	/* __never_def__ */

#if	defined(HAVE_LARGEFILES)
#	define	_fcons		_fcons64
#	define	fdup		fdup64
#	define	fileluopen	fileluopen64
#	define	fileopen	fileopen64
#	define	filemopen	filemopen64
#	define	filepos		filepos64
#	define	filereopen	filereopen64
#	define	fileseek	fileseek64
#	define	filesize	filesize64
#	define	filestat	filestat64
#	define	_openfd		_openfd64
#endif

/*
 * The official POSIX rule is not to define "new" interfaces that
 * are in conflict with older interfaces of the same name.
 * Our interfaces fexec*() have been defined and published in 1982.
 * The new POSIX interfaces define a different interface and the
 * new POSIX interfaces even use names that are not compatible with
 * POSIX rules. The new POSIX interfaces in question should be called
 * fdexec*() to follow the rules of other similar POSIX functions.
 * Simiar problems exist with getline()/fgetline().
 */
#if	defined(HAVE_RAW_FEXECL) || defined(HAVE_RAW_FEXECLE) || \
	defined(HAVE_RAW_FEXECV) || defined(HAVE_RAW_FEXECVE)
#define	RENAME_FEXEC
#endif
#if	defined(HAVE_RAW_FSPAWNV) || defined(HAVE_RAW_FSPAWNL) || \
	defined(HAVE_RAW_FSPAWNV_NOWAIT)
#define	RENAME_FSPAWN
#endif
#if	defined(HAVE_RAW_GETLINE) || defined(HAVE_RAW_FGETLINE)
#define	RENAME_GETLINE
#endif

#ifdef	__needed__
#define	RENAME_FEXEC
#define	RENAME_FSPAWN
#define	RENAME_GETLINE
#endif

#if	defined(RENAME_FEXEC) || defined(RENAME_FSPAWN)
#ifndef	_SCHILY_UNISTD_H
#include <schily/unistd.h>	/* Need to incl. before fexec*() protoypes */
#endif
#endif

#if	defined(RENAME_GETLINE)
#ifndef _SCHILY_STDIO_H
#include <schily/stdio.h>	/* Need to incl. before *getline() protoypes */
#endif

#endif

#ifdef	EOF	/* stdio.h has been included */

extern	int	_cvmod(const char *, int *, int *);
extern	FILE	*_fcons(FILE *, int, int);
extern	FILE	*fdup(FILE *);
#ifndef	fdown
extern	int	fdown(FILE *);
#endif
extern	int	js_fexecl(const char *, FILE *, FILE *, FILE *,
							const char *, ...);
extern	int	js_fexecle(const char *, FILE *, FILE *, FILE *,
							const char *, ...);
		/* 6th arg not const, fexecv forces av[ac] = NULL */
extern	int	js_fexecv(const char *, FILE *, FILE *, FILE *, int, char **);
extern	int	js_fexecve(const char *, FILE *, FILE *, FILE *,
					char * const *, char * const *);
extern	int	js_fspawnv(FILE *, FILE *, FILE *, int, char * const *);
extern	int	js_fspawnl(FILE *, FILE *, FILE *, const char *, ...);
extern	int	js_fspawnv_nowait(FILE *, FILE *, FILE *,
					const char *, int, char *const *);
extern	int	js_fgetline(FILE *, char *, int);
#ifdef	FOUND_SIZE_T
extern	ssize_t	fgetaline(FILE *, char **, size_t *);
extern	ssize_t	getaline(char **, size_t *);
#endif
extern	int	fgetstr(FILE *, char *, int);
extern	int	file_getraise(FILE *);
extern	void	file_raise(FILE *, int);
extern	int	fileclose(FILE *);
extern	FILE	*fileluopen(int, const char *);
extern	FILE	*fileopen(const char *, const char *);
#ifdef	_SCHILY_TYPES_H
extern	FILE	*filemopen(const char *, const char *, mode_t);
#endif
#ifdef	FOUND_OFF_T
extern	off_t	filepos(FILE *);
#endif
#ifdef	FOUND_SIZE_T
extern	ssize_t	fileread(FILE *, void *, size_t);
extern	ssize_t	ffileread(FILE *, void *, size_t);
#endif
extern	FILE	*filereopen(const char *, const char *, FILE *);
#ifdef	FOUND_OFF_T
extern	int	fileseek(FILE *, off_t);
extern	off_t	filesize(FILE *);
#endif
#ifdef	S_IFMT
extern	int	filestat(FILE *, struct stat *);
#endif
#ifdef	FOUND_SIZE_T
extern	ssize_t	filewrite(FILE *, void *, size_t);
extern	ssize_t	ffilewrite(FILE *, void *, size_t);
#endif
extern	int	flush(void);
extern	int	fpipe(FILE **);
extern	FILE	*opentty(void);
#ifdef	__never__
extern	int	fprintf(FILE *, const char *, ...) __printflike__(2, 3);
#endif
extern	int	getbroken(FILE *, char *, char, char **, int);
extern	int	ofindline(FILE *, char, const char *, int, char **, int);
extern	int	peekc(FILE *);

#ifdef	__never_def__
/*
 * We cannot define this or we may get into problems with DOS based systems.
 */
extern	int	spawnv(FILE *, FILE *, FILE *, int, char * const *);
extern	int	spawnl(FILE *, FILE *, FILE *, const char *, ...);
extern	int	spawnv_nowait(FILE *, FILE *, FILE *,
					const char *, int, char *const *);
#endif	/* __never_def__ */
#endif	/* EOF */

/*
 * Flags for absfpath() and resolvefpath():
 */
#define	RSPF_EXIST		0x01	/* All path components must exist    */
#define	RSPF_NOFOLLOW_LAST	0x02	/* Don't follow link in last pathcomp */

#ifdef	FOUND_SIZE_T
extern	char	*abspath(const char *relp, char *absp, size_t asize);
extern	char	*absnpath(const char *relp, char *absp, size_t asize);
extern	char	*absfpath(const char *relp, char *absp, size_t asize,
				int __flags);
#ifndef	HAVE_RESOLVEPATH
extern	int	resolvepath(const char *__path, char *__buf, size_t __bufsiz);
#endif
extern	int	resolvenpath(const char *__path, char *__buf, size_t __bufsiz);
extern	int	resolvefpath(const char *__path,
				char *__buf, size_t __bufsiz, int __flags);
#endif

#ifdef	_SCHILY_TYPES_H
extern	int	mkdirs(char *, mode_t);
extern	int	makedirs(char *, mode_t, int __striplast);
#endif

extern	int	lxchdir(char *);
#ifdef	HAVE_FCHDIR
#define	fdsetname(fd, name)	(0)
#define	fdclosename(fd)		(0)
#else
extern	int	fdsetname(int fd, const char *name);
extern	int	fdclosename(int fd);
#endif
extern	int	diropen(const char *);
extern	int	dirrdopen(const char *);
extern	int	dirclose(int);

struct save_wd {
	int	fd;
	char	*name;
};

extern int	savewd(struct save_wd *sp);
extern void	closewd(struct save_wd *sp);
extern int	restorewd(struct save_wd *sp);


#ifdef	_SCHILY_UTYPES_H
typedef struct gnmult {
	char	key;
	Llong	mult;
} gnmult_t;

extern	int	getllnum(char *arg, Llong *lvalp);
extern	int	getxnum(char *arg, long *valp, gnmult_t *mult);
extern	int	getllxnum(char *arg, Llong *lvalp, gnmult_t *mult);

extern	int	getlltnum(char *arg, Llong *lvalp);
extern	int	getxtnum(char *arg, time_t *valp, gnmult_t *mult);
extern	int	getllxtnum(char *arg, Llong *lvalp, gnmult_t *mult);
#endif
extern	int	getnum(char *arg, long *valp);
#ifdef	_SCHILY_TIME_H
extern	int	gettnum(char *arg, time_t *valp);
#endif

#ifdef	_SCHILY_TIME_H

extern	int		getnstimeofday(struct timespec *__tp);
extern	int		setnstimeofday(struct timespec *__tp);

#ifdef	_SCHILY_UTYPES_H
extern	Llong		mklgmtime(struct tm *);
#endif
extern	time_t		mkgmtime(struct tm *);
#endif


#ifdef	EOF			/* stdio.h has been included */
#ifdef	_SCHILY_TYPES_H
/*
 * getperm() flags:
 */
#define	GP_NOX		0	/* This is not a dir and 'X' is not valid */
#define	GP_DOX		1	/* 'X' perm character is valid		  */
#define	GP_XERR		2	/* 'X' perm characters are invalid	  */
#define	GP_FPERM	4	/* TRUE if we implement find -perm	  */
#define	GP_UMASK	8	/* TRUE if we implement umask		  */

extern	int	getperm(FILE *f, char *perm, char *opname,
				mode_t *modep, int smode, int flag);
extern	void	permtostr(mode_t mode, char *);
#endif
#endif

#ifdef	FOUND_SIZE_T
extern	ssize_t	_niread(int, void *, size_t);
extern	ssize_t	_niwrite(int, void *, size_t);
extern	ssize_t	_nixread(int, void *, size_t);
extern	ssize_t	_nixwrite(int, void *, size_t);
#endif
extern	int	_openfd(const char *, int);
extern	int	on_comerr(void (*fun)(int, void *), void *arg);
/*PRINTFLIKE1*/
extern	void	comerr(const char *, ...) __printflike__(1, 2);
/*PRINTFLIKE2*/
extern	void	xcomerr(int, const char *, ...) __printflike__(2, 3);
/*PRINTFLIKE2*/
extern	void	comerrno(int, const char *, ...) __printflike__(2, 3);
/*PRINTFLIKE3*/
extern	void	xcomerrno(int, int, const char *, ...) __printflike__(3, 4);
/*PRINTFLIKE1*/
extern	int	errmsg(const char *, ...) __printflike__(1, 2);
/*PRINTFLIKE2*/
extern	int	errmsgno(int, const char *, ...) __printflike__(2, 3);
#ifdef	FOUND_SIZE_T
/*PRINTFLIKE3*/
extern	int	serrmsg(char *, size_t, const char *, ...)
					__printflike__(3, 4);
/*PRINTFLIKE4*/
extern	int	serrmsgno(int, char *, size_t, const char *, ...)
					__printflike__(4, 5);
#endif
extern	void	comexit(int);
extern	char	*errmsgstr(int);

/*PRINTFLIKE1*/
extern	void	gtcomerr(const char *, ...) __printflike__(1, 2);
/*PRINTFLIKE2*/
extern	void	gtxcomerr(int, const char *, ...) __printflike__(2, 3);
/*PRINTFLIKE2*/
extern	void	gtcomerrno(int, const char *, ...) __printflike__(2, 3);
/*PRINTFLIKE3*/
extern	void	gtxcomerrno(int, int, const char *, ...) __printflike__(3, 4);
/*PRINTFLIKE1*/
extern	int	gterrmsg(const char *, ...) __printflike__(1, 2);
/*PRINTFLIKE2*/
extern	int	gterrmsgno(int, const char *, ...) __printflike__(2, 3);

#ifdef	GT_COMERR
#define	comerr		gtcomerr
#define	xcomerr		gtxcomerr
#define	comerrno	gtcomerrno
#define	xcomerrno	gtxcomerrno
#define	errmsg		gterrmsg
#define	errmsgno	gterrmsgno
#endif

#ifdef	EOF	/* stdio.h has been included */
/*PRINTFLIKE2*/
extern	void	fcomerr(FILE *, const char *, ...)
					__printflike__(2, 3);
/*PRINTFLIKE3*/
extern	void	fxcomerr(FILE *, int, const char *, ...)
					__printflike__(3, 4);
/*PRINTFLIKE3*/
extern	void	fcomerrno(FILE *, int, const char *, ...)
					__printflike__(3, 4);
/*PRINTFLIKE4*/
extern	void	fxcomerrno(FILE *, int, int, const char *, ...)
					__printflike__(4, 5);
/*PRINTFLIKE2*/
extern	int	ferrmsg(FILE *, const char *, ...)
					__printflike__(2, 3);
/*PRINTFLIKE3*/
extern	int	ferrmsgno(FILE *, int, const char *, ...)
					__printflike__(3, 4);

/*PRINTFLIKE2*/
extern	void	fgtcomerr(FILE *, const char *, ...)
					__printflike__(2, 3);
/*PRINTFLIKE3*/
extern	void	fgtxcomerr(FILE *, int, const char *, ...)
					__printflike__(3, 4);
/*PRINTFLIKE3*/
extern	void	fgtcomerrno(FILE *, int, const char *, ...)
					__printflike__(3, 4);
/*PRINTFLIKE4*/
extern	void	fgtxcomerrno(FILE *, int, int, const char *, ...)
					__printflike__(4, 5);
/*PRINTFLIKE2*/
extern	int	fgterrmsg(FILE *, const char *, ...)
					__printflike__(2, 3);
/*PRINTFLIKE3*/
extern	int	fgterrmsgno(FILE *, int, const char *, ...)
					__printflike__(3, 4);

#ifdef	GT_COMERR
#define	fcomerr		fgtcomerr
#define	fxcomerr	fgtxcomerr
#define	fcomerrno	fgtcomerrno
#define	fxcomerrno	fgtxcomerrno
#define	ferrmsg		fgterrmsg
#define	ferrmsgno	fgterrmsgno
#endif

#ifdef	_SCHILY_VARARGS_H
/*
 * Definitions for the second _comerr() parameter:
 */
#define	COMERR_RETURN	0	/* Do not exit, return only		*/
#define	COMERR_EXIT	1	/* Exit program, map (X % 256) != X to -64 */
#define	COMERR_EXCODE	2	/* Exit program, do not map exit codes	*/
/*PRINTFLIKE5*/
extern	int	_comerr(FILE *, int, int, int, const char *, va_list);
#endif	/* _SCHILY_VARARGS_H */
#endif	/* EOF */

/*PRINTFLIKE1*/
extern	int	error(const char *, ...) __printflike__(1, 2);
/*PRINTFLIKE1*/
extern	int	gterror(const char *, ...) __printflike__(1, 2);

#ifdef	GT_ERROR
#undef	error
#define	error		gterror
#endif

#ifdef	FOUND_SIZE_T
extern	char	*fillbytes(void *, ssize_t, char);
extern	char	*zerobytes(void *, ssize_t);
extern	char	*findbytes(const void *, ssize_t, char);
#endif
extern	char	*findinpath(char *__name, int __mode,
					BOOL __plain_file, char *__path);
extern	int	findline(const char *, char, const char *, int, char **, int);
extern	int	js_getline(char *, int);
extern	int	getstr(char *, int);
extern	int	breakline(char *, char, char **, int);
extern	int	getallargs(int *, char * const **, const char *, ...);
extern	int	getargs(int *, char * const **, const char *, ...);
extern	int	getfiles(int *, char * const **, const char *);
extern	char	*astoi(const char *, int *);
extern	char	*astol(const char *, long *);
extern	char	*astolb(const char *, long *, int base);
#ifdef	_SCHILY_UTYPES_H
extern	char	*astoll(const char *, Llong *);
extern	char	*astollb(const char *, Llong *, int);
extern	char	*astoull(const char *, Ullong *);
extern	char	*astoullb(const char *, Ullong *, int);
#endif

extern	int		patcompile(const unsigned char *, int, int *);
extern	unsigned char	*patmatch(const unsigned char *, const int *,
					const unsigned char *,
					int, int, int, int[]);
extern	unsigned char	*patlmatch(const unsigned char *, const int *,
					const unsigned char *,
					int, int, int, int[]);

#ifdef	__never__
extern	int	printf(const char *, ...) __printflike__(1, 2);
#endif
#ifdef	FOUND_SIZE_T
extern	char	*movebytes(const void *, void *, ssize_t);
extern	char	*movecbytes(const void *, void *, int, size_t);
#endif

extern	void	save_args(int, char **);
extern	int	saved_ac(void);
extern	char	**saved_av(void);
extern	char	*saved_av0(void);
extern	char	*searchfileinpath(char *__name, int __mode,
					int __file_mode, char *__path);
#define	SIP_ANY_FILE	0x00	/* Search for any file type		*/
#define	SIP_PLAIN_FILE	0x01	/* Search for plain files - not dirs	*/
#define	SIP_NO_PATH	0x10	/* Do not do PATH search		*/
#define	SIP_ONLY_PATH	0x20	/* Do only PATH search			*/
#define	SIP_NO_STRIPBIN	0x40	/* Do not strip "/bin" from PATH elem.	*/
#define	SIP_TYPE_MASK	0x0F	/* Mask file type related bits		*/

#ifndef	seterrno
extern	int	seterrno(int);
#endif
extern	void	set_progname(const char *);
extern	char	*get_progname(void);
extern	char	*get_progpath(void);
#if !defined(HAVE_GETEXECPATH) && defined(FOUND_SIZE_T)
extern	int	getexecpath(char *__buf, size_t __bufsize);
#endif

extern	void	setfp(void * const *);
extern	int	wait_chld(int);		/* for fspawnv_nowait() */
extern	int	geterrno(void);
extern	void	raisecond(const char *, long);
#ifdef	__never__
/*
 * sprintf() may be declared incorrectly somewhere else
 * e.g. in old BSD include files
 */
extern	int	sprintf(char *, const char *, ...);
#endif
extern	char	*ovstrcpy(char *, const char *);
extern	char	*strcatl(char *, ...);
#ifdef	FOUND_SIZE_T
extern	size_t	strlcatl(char *, size_t, ...);
#endif
extern	int	streql(const char *, const char *);
#ifdef	_SCHILY_WCHAR_H
extern	wchar_t	*wcscatl(wchar_t *, ...);
#ifdef	FOUND_SIZE_T
extern	size_t	wcslcatl(wchar_t *, size_t, ...);
#endif
extern	int	wcseql(const wchar_t *, const wchar_t *);
#endif
#ifdef	va_arg
extern	int	format(void (*)(char, void *), void *, const char *, va_list);
extern	int	fprformat(void *, const char *, va_list);
#else
extern	int	format(void (*)(char, void *), void *, const char *, void *);
extern	int	fprformat(void *, const char *, void *);
#endif

extern	int	ftoes(char *, double, int, int);
extern	int	ftofs(char *, double, int, int);
#ifdef	HAVE_LONGDOUBLE
extern	int	qftoes(char *, long double, int, int);
extern	int	qftofs(char *, long double, int, int);
#endif

/*PRINTFLIKE1*/
extern	int	js_error(const char *, ...) __printflike__(1, 2);
/*PRINTFLIKE2*/
extern	int	js_dprintf(int, const char *, ...) __printflike__(2, 3);
#ifdef	EOF	/* stdio.h has been included */
/*PRINTFLIKE2*/
extern	int	js_fprintf(FILE *, const char *, ...) __printflike__(2, 3);
#endif	/* EOF */
/*PRINTFLIKE1*/
extern	int	js_printf(const char *, ...) __printflike__(1, 2);
#ifdef	FOUND_SIZE_T
/*PRINTFLIKE3*/
extern	int	js_snprintf(char *, size_t, const char *, ...)
							__printflike__(3, 4);
#endif
/*PRINTFLIKE2*/
extern	int	js_sprintf(char *, const char *, ...) __printflike__(2, 3);

#ifdef	EOF	/* stdio.h has been included */
/*PRINTFLIKE2*/
extern	int	fgtprintf(FILE *, const char *, ...) __printflike__(2, 3);
#endif	/* EOF */
/*PRINTFLIKE1*/
extern	int	gtprintf(const char *, ...) __printflike__(1, 2);

#ifdef	FOUND_SIZE_T
extern	void	swabbytes(void *, ssize_t);
#endif
extern	char	**getmainfp(void);
extern	char	**getavp(void);
extern	char	*getav0(void);
extern	void	**getfp(void);
extern	int	flush_reg_windows(int);
#ifdef	FOUND_SIZE_T
extern	ssize_t	cmpbytes(const void *, const void *, ssize_t);
extern	int	cmpmbytes(const void *, const void *, ssize_t);
extern	ssize_t	cmpnullbytes(const void *, ssize_t);
#endif

#ifdef	nonono
#if	defined(HAVE_LARGEFILES)
/*
 * To allow this, we need to figure out how to do autoconfiguration for off64_t
 */
extern	FILE	*_fcons64(FILE *, int, int);
extern	FILE	*fdup64(FILE *);
extern	FILE	*fileluopen64(int, const char *);
extern	FILE	*fileopen64(const char *, const char *);
#ifdef	FOUND_OFF_T
extern	off64_t	filepos64(FILE *);
#endif
extern	FILE	*filereopen64(const char *, const char *, FILE *);
#ifdef	FOUND_OFF_T
extern	int	fileseek64(FILE *, off64_t);
extern	off64_t	filesize64(FILE *);
#endif
#ifdef	S_IFMT
extern	int	filestat64(FILE *, struct stat *);
#endif
extern	int	_openfd64(const char *, int);
#endif
#endif

#ifndef	NO_SCHILY_PRINT		/* Define to disable *printf() redirects */
#ifdef	SCHILY_PRINT
#ifdef	__never__
#ifndef	GT_ERROR
#undef	error
#define	error		js_error
#endif
#endif	/* __never__ */
#undef	dprintf
#define	dprintf		js_dprintf
#undef	fprintf
#define	fprintf		js_fprintf
#undef	printf
#define	printf		js_printf
#undef	snprintf
#define	snprintf	js_snprintf
#undef	sprintf
#define	sprintf		js_sprintf
#else
#ifndef	HAVE_SNPRINTF
#undef	snprintf
#define	snprintf	js_snprintf
#endif	/* HAVE_SNPRINTF */
#endif	/* SCHILY_PRINT */
#endif	/* NO_SCHILY_PRINT */

#ifndef	NO_SCHILY_GETLINE	/* Define to disable *getline() redirect */
#undef	getline
#define	getline		js_getline
#undef	fgetline
#define	fgetline	js_fgetline
#endif

#ifndef	NO_SCHILY_FEXEC		/* Define to disable fexec*() redirect */
#undef	fexecl
#define	fexecl		js_fexecl
#undef	fexecle
#define	fexecle		js_fexecle
#undef	fexecv
#define	fexecv		js_fexecv
#undef	fexecve
#define	fexecve		js_fexecve
#endif

#ifndef	NO_SCHILY_FSPAWN	/* Define to disable fspawn*() redirect */
#undef	fspawnv
#define	fspawnv		js_fspawnv
#undef	fspawnv_nowait
#define	fspawnv_nowait	js_fspawnv_nowait
#undef	fspawnl
#define	fspawnl		js_fspawnl
#endif

extern	int	js_mexval(int exval);
#ifdef	FOUND_SIZE_T
extern	void	*js_malloc(size_t size, char *msg);
extern	void	*js_realloc(void *ptr, size_t size, char *msg);
#endif
extern	char	*js_savestr(const char *s);

#ifdef	_SCHILY_JMPDEFS_H

/*
 * Special values for the "jmp" parameter.
 *
 * Control how the siglongjmp() should be handled:
 */
#define	JM_EXIT		((sigjmps_t *)-1) /* Call comexit(errno) instead */
#define	JM_RETURN	((sigjmps_t *)NULL) /* Return instead		 */

extern	int	js_jmexval(int exval);
#ifdef	FOUND_SIZE_T
extern	void	*js_jmalloc(size_t size, char *msg, sigjmps_t *jmp);
extern	void	*js_jrealloc(void *ptr, size_t size, char *msg,
							sigjmps_t *jmp);
#endif
extern	char	*js_jsavestr(const char *s, sigjmps_t *jmp);

extern	int	js_fjmexval(int exval);
#ifdef	EOF	/* stdio.h has been included */
#ifdef	FOUND_SIZE_T
extern	void	*js_fjmalloc(FILE *f, size_t size, char *msg,
						sigjmps_t *jmp);
extern	void	*js_fjrealloc(FILE *f, void *ptr, size_t size,
						char *msg, sigjmps_t *jmp);
#endif
extern	char	*js_fjsavestr(FILE *f, const char *s, sigjmps_t *jmp);
#endif	/* EOF */
#endif	/* _SCHILY_JMPDEFS_H */

#define	___mexval	js_mexval
#define	___malloc	js_malloc
#define	___realloc	js_realloc
#define	___savestr	js_savestr
#define	__jmexval	js_jmexval
#define	__jmalloc	js_jmalloc
#define	__jrealloc	js_jrealloc
#define	__jsavestr	js_jsavestr
#define	__fjmalloc	js_fjmalloc
#define	__fjmexval	js_fjmexval
#define	__fjrealloc	js_fjrealloc
#define	__fjsavestr	js_fjsavestr

#ifdef	__cplusplus
}
#endif

#if defined(_JOS) || defined(JOS)
#	ifndef	_SCHILY_JOS_IO_H
#	include <schily/jos_io.h>
#	endif
#endif

#if !defined(_SCHILY_LIBPORT_H) && !defined(NO_LIBPORT_H)
#include <schily/libport.h>
#endif
#if !defined(_SCHILY_HOSTNAME_H) && defined(USE_HOSTNAME_H)
#include <schily/hostname.h>
#endif

#endif	/* _SCHILY_SCHILY_H */
