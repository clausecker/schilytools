#! /bin/sh
#
# Copyright (c) 2026 the schilytools team
#

# utf8dir.sh:	Tests for short non-ASCII directory names in POSIX extended
#		headers (issue #75).  Check that the trailing '/' is written
#		in 'path=' xheaders and that directory permissions are
#		restored properly on extraction even under umask 077.

# Import common functions & definitions.
. ../common/test-common

utf8_loc=`locale -a 2>/dev/null | grep -iE '^(C|en_US)\.utf-?8$' | head -n 1`
if [ -z "${utf8_loc}" ]; then
	utf8_loc=`locale -a 2>/dev/null | grep -iE 'utf-?8' | head -n 1`
fi
if [ -z "${utf8_loc}" ]; then
	echo "SKIP utf8dir.sh (no UTF-8 locale available)"
	exit 0
fi
LC_ALL="${utf8_loc}" export LC_ALL

ndir=`printf '\321\202\320\265\321\201\321\202'`
tdir=utf8dir-tmp.$$
arch=${tdir}.star
p_arch=${tdir}.pax.star

remove "${tdir}" "${arch}" "${p_arch}"
mkdir -p "${tdir}/src/${ndir}" "${tdir}/src/ascii" "${tdir}/out" "${tdir}/pout"
chmod 755 "${tdir}/src/${ndir}" "${tdir}/src/ascii"
: > "${tdir}/src/${ndir}/b.txt"
: > "${tdir}/src/ascii/a.txt"

# Test 1: exustar format preserves trailing '/' in listing and raw xheader.
docommand UTF8DIR-exustar-c "${tar} -c H=exustar f=${arch} -C ${tdir}/src ." 0 "" IGNORE

docommand UTF8DIR-exustar-t "${tar} -t f=${arch} | LC_ALL=C sort" 0 "\
./
ascii/
ascii/a.txt
${ndir}/
${ndir}/b.txt
" IGNORE

# Verify raw archive contains 'path=<ndir>/' with trailing slash.
if LC_ALL=C tr -c '\040-\176\200-\377\n' ' ' < "${arch}" | LC_ALL=C grep "path=${ndir}/" > /dev/null; then
	echo "UTF8DIR-exustar-xhdr ... passed"
else
	echo "UTF8DIR-exustar-xhdr ... FAILED (missing trailing '/' in xheader)"
	remove "${tdir}" "${arch}" "${p_arch}"
	exit 1
fi

# Test 2: extraction under umask 077 restores 0755 on non-ASCII directory.
docommand UTF8DIR-exustar-xp "(umask 077 && ${tar} -xp -no-fsync f=${arch} -C ${tdir}/out)" 0 "" IGNORE
mode=`ls -ld "${tdir}/out/${ndir}" | awk '{print $1}'`
case "${mode}" in
drwxr-xr-x*)
	echo "UTF8DIR-exustar-mode ... passed"
	;;
*)
	echo "UTF8DIR-exustar-mode ... FAILED (got ${mode}, expected drwxr-xr-x)"
	remove "${tdir}" "${arch}" "${p_arch}"
	exit 1
	;;
esac

# Test 3: pax format preserves trailing '/' and restores mode.
docommand UTF8DIR-pax-c "${tar} -c H=pax f=${p_arch} -C ${tdir}/src ." 0 "" IGNORE

if LC_ALL=C tr -c '\040-\176\200-\377\n' ' ' < "${p_arch}" | LC_ALL=C grep "path=${ndir}/" > /dev/null; then
	echo "UTF8DIR-pax-xhdr ... passed"
else
	echo "UTF8DIR-pax-xhdr ... FAILED (missing trailing '/' in xheader)"
	remove "${tdir}" "${arch}" "${p_arch}"
	exit 1
fi

docommand UTF8DIR-pax-xp "(umask 077 && ${tar} -xp -no-fsync f=${p_arch} -C ${tdir}/pout)" 0 "" IGNORE
mode=`ls -ld "${tdir}/pout/${ndir}" | awk '{print $1}'`
case "${mode}" in
drwxr-xr-x*)
	echo "UTF8DIR-pax-mode ... passed"
	;;
*)
	echo "UTF8DIR-pax-mode ... FAILED (got ${mode}, expected drwxr-xr-x)"
	remove "${tdir}" "${arch}" "${p_arch}"
	exit 1
	;;
esac

remove "${tdir}" "${arch}" "${p_arch}"
success
