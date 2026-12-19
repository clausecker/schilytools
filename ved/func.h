/* @(#)func.h	1.72 18/10/14 Copyright 1984-2018 J. Schilling */
/*
 *	Definitions for global functions in VED
 *
 *	Copyright (c) 1984-2018 J. Schilling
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

/*
 * ved.c
 */
extern	int	main(int argc, char **argv);
extern	void	settmodes(ewin_t *wp);
extern	void	rsttmodes(ewin_t *wp);

/*
 * edit.c
 */
extern	void	edit(ewin_t *wp);

/*
 * binding.c
 */
extern	void	init_binding(void);
extern	void	bindcmd(ewin_t *wp, Uchar *cmd, int cmdlen);

/*
 * vedtmpops.c
 */
extern	void	put_vedtmp(ewin_t *wp, BOOL inedit);
extern	BOOL	get_vedtmp(ewin_t *wp, epos_t *posp, int *colp);

/*
 * cmds.c
 */
extern 	void	vnorm(ewin_t *wp);
extern	void	vsnorm(ewin_t *wp);
extern	void	vnl(ewin_t *wp);
extern	void	vsnl(ewin_t *wp);
extern	void	verror(ewin_t *wp);
extern	void	modified(ewin_t *wp);
extern	void	vmode(ewin_t *wp);
extern	void	vwhere(ewin_t *wp);
extern	void	vewhere(ewin_t *wp);
extern	void	vswhere(ewin_t *wp);
extern	void	vsewhere(ewin_t *wp);
extern	void	vquote(ewin_t *wp);
extern	void	v8cntlq(ewin_t *wp);
extern	void	v8quote(ewin_t *wp);
extern	void	vhex(ewin_t *wp);
extern	void	vopen(ewin_t *wp);
extern	void	vsopen(ewin_t *wp);
extern	void	vhelp(ewin_t *wp);

/*
 * quitcmds.c
 */
extern	BOOL	bakbuf(ewin_t *wp, BOOL force);
extern	BOOL	writebuf(ewin_t *wp, BOOL force);
extern	void	vbackup(ewin_t *wp);
extern	void	vquit(ewin_t *wp);
extern	void	eexit(ewin_t *wp);
extern	void	vsuspend(ewin_t *wp);

/*
 * execcmds.c
 */
extern	void	vexec(ewin_t *wp);
extern	void	vtexec(ewin_t *wp);
extern	void	vsexec(ewin_t *wp);
extern	int	spawncmd(ewin_t *wp, char *name, char *arg);
extern	BOOL	white(int ch);

/*
 * numbercmds.c
 */
extern	void	initnum(void);
extern	void	vmult(ewin_t *wp);
extern	void	vsmult(ewin_t *wp);
extern	void	vnum(ewin_t *wp);

/*
 * cursorcmds.c
 */
extern	BOOL	dosnl(ewin_t *wp, epos_t pos);
extern	void	vforw(ewin_t *wp);
extern	void	vsforw(ewin_t *wp);
extern	void	vwforw(ewin_t *wp);
extern	void	vswforw(ewin_t *wp);
extern	void	vrev(ewin_t *wp);
extern	void	vsrev(ewin_t *wp);
extern	void	vwrev(ewin_t *wp);
extern	void	vswrev(ewin_t *wp);
extern	void	vup(ewin_t *wp);
extern	void	vsup(ewin_t *wp);
extern	void	vpup(ewin_t *wp);
extern	void	vspup(ewin_t *wp);
extern	void	vdown(ewin_t *wp);
extern	void	vsdown(ewin_t *wp);
extern	void	vpdown(ewin_t *wp);
extern	void	vspdwn(ewin_t *wp);
extern	void	vpageup(ewin_t *wp);
extern	void	vspageup(ewin_t *wp);
extern	void	vpagedwn(ewin_t *wp);
extern	void	vspagedwn(ewin_t *wp);
extern	void	vend(ewin_t *wp);
extern	void	vsend(ewin_t *wp);
extern	void	vpend(ewin_t *wp);
extern	void	vspend(ewin_t *wp);
extern	void	vbegin(ewin_t *wp);
extern	void	vsbegin(ewin_t *wp);
extern	void	vpbegin(ewin_t *wp);
extern	void	vspbegin(ewin_t *wp);
extern	void	vtop(ewin_t *wp);
extern	void	vstop(ewin_t *wp);
extern	void	vbottom(ewin_t *wp);
extern	void	vsbottom(ewin_t *wp);
extern	void	vadjwin(ewin_t *wp);
extern	void	vredisp(ewin_t *wp);
extern	void	vltopwin(ewin_t *wp);
extern	void	vbrack(ewin_t *wp);

/*
 * delcmds.c
 */
extern	void	delchars(ewin_t *wp, epos_t numchars);
extern	void	rubchars(ewin_t *wp, epos_t numchars);
extern	void	vdel(ewin_t *wp);
extern	void	vrub(ewin_t *wp);
extern	void	vwdel(ewin_t *wp);
extern	void	vwrub(ewin_t *wp);
extern	void	vkill(ewin_t *wp);
extern	void	vpkill(ewin_t *wp);
extern	void	vskill(ewin_t *wp);
extern	void	vundel(ewin_t *wp);

/*
 * searchcmds.c
 */
extern	void	vsearch(ewin_t *wp);
extern	void	vssearch(ewin_t *wp);
extern	void	vrsearch(ewin_t *wp);
extern	void	vsrsearch(ewin_t *wp);
extern	void	vagainsrch(ewin_t *wp);
extern	void	vsagainsrch(ewin_t *wp);
extern	void	vrevsrch(ewin_t *wp);
extern	void	vsrevsrch(ewin_t *wp);
extern	void	not_found(ewin_t *wp);

/*
 * filecmds.c
 */
extern	void	vread(ewin_t *wp);
extern	void	vwrite(ewin_t *wp);
extern	void	vchange(ewin_t *wp);
extern	BOOL	change_file(ewin_t *wp, Uchar	*file);
extern	void	fchange(ewin_t *wp, Uchar	*file);
extern	void	vswrite(ewin_t *wp);

/*
 * tmpfiles.c
 */
extern	FILE	*tmpfopen(ewin_t *wp, Uchar *name, char *mode);
extern	void	tmpsetup(void);
extern	void	takepath(Uchar *pathname, int pathsize,
					Uchar *name);
extern	void	tmpopen(ewin_t *wp);
extern	void	tmpcleanup(ewin_t *wp, BOOL force);

/*
 * takecmds.c
 */
extern	void	vcleartake(ewin_t *wp);
extern	void	vlsave(ewin_t *wp);
extern	void	vpsave(ewin_t *wp);
extern	void	vcsave(ewin_t *wp);
extern	void	vwsave(ewin_t *wp);
extern	void	vssave(ewin_t *wp);
extern	void	vgetclr(ewin_t *wp);
extern	void	vget(ewin_t *wp);
extern	void	vsgetclr(ewin_t *wp);
extern	void	vsget(ewin_t *wp);
extern	void	vtname(ewin_t *wp);
extern	void	vwrtake(ewin_t *wp);

/*
 * markcmds.c
 */
extern	void	setmark(ewin_t *wp, epos_t newmark);
extern	void	resetmark(ewin_t *wp);
extern	void	vjumpmark(ewin_t *wp);
extern	void	vexchmarkdot(ewin_t *wp);
extern	void	vclearmark(ewin_t *wp);
extern	void	vsetmark(ewin_t *wp);

/*
 * screen.c
 */
extern	void	update(ewin_t *wp);
extern	void	setwindow(ewin_t *wp);
extern	void	newwindow(ewin_t *wp);
extern	int	getindent(ewin_t *wp);
extern	void	setpos(ewin_t *wp);
extern	BOOL	setcursor(ewin_t *wp);
extern	epos_t	countpos(ewin_t *wp, epos_t x, epos_t y,
					cpos_t * pos);
extern	epos_t	findcol(ewin_t *wp, int h, epos_t x);
extern	void	dispup(ewin_t *wp, epos_t old, epos_t new);
extern	int	realvp(ewin_t *wp, cpos_t * pos);
extern	int	realhp(ewin_t *wp, cpos_t * pos);
extern	void	typescreen(ewin_t *wp, epos_t x, int col, epos_t y);

/*
 * ctab.c
 */
extern	void	init_charset(ewin_t *wp);

/*
 * movedot.c
 */
extern	epos_t	forwword(ewin_t *wp, epos_t start, ecnt_t n);
extern	epos_t	revword(ewin_t *wp, epos_t start, ecnt_t n);
extern	epos_t	forwline(ewin_t *wp, epos_t start, ecnt_t n);
extern	epos_t	revline(ewin_t *wp, epos_t start, ecnt_t n);
extern	epos_t	forwpara(ewin_t *wp, epos_t start, ecnt_t n);
extern	epos_t	revpara(ewin_t *wp, epos_t start, ecnt_t n);

/*
 * storage.c
 */
extern	void	insert(ewin_t *wp, Uchar* str, long size);
extern	void	delete(ewin_t *wp, epos_t size);
extern	void	rubout(ewin_t *wp, epos_t size);
extern	BOOL	loadfile(ewin_t *wp, Uchar* filename,
						BOOL newdefault);
extern	BOOL	savefile(ewin_t *wp, epos_t begin, epos_t end,
						FILE *  f, char *name);
extern	BOOL	backsavefile(ewin_t *wp, epos_t begin, epos_t end,
						FILE *  f, char *name);
extern	void	getfile(ewin_t *wp, FILE *  f, epos_t size,
						char *name);
extern	void	backgetfile(ewin_t *wp, FILE *  f, epos_t size,
						char *name);
extern	BOOL	isdos(ewin_t *wp);
extern	int	extract(ewin_t *wp, epos_t begin, Uchar *str,
						int size);
extern	int	extr_line(ewin_t *wp, epos_t begin, char *str,
						int size);
extern	int	retractline(ewin_t *wp, epos_t begin, char *str,
						int size);
#ifdef	_BUFFER_H
extern	void	clearifwpos(ewin_t *wp, headr_t *this);
#endif
extern	void	clearwpos(ewin_t *wp);
extern	void	findwpos(ewin_t *wp, epos_t new);
#ifdef	_BUFFER_H
extern	void	findpos(ewin_t *wp, epos_t pos,
						headr_t ** returnlink,
						int *returnpos);
#endif

/*
 * terminal.c
 */
extern	Uchar	*t_start(ewin_t *wp);
extern	void	t_begin(void);
extern	void	t_done(void);
extern	void	t_error(ewin_t *wp, char *s);
extern	void	t_home(ewin_t *wp);
extern	void	t_left(ewin_t *wp, int n);
extern	void	t_right(ewin_t *wp, int n);
extern	void	t_up(ewin_t *wp, int n);
extern	void	t_down(ewin_t *wp, int n);
extern	void	t_move(ewin_t *wp, int row, int col);
extern	void	t_move_abs(ewin_t *wp, int row, int col);
extern	void	t_clear(ewin_t *wp);
extern	void	t_cleos(ewin_t *wp);
extern	void	t_cleol(ewin_t *wp);
extern	void	t__cleol(ewin_t *wp, int do_move);
extern	void	t_insch(ewin_t *wp, char *str);
extern	void	t_insln(ewin_t *wp, int n);
extern	void	t_delch(ewin_t *wp, int n);
extern	void	t_delln(ewin_t *wp, int n);
extern	void	t_alt(char *str);
extern	void	t_setscroll(ewin_t *wp, int beg, int end);
extern	void	t_scrup(ewin_t *wp, int n);
extern	void	t_scrdown(ewin_t *wp, int n);

/*
 * cmdline.c
 */
extern	void	wait_for_confirm(ewin_t *wp);
extern	void	wait_continue(ewin_t *wp);
/* PRINTFLIKE3 */
extern	int	getcmdchar(ewin_t *wp, char *ans,
					char *msg, ...) __printflike__(3, 4);
/* PRINTFLIKE4 */
extern	int	getcmdline(ewin_t *wp, Uchar *result, int len,
					char *msg, ...) __printflike__(4, 5);
/* PRINTFLIKE5 */
extern	int	getccmdline(ewin_t *wp, int c, Uchar* result, int len,
					char *msg, ...) __printflike__(5, 6);

/*
 * io.c
 */
extern	echar_t	gchar(ewin_t *wp);
extern	echar_t	nigchar(ewin_t *wp);
extern	int	getnextc(ewin_t *wp);
extern	int	nigetnextc(ewin_t *wp);
extern	void	flushprot(ewin_t *wp);
extern	void	deleteprot(void);
extern	void	newprot(ewin_t *wp);
extern	void	openrecoverfile(ewin_t *wp, char *name);
extern	Uchar	*getrecoverfile(epos_t *posp, int *colp);
extern	int	putoutchar(int c);
extern	void	addchar(int c);
extern	void	onmark(void);
extern	void	offmark(void);
extern	void	addstr(Uchar *s);
extern	void	output(Uchar *s);
extern	void	printfield(Uchar *str, int len);
extern	void	printstring(Uchar *str, int nchars);
extern	void	ringbell(void);
extern	int	_bflush(int c);
extern	int	_bufflush(void);

/*
 * fileio.c
 */
extern	int	stmpfmodes(Uchar *name);
extern	FILE	*openerrmsg(Uchar *name, char *mode);
extern	FILE	*opencomerr(ewin_t *wp, Uchar *name, char *mode);
extern	FILE	*opensyserr(ewin_t *wp, Uchar *name, char *mode);
extern	int	readsyserr(ewin_t *wp, FILE *  f,
					void *buf, int len, Uchar *name);
extern	int	writesyserr(ewin_t *wp, FILE *  f,
					void *buf, int len, Uchar *name);
extern	int	writebsyserr(ewin_t *wp, FILE *  f,
					void *buf, int len, Uchar *name);
extern	int	writeerrmsg(ewin_t *wp, FILE *  f,
					void *buf, int len, Uchar *name);
/* PRINTFLIKE2 */
extern	void	exitcomerr(ewin_t *wp,
					char *fmt, ...) __printflike__(2, 3);
/* PRINTFLIKE3 */
extern	void	excomerrno(ewin_t *wp, int err,
					char *fmt, ...) __printflike__(3, 4);

/*
 * filesubs.c
 */
extern	void	lockfile(ewin_t *wp, char *filename);
extern	void	writelockmsg(ewin_t *wp);
extern	int	lockfd(int f);
extern	int	getfmodes(Uchar *name);
extern	long	gftime(char *file);
extern	BOOL	readable(Uchar *name);
extern	BOOL	writable(Uchar *name);
extern	BOOL	wrtcheck(ewin_t *wp, BOOL  err);
extern	BOOL	modcheck(ewin_t *wp);

/*
 * take.c
 */
extern	void	settakename(ewin_t *wp, Uchar *name);
extern	Uchar	*findtake(ewin_t *wp, Uchar *name);
extern	void	backuptake(ewin_t *wp);
extern	void	loadtake(ewin_t *wp);
extern	void	deletetake(void);
extern	int	fcopy(ewin_t *wp, FILE * from, FILE * to,
					epos_t size, char *fromname,
					char *toname);

/*
 * message.c
 */
extern	void	initmessage(ewin_t *wp);
extern	void	initmsgsize(ewin_t *wp);
/* PRINTFLIKE2 */
extern	void	writemsg(ewin_t *wp,
					char *str, ...) __printf0like__(2, 3);
extern	void	writenum(ewin_t *wp, ecnt_t num);
extern	void	writetake(ewin_t *wp, Uchar *str);
extern	void	namemsg(Uchar* name);
/* PRINTFLIKE2 */
extern	void	writeerr(ewin_t *wp,
					char *str, ...) __printflike__(2, 3);
/* PRINTFLIKE2 */
extern	void	writeserr(ewin_t *wp,
					char *str, ...) __printflike__(2, 3);
/* PRINTFLIKE2 */
extern	void	write_errno(ewin_t *wp,
					char *msg, ...) __printflike__(2, 3);
extern	void	defaultinfo(ewin_t *wp, Uchar *str);
extern	void	defaulterr(ewin_t *wp, Uchar *str);
extern	void	refreshmsg(ewin_t *wp);
extern	void	refreshsysline(ewin_t *wp);
extern	void	write_systemline(ewin_t *wp);
extern	void	abortmsg(ewin_t *wp);
extern	void	nomarkmsg(ewin_t *wp);

/*
 * search.c
 */
extern	BOOL	issimple(Uchar* pattern, int length);
extern	epos_t	srevchar(ewin_t *wp, epos_t begin, int ch);
extern	epos_t	search(ewin_t *wp, epos_t begin,
					Uchar *pattern, int size, int domark);
extern	epos_t	reverse(ewin_t *wp, epos_t begin,
					Uchar *pattern, int size, int domark);

/*
 * ttymodes.c
 */
extern	void	get_modes(ewin_t *wp);
extern	void	set_modes(void);
extern	void	set_oldmodes(void);

/*
 * macro.c
 */
extern	char *	myhome(void);
extern	void	macro_init(ewin_t *wp);
extern	void	vxmac(ewin_t *wp);
extern	void	vmac(ewin_t *wp);
extern	int	gmacro(void);
extern	void	vemac(ewin_t *wp);
extern	void	macro_reinit(ewin_t *wp);

/*
 * coloncmds.c
 */
extern	void	vcolon(ewin_t *wp);
/* PRINTFLIKE2 */
extern	void	printscreen(ewin_t *wp,
					char *form, ...) __printflike__(2, 3);

/*
 * substcmds.c
 */
extern	void	subst(ewin_t *wp, Uchar *cmd, int cmdlen);

/*
 * tags.c
 */
extern	int	gettag(Uchar** name);
extern	epos_t	searchtag(ewin_t *wp, epos_t opos);
extern	void	vtag(ewin_t *wp);
extern	void	gototag(ewin_t *wp, Uchar *tag);
extern	void	vrtag(ewin_t *wp);

/*
 * map.c
 */
extern	int	mapgetc(ewin_t *wp);
extern	void	map_init(void);
extern	int	rxmap(ewin_t *wp, int c);
extern	int	gmap(void);
extern	void	remap(void);
extern	BOOL	add_map(char *from, char *to, char *comment);
extern	BOOL	del_map(char *from);
extern	void	list_map(ewin_t *wp);
extern	void	init_fk_maps(void);

/*
 * vedstats.c
 */
extern	void	vedstartstats(void);
extern	void	vedstopstats(void);
extern	void	vedstatistics(void);

/*
 * consdebug.c
 */
/* PRINTFLIKE1 */
extern	void	cdbg(char *fmt, ...) __printflike__(1, 2);
extern	void	writecons(char *s);
extern	long	getcaller(void);
