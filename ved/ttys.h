/* @(#)ttys.h	1.9 04/03/12 Copyright 1984-2004 J. Schilling */
/*
 *	Definitione for the internal lower layer support for terminal.h
 *
 *	Copyright (c) 1984-2004 J. Schilling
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
 * The external interface of ttycmds.c has the following functions:
 *
 *	tty_start()	- Parse TERMCAP entry and do set up for this package
 *	tty_entry(i)	- Return pointer to decoded TERMCAP entries
 *	tty_fkey(i)	- Return TERMCAP mapping for function key 'i'
 *	tty_pagesize()	- Return the terminal's pagesize from TERMCAP entry
 *	tty_linelength()- Return the terminal's linelength from TERMCAP entry
 *	tty_init()	- Initialize terminal (send startup sequence)
 *	tty_term()	- Restore terminal to default mode (send term sequence)
 *
 *	TTY*		- Several pointers to apropriate functions
 *			  implementing TERMCAP functionality.
 *			  These pointers are not intended for direct use by the
 *			  higher level software but for terminal.c
 *
 * If a specific TERMCAP functionality is not present the corresponding
 * TTY* function pointer is a NULL pointer.
 *
 * tty_pagesize() and tty_linelength() return the "real" size of the
 * screen as returnd by tgetent(). Corrections for "auto_right_margin"
 * are done in the upper layers.
 */

extern	void (*TTYclrscreen)(ewin_t *wp);	/* clr screen */
extern	void (*TTYclr_endscr)(ewin_t *wp);	/* clr to end of scr */
extern	void (*TTYclrendln)(void);		/* clr to end of line*/
extern	void (*TTYdelchars)(int);		/* delete chars */
extern	void (*TTYdellines)(int);		/* delete lines */
extern	void (*TTYinschars)(char *);		/* insert chars */
extern	void (*TTYinslines)(int);		/* insert lines */
extern	void (*TTYaltvideo)(char *);		/* alternate video */
extern	void (*TTYhome)(void);		/* cursor home */
extern	void (*TTYup)(int);		/* cursor up */
extern	void (*TTYdown)(int);		/* cursor down */
extern	void (*TTYleft)(int);		/* cursor left */
extern	void (*TTYright)(int);		/* cursor right */
extern	void (*TTYcursor)(int y, int x);	/* move cursor abs */
extern	void (*TTYsscroll)(int, int);	/* set scroll region */
extern	void (*TTYsup)(int);		/* scroll up */
extern	void (*TTYsdown)(int);		/* scroll down */


extern	char *	tty_start(int (*)(int c));
extern	char **	tty_entry(void);
extern	void	tty_init(void);
extern	void	tty_term(void);
extern	char *	tty_fkey(int n);
extern	int	tty_pagesize(void);
extern	int	tty_linelength(void);
