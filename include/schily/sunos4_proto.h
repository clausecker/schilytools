/* @(#)sunos4_proto.h	1.3 13/09/14 Copyright 2013 J. Schilling */
/*
 *	Prototypes for POSIX standard functions that are missing on SunOS-4.x.
 *
 *	Copyright (c) 2013 J. Schilling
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


#ifndef _SCHILY_SUNOS4_PROTO_H
#define	_SCHILY_SUNOS4_PROTO_H

#ifndef	_SCHILY_MCONFIG_H
#include <schily/mconfig.h>
#endif

#ifdef	__cplusplus
extern "C" {
#endif

/*
 * ctype.h
 */
#if	defined(_SCHILY_CTYPE_H) || defined(_SCHILY_WCTYPE_H)
extern	int		tolower(int __c);
extern	int		toupper(int __c);
#endif

/*
 * pwd.h
 */
#ifdef	_SCHILY_PWD_H
extern	void		endpwent(void);
#endif

/*
 * poll.h
 */
/*#ifdef	_sys_poll_h*/
#ifdef	_SCHILY_POLL_H
extern	int		poll(struct pollfd __fds[], unsigned long __nfds,
				int __timeout);
#endif

/*
 * schily/hostname.h
 */
#ifdef	_SCHILY_HOSTNAME_H
extern	int		gethostname(char *name, int namelen);
extern	int		getdomainname(char *name, int namelen);
#endif

/*
 * signal.h
 */
#ifdef	_SCHILY_SIGNAL_H
extern	int		killpg(pid_t __pgrp, int __sig);
extern	int		sigvec(int __sig, struct sigvec *__nvec,
				struct sigvec *__ovec);
#endif

/*
 * stdio.h
 */
#ifdef	_INCL_STDIO_H
extern	int		fclose(FILE *__stream);
/*
 * XXX libshedit contains #define fflush(a) (0) that would cause a syntax error
 * XXX on a K&R compiler.
 */
#ifndef	fflush
extern	int		fflush(FILE *__stream);
#endif
extern	int		fgetc(FILE *__stream);
extern	int		_filbuf(FILE *__stream);
extern	int		_flsbuf(int __c, FILE *__stream);
extern	int		fputc(int __c, FILE *__stream);
extern	int		fputs(const char *__s, FILE *__stream);
extern	int		fprintf(FILE *__stream, const char * __format, ...);
extern	size_t		fread(void *__ptr, size_t __size, size_t __nitems,
				FILE *__stream);
extern	int		fseek(FILE *__stream, long __offset, int __whence);
extern	size_t		fwrite(void *__ptr, size_t __size, size_t __nitems,
				FILE *__stream);
extern	int		pclose(FILE *__stream);
extern	void		rewind(FILE *__stream);
extern	void		setbuf(FILE *__stream, char *__buf);
extern	int		setvbuf(FILE *__stream, char *__buf, int __type,
				size_t __size);
extern	int		scanf(const char * __format, ...);
extern	int		sscanf(const char * __s, const char * __format, ...);
extern	int		ungetc(int __c, FILE *__stream);
#ifdef	_SCHILY_VARARGS_H
extern	int		vfprintf(FILE *__stream, const char *__format,
				va_list __ap);
#endif
extern	void		perror(const char *__s);
extern	int		printf(const char * __format, ...);

/* Kommt von libschily */
/*PRINTFLIKE3*/
extern	int		snprintf(char * __s, size_t __n,
					const char * __format, /* args*/ ...)
							__printflike__(3, 4);
#endif

/*
 * stdlib.h
 */
#ifdef	_INCL_STDLIB_H
/*
 * XXX cdda2wav includes a #define atexit(f) on_exit(f, 0) that
 * XXX would cause syntax errors with the next prototype on a K&R compiler.
 */
#ifndef	atexit
extern	int		atexit(void (*__func)(void));
#endif
extern	int		on_exit(void (*__procp)(void), caddr_t __arg);
extern	char *		ecvt(double __value, int __ndigit, int * __decpt,
				int * __sign);
/*
 * XXX Sun has extern int free(), but GCC has extern void free() in stdlib.h
 */
/*extern	void		free(void *__ptr);*/
extern	char *		fcvt(double __value, int __ndigit, int * __decpt,
				int * __sign);
extern	char *		gcvt(double __value, int __ndigit, char * __buf);
extern	int		mkstemp(char *__template);
extern	char *		mktemp(char *__template);
extern	int		putenv(char *__string);
extern	long		strtol(const char * __str, char ** __endptr,
				int __base);
extern	int		system(const char *_string);
extern	void *		valloc(size_t __size);
#endif

/*
 * string.h
 */
#ifdef	_SCHILY_STRING_H
extern	void *		memchr(const void *__s, int __c, size_t __n);
extern	int		strcoll(const char *__s1, const char *__s2);
extern	int		strncasecmp(const char *__s1, const char *__s2,
				size_t __n);

/*
 * strings.h
 */
extern	void		bcopy(const void *__s1, void *__s2, size_t __n);
extern	void		bzero(void *__s, size_t __n);
#endif

/*
 * sys/file.h
 */
#ifdef	_SCHILY_FCNTL_H
extern	int		flock(int __fd, int __operation);
#endif

/*
 * sys/mman.h
 */
#ifdef	_SCHILY_MMAN_H
extern	int		mlock(caddr_t __addr, size_t __len);
extern	int		mlockall(int __flags);
#endif

/*
 * sys/resource.h
 */
#ifdef	_SCHILY_RESOURCE_H
extern	int		getrlimit(int __resource, struct rlimit *__rlp);
extern	int		setrlimit(int __resource, const struct rlimit *__rlp);
extern	int		getrusage(int __who, struct rusage *__r_usage);
extern	int		getpriority(int __which, int __who);
extern	int		setpriority(int _which, int __who, int __value);

extern	pid_t		wait3(int *__statusp, int __options,
				struct rusage *__rusage);
#endif

/*
 * sys/shm.h
 */
#ifdef	_SCHILY_SHM_H
extern	void *		shmat(int __shmid, const void *__shmaddr, int __shmflg);
extern	int		shmctl(int __shmid, int __cmd, struct shmid_ds *__buf);
extern	int		shmget(key_t __key, size_t __size, int __shmflg);
#endif

/*
 * sys/socket.h
 */
#ifdef	_SCHILY_SOCKET_H
extern	int		connect(int __s, const struct sockaddr *__name,
				int __namelen);
extern	int		socket(int __domain, int __type, int __protocol);
extern	int		getsockopt(int __s, int __level, int __optname,
				void *__optval, int *__optlen);
extern	int		setsockopt(int __s, int __level, int __optname,
				const void *__optval, int __optlen);
extern	int		getpeername(int __s, struct sockaddr *__name,
				socklen_t *__namelen);
extern	int		socketpair(int __domain, int __type, int __protocol,
				int __sv[2]);
#endif

/*
 * sys/stat.h
 */
#ifdef	_INCL_SYS_STAT_H
extern	int		stat(const char * __path, struct stat * __buf);
extern	int		lstat(const char * __path, struct stat * __buf);
extern	int		fchmod(int __fildes, mode_t __mode);
extern	int		fstat(int __filedes, struct stat * __buf);
extern	int		mknod(const char *__path, mode_t __mode, dev_t __dev);
#endif

/*
 * sys/time.h
 */
#ifdef	_INCL_SYS_TIME_H
extern	int		gettimeofday(struct timeval *__tp, void *__tzp);
extern	int		settimeofday(struct timeval *__tp, void *__tzp);
extern	int		utimes(const char *__path,
				const struct timeval __times[2]);
extern	int		select(int __nfds, fd_set * __readfds,
				fd_set * __writefds, fd_set * __errorfds,
				struct timeval * __timeout);

#endif

/*
 * sys/timeb.h
 */
#ifdef	_sys_timeb_h
extern	int		ftime(struct timeb *__tp);
#endif

/*
 * time.h
 */
#ifdef	_SCHILY_TIME_H
extern	clock_t		clock(void);
extern	time_t		mktime(struct tm *__timeptr);
extern	size_t		strftime(char * _s, size_t _maxsize,
					const char * __format,
					const struct tm * __timeptr);
extern	time_t		time(time_t *__tloc);
#endif

/*
 * unistd.h
 */
#ifdef	_SCHILY_UNISTD_H
/*extern	int		chdir(const char *__path);*/
extern	int		fchdir(int __fildes);
extern	int		fsync(int __fildes);
extern	int		getdtablesize(void);
extern	long		gethostid(void);
extern	int		getopt(int __argc, char * const __argv[],
				const char *__optstring);
extern	int		ioctl(int __fildes, int __request, /* arg */ ...);
extern	int		lockf(int __fildes, int __function, off_t __size);
extern	int		rcmd(char **__ahost, unsigned short __inport,
				const char *__luser, const char *__ruser,
				const char *__cmd, int *__fd2p);
extern	ssize_t		readlink(const char * __path, char * __buf,
				size_t __bufsiz);
extern	int		rename(const char *__old, const char *__new);
extern	int		setreuid(uid_t __ruid, uid_t __euid);
extern	int		seteuid(uid_t __euid);
extern	int		setegid(gid_t __egid);

extern	int		symlink(const char *__name1, const char *__name2);
extern	void		sync(void);

extern	int		truncate(const char *__path, off_t __length);
extern	int		ftruncate(int __fildes, off_t __length);

extern	int		brk(void *__endds);
/*extern	void *		sbrk(intptr_t __incr);*/
extern	void *		sbrk(Intptr_t __incr);

/*extern	int		usleep(useconds_t __useconds);*/
extern	int		usleep(unsigned __useconds);
#endif

#ifdef	__cplusplus
}
#endif

#endif	/* _SCHILY_SUNOS4_PROTO_H */
