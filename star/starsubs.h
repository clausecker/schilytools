/* @(#)starsubs.h	1.144 20/07/19 Copyright 1996-2020 J. Schilling */
/*
 *	Prototypes for star subroutines
 *
 *	Copyright (c) 1996-2020 J. Schilling
 *	Copyright (c) 2022-2023 the schilytools team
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

#include <schily/ccomdefs.h>

#ifndef	_SCHILY_UTYPES_H
#include <schily/utypes.h>
#endif

#ifndef	_SCHILY_TYPES_H
#include <schily/types.h>
#endif

/*
 * star.c
 */
extern	int	main(int ac, char **av);
extern	int	getnum(char *arg, long *valp);
extern	int	getbnum(char *arg, Llong *valp);
extern	int	getknum(char *arg, Llong *valp);
extern	void	set_signal(int sig, RETSIGTYPE (*handler)(int));
extern	void	copy_create(int ac, char *const *av);
extern	void	star_verifyopts(void);
#ifdef	EOF
extern	BOOL	ttyerr(FILE *f);
#endif

/*
 * chdir.c
 */
extern	char	*dogetwdir(BOOL doexit);
extern	BOOL	dochdir(const char *dir, BOOL doexit);

/*
 * match.c
 */
extern	const char *filename(const char *name);
extern	BOOL	match(const char *name);
extern	int	addpattern(const char *pattern);
extern	int	addarg(const char *pattern);
extern	void	closepattern(void);
extern	void	prpatstats(void);

/*
 * buffer.c
 */
extern	void	opt_remote(void);
extern	BOOL	openremote(void);
extern	void	opentape(void);
extern	void	closetape(void);
extern	void	changetape(BOOL donext);
extern	void	runnewvolscript(int volno, int nindex);
extern	void	nextitape(void);
extern	void	nextotape(void);
extern	long	startvol(char *buf, long amount);
extern	void	newvolhdr(char *buf, long amount, BOOL do_fifo);
extern	void	initbuf(int nblocks);
extern	void	markeof(void);
extern	void	marktcb(char *addr);
extern	void	syncbuf(void);
extern	long	peekblock(char *buf, long amount);
extern	long	readblock(char *buf, long amount);
extern	ssize_t	readtape(char *buf, size_t amount);
#ifdef _STAR_H
extern	void	filltcb(TCB *ptb);
extern	void	movetcb(TCB *from_ptb, TCB *to_ptb);
#endif
extern	void	*get_block(long amount);
extern	void	put_block(long amount);
extern	char	*writeblock(char *buf);
extern	ssize_t	writetape(char *buf, size_t amount);
extern	void	writeempty(void);
extern	void	weof(void);
extern	void	buf_sync(long size);
extern	void	buf_drain(void);
extern	long	buf_wait(long amount);
extern	void	buf_wake(long amount);
extern	long	buf_rwait(long amount);
extern	void	buf_rwake(long amount);
extern	void	buf_resume(void);
extern	void	backtape(void);
extern	int	mtioctl(int cmd, int count);
extern	off_t	mtseek(off_t offset, int whence);
extern	Llong	tblocks(void);
extern	void	prstats(void);
extern	BOOL	checkerrs(void);
extern	void	exprstats(int ret);
extern	void	excomerrno(int err,
					char *fmt, ...) __printflike__(2, 3);
extern	void	excomerr(char *fmt, ...) __printflike__(1, 2);
extern	void	die(int err);

/*
 * append.c
 */
#ifdef _STAR_H
extern	void	skipall(void);
extern	BOOL	update_newer(FINFO *info);
#endif

/*
 * create.c
 */
extern	void	checklinks(void);
extern	ssize_t	_fileread(int *fp, void *buf, size_t len);
extern	void	create(char *name, BOOL Hflag, BOOL forceadd);
#if	defined(_SCHILY_WALK_H)
extern	void	createlist(struct WALK *state);
#endif
#ifdef _STAR_H
extern	BOOL	read_symlink(char *sname, char *name,
					FINFO *info, TCB *ptb);
extern	BOOL	last_cpio_link(FINFO *info);
extern	BOOL	xcpio_link(FINFO *info);
extern	void	flushlinks(void);
extern	BOOL	read_link(char *name, int namlen, FINFO *info,
								TCB *ptb);
#ifdef	EOF
extern	void	put_file(int *fp, FINFO *info);
#endif
extern	void	cr_file(FINFO *info,
					ssize_t (*)(void *, char *, size_t),
					void *arg, long amt, char *text);
#endif
#if defined(_SCHILY_STAT_H) && defined(_SCHILY_WALK_H)
extern	int	walkfunc(char *nm, struct stat *fs,
					int type, struct WALK *state);
#endif

/*
 * diff.c
 */
extern	void	diff(void);
#ifdef	EOF
extern	void	prdiffopts(FILE *f, char *label, int flags);
#endif

/*
 * restore.c
 */
#ifdef _STAR_H
#ifdef _RESTORE_H
extern	imap_t	*padd_node(char *name, ino_t oino, ino_t nino,
					Int32_t flags);
extern	imap_t	*sym_addrec(FINFO *info);
extern	void	sym_addstat(FINFO *info, imap_t *imp);
extern	imap_t	*sym_dirprepare(FINFO *info, imap_t *idir);
extern	imap_t	*sym_typecheck(FINFO *info, FINFO *cinfo, imap_t *imp);
#endif
#endif
extern	void	sym_initmaps(void);
extern	void	sym_open(char *name);
#ifdef _STAR_H
extern	void	sym_init(GINFO *gp);
#endif
extern	void	sym_close(void);
#ifdef	EOF
extern	void	printLsym(FILE *f);
#endif

/*
 * dirtime.c
 */
/* The prototype definitions have been moved into dirtime.h */

/*
 * extract.c
 */
#ifdef _STAR_H
extern	void	extract(char *vhname);
#ifdef	_RESTORE_H
extern	BOOL	extracti(FINFO *info, imap_t *imp);
#endif
extern	BOOL	newer(FINFO *info, FINFO *cinfo);
extern	BOOL	same_symlink(FINFO *info);
extern	BOOL	same_special(FINFO *info);
extern	BOOL	create_dirs(char *name);
extern	BOOL	make_adir(FINFO *info);
extern	BOOL	void_file(FINFO *info);
extern	int	xt_file(FINFO *info,
					ssize_t (*)(void *, char *, size_t),
					void *arg, long amt, char *text);
extern	void	skip_slash(FINFO *info);
#endif

/*
 * fifo.c
 */
#ifdef	FIFO
extern	void	initfifo(void);
extern	void	fifo_ibs_shrink(long newsize);
extern	void	runfifo(int ac, char *const *av);
extern	void	fifo_prmp(int sig);
extern	void	fifo_stats(void);
extern	size_t	fifo_amount(void);
extern	long	fifo_iwait(long amount);
extern	void	fifo_owake(long amount);
extern	void	fifo_oflush(void);
extern	void	fifo_oclose(void);
extern	long	fifo_owait(long amount);
extern	void	fifo_iwake(long amt);
extern	void	fifo_reelwake(void);
extern	void	fifo_resume(void);
extern	void	fifo_sync(long size);
extern	int	fifo_errno(void);
extern	void	fifo_onexit(int err, void *ignore);
extern	void	fifo_exit(int err);
extern	void	fifo_chitape(void);
extern	void	fifo_chotape(void);
#endif

/*
 * header.c
 */
#ifdef _STAR_H
extern	BOOL	tarsum_ok(TCB *ptb);
#ifdef	EOF
extern	void	print_hdrtype(FILE *f, int type);
#endif
extern	char	*hdr_name(int type);
extern	char	*hdr_text(int type);
extern	int	hdr_type(char *name);
extern	void	hdr_usage(void);
extern	int	get_hdrtype(TCB *ptb, BOOL isrecurse);
extern	int	get_compression(TCB *ptb);
extern	char	*get_cmpname(int type);
extern	int	get_tcb(TCB *ptb);
extern	void	put_tcb(TCB *ptb, FINFO *info);
extern	void	write_tcb(TCB *ptb, FINFO *info);
extern	void	info_to_tcb(register FINFO *info, register TCB *ptb);
extern	int	tcb_to_info(register TCB *ptb, register FINFO *info);
extern	void	stolli(register char *s, Ullong *ull);
extern	void	llitos(char *s, Ullong ull, int fieldw);
extern	void	dump_info(FINFO *info);
#endif

/*
 * volhdr.c
 */
#ifdef _STAR_H
extern	void	ginit(void);
extern	void	grinit(void);
extern	void	gipsetup(GINFO *gp);
extern	void	griprint(GINFO *gp);
extern	BOOL	verifyvol(char *buf, int amt, int volno,
					int *skipp);
extern	char	*dt_name(int type);
extern	int	dt_type(char *name);
extern	void	put_release(void);
extern	void	put_archtype(void);
extern	void	put_volhdr(char *name, BOOL putv);
extern	void	put_svolhdr(char *name);
extern	void	put_multhdr(off_t size, off_t off);
extern	BOOL	get_volhdr(FINFO *info, char *vhname);
#endif

/*
 * cpiohdr.c
 */
#ifdef _STAR_H
extern	void	put_cpioh(TCB *ptb, FINFO *info);
extern	void	cpioinfo_to_tcb(FINFO *info, TCB *ptb);
extern	int	cpiotcb_to_info(TCB *ptb, FINFO *info);
extern	int	cpio_checkswab(TCB *ptb);
#endif
extern	void	cpio_weof(void);
extern	void	cpio_resync(void);

/*
 * xheader.c
 */
#ifdef _STAR_H
extern	void	xbinit(void);
extern	void	xbbackup(void);
extern	void	xbrestore(void);
extern	size_t	xhsize(void);
extern	void	info_to_xhdr(FINFO *info, TCB *ptb);
extern	BOOL	xhparse(FINFO *info, char	*p, char *ep);
extern	void	xh_rangeerr(char *keyword, char *arg, size_t len);
extern	void	gen_xtime(char *keyword, time_t sec, Ulong nsec);
extern	void	gen_unumber(char *keyword, Ullong arg);
extern	void	gen_number(char *keyword, Llong arg);
extern	void	gen_text(char *keyword, char *arg, size_t alen,
								Uint flags);

extern	void	tcb_to_xhdr_reset(void);
extern	int	tcb_to_xhdr(TCB *ptb, FINFO *info);

extern	BOOL	get_xtime(char *keyword, char *arg, size_t len,
						time_t *secp, long *nsecp);
#ifdef	__needed_
extern	BOOL	get_number(char *keyword, char *arg, Llong *llp);
#endif
extern	BOOL	get_unumber(char *keyword, char *arg, Ullong *ullp,
					Ullong maxval);
extern	BOOL	get_snumber(char *keyword, char *arg, Ullong *ullp,
					BOOL *negp,
					Ullong minval, Ullong maxval);
#endif

/*
 * xattr.c
 */
#ifdef _STAR_H
extern	void	opt_xattr(void);
extern	void	opt_selinux(void);
extern	BOOL	get_xattr(register FINFO *info);
extern	BOOL	set_xattr(register FINFO *info);
#ifdef	USE_SELINUX
extern	BOOL	setselinux(register FINFO *info);
#endif
extern	void	free_xattr(star_xattr_t **xattr);
#endif

/*
 * hole.c
 */
#ifdef _STAR_H
#ifdef	EOF
extern	int	get_forced_hole(FILE *f, FINFO *info);
extern	int	get_sparse(FILE *f, FINFO *info);
extern	int	get_as_hole(FILE *f, FINFO *info);
extern	BOOL	cmp_sparse(FILE *f, FINFO *info);
extern	void	put_sparse(int *fp, FINFO *info);
extern	BOOL	sparse_file(int *fp, FINFO *info);
#endif
extern	int	gnu_skip_extended(FINFO *info);
#endif

/*
 * lhash.c
 */
extern	size_t	hash_size(size_t size);
#ifdef	EOF
extern	void	hash_build(FILE *fp);
extern	void	hash_xbuild(FILE *fp);
#endif
extern	BOOL	hash_lookup(char *str);
extern	BOOL	hash_xlookup(char *str);

/*
 * list.c
 */
#ifdef _STAR_H
extern	void	list(void);
extern	void	list_file(register FINFO *info);
extern	void	vprint(FINFO *info);
#endif

/*
 * longnames.c
 */
#ifdef _STAR_H
extern	BOOL	name_to_tcb(FINFO *info, TCB *ptb);
extern	void	tcb_to_name(TCB *ptb, FINFO *info);
extern	void	tcb_undo_split(TCB *ptb, FINFO *info);
extern	int	tcb_to_longname(register TCB *ptb, register FINFO *info);
extern	void	write_longnames(register FINFO *info);
#endif

/*
 * props.c
 */
extern	void	setprops(long htype);
extern	void	printprops(void);

/*
 * remove.c
 */
extern	BOOL	remove_file(char *name, BOOL isfirst);

/*
 * star_unix.c
 */
#ifdef _STAR_H
extern	BOOL	_getinfo(char *name, FINFO *info);
extern	BOOL	_lgetinfo(char *name, FINFO *info);
extern	BOOL	getinfo(char *name, FINFO *info);
#ifdef	HAVE_FSTATAT
extern	BOOL	getinfoat(int fd, char *name, FINFO *info);
#endif
#ifdef	_SCHILY_STAT_H
extern	BOOL	getstat(char *name, struct stat *sp);
extern	BOOL	stat_to_info(int fd, struct stat *sp, FINFO *info);
#endif
#ifdef	EOF
extern	void	checkarch(FILE *f);
extern	BOOL	samefile(FILE *fp1, FILE *fp2);
#endif
extern	BOOL	archisnull(const char *name);
extern	void	setmodes(FINFO *info);
extern	int	snulltimes(char *name, FINFO *info);
extern	int	sxsymlink(char *name, FINFO *info);
extern	int	rs_acctime(int fd, FINFO *info);
extern	void	setdirmodes(char *name, mode_t mode);
extern	mode_t	osmode(mode_t tarmode);

/*
 * lpath_unix.c
 */
extern	int	lchdir(char *name);
extern	char	*lgetcwd(void);
extern	int	lmkdir(char *name, mode_t mode);
extern	int	laccess(char *name, int amode);
#ifdef	_SCHILY_STAT_H
extern	int	lstatat(char *name, struct stat *buf, int flag);
#endif
extern	int	lchmodat(char *name, mode_t mode, int flag);
#ifdef	_SCHILY_TIME_H
extern	int	lutimensat(char *name, struct timespec *ts,
					int flag);
#endif
extern	int	lreadlink(char *name, char *buf, size_t _bufsize);
extern	int	lsymlink(char *name, char *name2);
extern	int	llink(char *name, char *name2);
extern	int	lrename(char *name, char *name2);
extern	int	lmknod(char *name, mode_t mode, dev_t dev);
extern	int	lmkfifo(char *name, mode_t mode);
extern	int	lchownat(char *name, uid_t uid, gid_t gid,
					int flag);
extern	int	lunlinkat(char *name, int flag);
extern	char	*lmktemp(char *name);
#ifdef	EOF
extern	FILE	*lfilemopen(char *name, char *mode, mode_t cmode);
#endif
extern	int	_lfileopen(char *name, char *mode);
#ifdef	_SCHILY_DIRENT_H
EXPORT	DIR	*lopendir(char *name);
#endif
#endif	/* _STAR_H */
EXPORT	int	hop_dirs(char *name, char **np);

/*
 * acl_unix.c
 */
extern	void	opt_acl(void);
#ifdef _STAR_H
extern	BOOL	get_acls(FINFO *info);
extern	void	set_acls(FINFO *info);
#endif

/*
 * unicode.c
 */
extern	void	utf8_init(int type);
extern	void	utf8_fini(void);
extern	size_t	to_utf8(Uchar *to, size_t tolen,
					Uchar *from, size_t len);
extern	BOOL	from_utf8(Uchar *to, size_t tolen,
					Uchar *from, size_t *len);

/*
 * fflags.c
 */
extern	void	opt_fflags(void);
#ifdef _STAR_H
extern	void	get_fflags(FINFO *info);
extern	void	set_fflags(FINFO *info);
extern	char	*textfromflags(FINFO *info, char *buf);
extern	int	texttoflags(FINFO *info, char *buf);
#endif

/*
 * defaults.c
 */
extern	char	*get_stardefaults(char *name);
extern	void	star_defaults(long *fsp, BOOL *no_fsyncp,
						BOOL *secure_linkp,
						char *dfltname);
extern	BOOL	star_darchive(char *arname, char *dfltname);
#if defined(HAVE_FORK) && !defined(__DJGPP__)
extern	char	**get_args_for_helper(char *alg, char *section,
						char *dfltflg, char *xtraflg);
#endif

/*
 * subst.c
 */
extern	int	paxpsubst(char *cmd, BOOL *arg);
extern	int	parsesubst(char *cmd, BOOL *arg);
#ifdef _STAR_H
extern	BOOL	subst(FINFO *info);
extern	BOOL	ia_change(TCB *ptb, FINFO *info);
#endif

/*
 * findinfo.c
 */
#ifdef _STAR_H
EXPORT	BOOL	findinfo(FINFO *info);
#endif

/*
 * paxopts.c
 */
extern	int	ppaxopts(const char *opts);
