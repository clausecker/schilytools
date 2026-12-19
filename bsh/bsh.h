/* @(#)bsh.h	1.75 19/04/07 Copyright 1985-2019 J. Schilling */
/*
 *	Bsh general definitions
 *
 *	Copyright (c) 1985-2019 J. Schilling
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

#include <schily/mconfig.h>
#include <schily/ccomdefs.h>
#include <schily/stdlib.h>
#include <schily/unistd.h>	/* Include sys/types.h for off_t */
#include <schily/string.h>
#include <schily/standard.h>
#include <schily/schily.h>
#include <schily/errno.h>
#include "bshconf.h"
#ifdef	SHORT_NAMES
#include "shortnames.h"
#endif


#define	F_NULL	(int (*)(void)) 0

#define	TEST			/* include test code */

/*
 * Our internal argc/argv structure.
 */
typedef struct {
	int	av_ac;
	char	*av_av[1];
} Argvec;

/*
 * Node for parsed command tree
 */
typedef struct Tnode {
	union ptr {
		struct Tnode	*tn_node;
		Argvec		*tn_avec;
		char		*tn_str;
	} tn_left, tn_right;
	long	tn_type;
} Tnode;

/*
 * Possible types for a Tnode
 */
/* XXX da das im switch vorkommt, sollte es ein int sein. d.h. < 0xFFFF */
#define	TYPMASK		0xFFFFL

#define	xntype(type)	((long)((type) & TYPMASK))
#define	ntype(np)	((long)((np)->tn_type & TYPMASK))
#define	quotetype(np)	((long)((np)->tn_type & ~TYPMASK))
#define	nlen(np)	((int)(((np)->tn_type & ~TYPMASK) >> 16))
#define	nsetlen(np, len)((np)->tn_type = LSTRING | (((int)(len)) << 16))
#define	sxnlen(len)	(LSTRING | (((int)(len)) << 16))

#define	STRING	0x0000L		/* simple non quoted string */
#define	LSTRING	0x0001L		/* non quoted string tagged with len arg */
#define	LIST	0x0002L		/* not used */
#define	VECTOR	0x0003L		/* not used */
#define	CMD	0x0004L		/* non parentheses'ed cmd list */
#define	NOQUOTE	0x00000L	/* non quoted string (same as STRING) */
#define	SQUOTE	0x10000L	/* sinlgle quoted string (\') */
#define	DQUOTE	0x20000L	/* double quoted string (") */
#define	BQUOTE	0x40000L	/* back quoted string (`) */
#define	NENV	0x100000L	/* This is a "env" setting Tnode */

#define	ERRPIPE	(('|'<<8)|'%')	/* pipe on stderr |% */
#define	ANDP	(('&'<<8)|'&')	/* conditional AND execution */
#define	ORP	(('|'<<8)|'|')	/* conditional OR  execution */
#define	OUTAPP	(('>'<<8)|'>')	/* redirect stdout (append mode) >> */
#define	ERRAPP	(('%'<<8)|'%')	/* redirect stderr (append mode) %% */
#define	DOCIN	(('<'<<8)|'<')	/* here document stdin redirection << */
#define	IDUP	(('<'<<8)|'&')	/* duplicate output fd n<& */
#define	ODUP	(('>'<<8)|'&')	/* duplicate output fd n>& */

/*
 * Possible flags for command execution
 */
#define	BGRND	0x0001		/* execute this command in background */
#define	ASYNC	0x0002		/* this command not to be waited for */
#define	PRPID	0x0004		/* print pid on fork() for this command */
#define	NOSIG	0x0008		/* ignore signals for this command */
#define	LOPRI	0x0010		/* execute this command with lower pri */
#define	NULIN	0x0020		/* set up /dev/null for stdin */
#define	SUBSH	0x2000		/* this process is a subshell */
#define	NOPGRP	0x4000		/* do no process group management at all */
#define	PGRP	0x8000		/* do no further process group setup */
#define	WALL	0x10000		/* wait for all childs */
#define	NOTMS	0x20000		/* do not print TIME info */
#define	ENV	0x40000		/* use builtin "env" for name=value */
#define	DIDFORK	0x80000		/* did fork already */
#define	NOVFORK	0x100000	/* do not vfork(), use shfork() instead */
#define	IGNENV	0x200000	/* this is a command from env -i ... */

/*
 * Global data
 */
extern int	ctlc;		/* SIGINT received, abort parsing/builtins  */
extern int	parseflg;	/* Shell is in parser			    */
extern int	vflg;		/* Verbose command execution		    */
extern int	iflg;		/* Intercative command execution (-i / tty) */
extern int	no_histflg;	/* Don't use ~/.history file.		    */
extern int	pfshell;	/* Be a pfexec shell			    */
extern int	mailcheck;	/* Mail check interval			    */
extern int	vac;		/* The arg count in global arg Argvec	$#  */
extern char	**vav;		/* The global arg Argvec		$*  */
extern sigtype	osig2;		/* Old Signal #2  (SIGINT)		    */
extern sigtype	osig3;		/* Old Signal #3  (SIGQUIT)		    */
extern sigtype	osig15;		/* Old Signal #15 (SIGTERM)		    */
extern sigtype	osig18;		/* Old Signal #18 (SIGTSTP)		    */
extern sigtype	osig21;		/* Old Signal #21 (SIGTTIN)		    */
extern sigtype	osig22;		/* Old Signal #22 (SIGTTOU)		    */
extern FILE	*gstd[];	/* The global stdio Argvec (std{in!out!err} */
extern FILE	*cmdfp;		/* File pointer to the current shell script */
extern int	ex_status;	/* The global exit status ($?)		    */
extern char	**evarray;	/* The environment array managed by us	    */
extern char	*prompts[];	/* A list of prompts used by the input editor */
extern FILE	*protfile;	/* File pointer used for the cmd protocol   */
#ifdef	VFORK
extern	char	*Vlist;		/* To free things allocated by vfork() child */
extern	char	*Vtmp;		/* To free things allocated by vfork() child */
extern	char	**Vav;		/* To free things allocated by vfork() child */
#endif

#define	MOREPROMPT	"> "
#define	EDITPROMPT	"edit> "

/*
 * bsh.c
 */
extern	sigret	intr(int sig);
extern	int	main(int ac, char **av, char **ev);
extern	BOOL	dofile(char *s, int tab, int flag,
						FILE **std, BOOL  jump);
extern	void	doopen(FILE *fd, char *s, int tab, int flag,
						FILE **std, BOOL  jump);
extern	void	process(FILE *f, int flag,
						FILE **std, BOOL  jump);
extern	int	berror(const char *s, ...) __printflike__(1, 2);
extern	char	*errstr(int err);
extern	void	close_other_files(FILE **std);
extern	char	*getuname(int uid);
extern	char	*getpwdir(char *name);
extern	char	*mypwhome(void);
extern	char	*myhome(void);
extern	void	exitbsh(int excode);

/*
 * parse.c
 */
extern	Tnode	*cmdline(int flag, FILE **std, int buildcmd);
extern	Tnode	*pword(void);
extern	char	*pstring(char *terms, int quotec);
extern	BOOL	argend(char *term, int quotec);
extern	int	skipwhite(void);
extern	void	eatline(void);
extern	void	syntax(char *s, ...) __printflike__(1, 2);

/*
 * signames.c
 */
#ifndef	HAVE_STRSIGNAL
extern	char	*strsignal(int sig);
#endif
#ifndef	HAVE_STR2SIG
extern	int	str2sig(const char *s, int *sigp);
#endif
#ifndef	HAVE_SIG2STR
EXPORT	int	sig2str(int sig, char *s);
#endif

/*
 * hashcmd.c
 */
extern	void	hashcmd(FILE **std);

/*
 * exec.c
 */
extern	int	execute(Tnode *cmd, int flag, FILE **std);
extern	int	execcmd(Argvec *vp, FILE **std, int flag);
extern	Argvec*	scan(Tnode *cmd);

/*
 * sys.c
 */
extern	void	start(Argvec * vp, FILE ** std, int flag);
extern	pid_t	shfork(int flag);
extern	void	pset(pid_t child, int flag);
extern	void	block_sigs(void);
extern	void	unblock_sigs(void);
extern	int	ewait(pid_t child, int flag);
extern	int	fexec(char **path, char *name,
						FILE *in, FILE *out, FILE *err,
						char **av, char **env);
extern	char	*_findinpath(char *name, int mode, BOOL plain_file);

/*
 * builtin.c
 */
extern	void	wrong_args(Argvec *vp, FILE **std);
extern	void	unimplemented(Argvec *vp, FILE **std);
extern	BOOL	busage(Argvec *vp, FILE **std);
extern	BOOL	toint(FILE **std, char *s, int *i);
extern	BOOL	tolong(FILE **std, char *s, long *l);
#ifdef	_SCHILY_UTYPES_H
extern	BOOL	tollong(FILE **std, char *s, Llong *ll);
#endif
extern	BOOL	builtin(Argvec *vp, FILE **std, int flag);

/*
 * call.c
 */
extern	void	bsignal(Argvec *vp, FILE **std, int flag);
extern	void	esigs(void);
extern	void	bfunc(Argvec *vp, FILE **std, int flag);
extern	void	breturn(Argvec *vp, FILE **std, int flag);
extern	BOOL	func_call(Argvec *vp, FILE **std, int flag);
extern	char	*map_func(char *name);

/*
 * call.c
 */
extern	void	push(int id);
extern	void	freestack(void);
extern	char	*cons_args(Argvec *vp, int n);
extern	void	bif(Argvec *vp, FILE **std, int flag);
extern	void	bfor(Argvec *vp, FILE **std, int flag);
extern	void	bloop(Argvec *vp, FILE **std, int flag);
extern	void	bread(Argvec *vp, FILE **std, int flag);
extern	void	bswitch(Argvec *vp, FILE **std, int flag);

/*
 * dirs.c
 */
extern	void	update_cwd(void);
extern	void	bpwd(Argvec *vp, FILE **std, int flag);
extern	void	bdirs(Argvec *vp, FILE **std, int flag);
extern	void	bcd(Argvec *vp, FILE **std, int flag);

/*
 * test.c
 */
extern	void	bcompute(Argvec *vp, FILE **std, int flag);
extern	void	btest(Argvec *vp, FILE **std, int flag);
extern	void	bexpr(Argvec *vp, FILE **std, int flag);
extern	BOOL	test(Argvec *vp, FILE **std);
extern	BOOL	is_dir(char *name);

/*
 * input.c
 */
extern	int	nextch(void);
extern	int	peekch(void);
extern	void	ungetch(int c);
extern	char	*nextline(void);
extern	FILE	*setinput(FILE *f);
extern	void	sclearerr(void);
extern	void	pushline(char *s);
extern	void	quote(void);
extern	void	unquote(void);
extern	int	quoting(void);
extern	void	dquote(void);
extern	void	undquote(void);
extern	int	dquoting(void);
extern	void	xquote(void);
extern	void	unxquote(void);
extern	int	begina(int flg);
extern	int	getbegina(void);
extern	int	setbegina(void);

/*
 * limit.c
 */
extern	void	blimit(Argvec *vp, FILE **std, int flag);
extern	void	prtime(FILE **std, long sec, long usec);
extern	void	btime(Argvec *vp, FILE **std, int flag);
extern	void	inittime(void);
extern	void	setstime(void);
#ifdef	RUSAGE_SELF
extern	void	getpruself(struct rusage *prusage);
extern	void	getpruchld(struct rusage *prusage);
extern	void	prtimes(FILE **std,
					struct rusage *prusage);
extern	void	rusagesub(struct rusage *pru1,
					struct rusage *pru2);
extern	void	rusageadd(struct rusage *pru1,
					struct rusage *pru2);
#endif

/*
 * expand.c
 */
extern	BOOL	any_match(char *s);
extern	Tnode	*expand(char *s);
extern	Tnode	*bexpand(char *s);
extern	int	bsh_hop_dirs(char *name, char **np);

/*
 * inputc.c
 */
extern	FILE	*getinfile(void);
extern	int	get_histlen(void);
extern	void	chghistory(char *cp);
extern	void	histrange(unsigned *firstp,
					unsigned *lastp,
					unsigned *nextp);
extern	void	init_input(void);
extern	int	getnextc(void);
extern	int	nextc(void);
extern	void	space(int n);
extern	void	append_line(char *linep, unsigned int len,
							unsigned int pos);
extern	char	*match_hist(char *pattern);
extern	char	*make_line(int (*f)(FILE *), FILE *arg);
extern	char	*get_line(int n, FILE *f);

/*
 * Keep #defines in sync with include/schily/shedit.h
 */
#define	HI_NOINTR	0	/* History traversal noninterruptable	*/
#define	HI_INTR		1	/* History traversal is interruptable	*/
#define	HI_NONUM	2	/* Do not print numbers			*/
#define	HI_TAB		4	/* Print TABs				*/
#define	HI_REVERSE	8	/* Print in reverse order		*/
#define	HI_PRETTYP	16	/* Pretty Type non-printable chars	*/
#define	HI_ANSI_NL	32	/* Convert ASCII newlines to ANSI nl	*/
extern	int	put_history(FILE *f, int flg,
					int _first, int _last, char *_subst);
extern	int	search_history(int flg,
					int _first, char *_pat);
extern	int	remove_history(int flg,
					int _first, char *_pat);
extern	void	save_history(int flg);
extern	void	read_init_history(void);
extern	void	readhistory(FILE *f);

/*
 * ttymodes.c
 */
extern	void	reset_line_disc(void);
extern	void	reset_tty_pgrp(void);
extern	void	reset_tty_modes(void);
extern	void	set_append_modes(FILE *f);
extern	void	set_insert_modes(FILE *f);
extern	void	get_tty_modes(FILE *f);
extern	pid_t	tty_getpgrp(int f);
extern	int	tty_setpgrp(int f, pid_t pgrp);

/*
 * testmail.c
 */
extern	void	testmail(void);

/*
 * oldhistory.c
 */
#ifndef	INTERACTIVE
extern	int	high_hist(void);
extern	BOOL	treeequal(Tnode *cmd, Tnode *ocmd);
extern	void	h_append(Tnode *cmd);
extern	void	lr_used(int nr);
extern	void	printtree(FILE *f, Tnode *cmd);
extern	void	phistory(BOOL);
extern	void	hi_list(FILE *);
extern	BOOL	sethistory(char *);
extern	void	inithistory(void);
#endif

/*
 * evops.c
 */
extern	char	*getcurenv(char *name);
extern	void	ev_init(char **evp);
extern	void	ev_insert(char *val);
extern	void	ev_ins(char *val);
extern	void	ev_delete(char *name);
extern	void	ev_inc(void);
extern	void	ev_list(FILE *fp);
extern	BOOL	ev_eql(char *name, char *tval);
extern	void	inituser(void);
extern	void	inithostname(void);
extern	void	initprompt(void);
extern	BOOL	ev_set_locked(char *val);

/*
 * alloc.c
 */
extern	void	*Jfree(void *t, void *chain);
#ifndef	_SCHILY_DBGMALLOC_H
#ifdef	D_MALLOC
extern	void	*dbg_malloc(size_t size,
							char *file, int line);
extern	void	*dbg_calloc(size_t nelem, size_t elsize,
							char *file, int line);
extern	void	*dbg_realloc(void *t, size_t size,
							char *file, int line);
#define	malloc(s)			dbg_malloc(s, __FILE__, __LINE__)
#define	calloc(n, s)			dbg_calloc(n, s, __FILE__, __LINE__)
#define	realloc(t, s)			dbg_realloc(t, s, __FILE__, __LINE__)
#endif
extern	size_t	apsize(char *t);
extern	void	freechecking(BOOL val);
extern	void	nomemraising(BOOL val);
extern	void	aprintfree(FILE *f);
extern	void	aprintlist(FILE *f, long l);
extern	void	aprintchunk(FILE *f, long l);
#endif	/* _SCHILY_DBGMALLOC_H */

extern	void	balloc(Argvec *vp, FILE **std, int flag);

extern	void	*get_heapbeg(void);
extern	void	*get_heapend(void);

/*
 * wait3.c
 */
#ifndef	_LFS64_ASYNCHRONOUS_IO		/* Hack for Solaris >= 2.6 */
#ifndef	HAVE_WAIT3
#ifdef	HAVE_WAITID
#ifdef	RUSAGE_SELF
#ifdef	_SCHILY_WAIT_H			/* Needed for WAIT_T */

/*
 * XXX if this no longer compiles on UnixWare, change back pid_t to int
 * XXX here and in wait3.c
 */
extern	pid_t	wait3(WAIT_T *status, int options,
						struct rusage *rusage);
#endif
#endif
#endif
#endif
#endif

/*
 * pfexec.c
 */
extern	void	pfinit(void);
extern	void	pfend(void);
extern	int	pfexec(char **path, char *name,
						FILE *in, FILE *out, FILE *err,
						char **av, char **env);
