#! /bin/sh
#
# Copyright (c) 2026 the schilytools team
#
# macbin.sh: Testing mkisofs -hfs --macbin with MacBinary files.

# Import common functions & definitions.
. ../common/test-common

LC_ALL=C
export LC_ALL

rm -f test1.iso test2.iso test3.iso exp.dat got.dat

#
# Test 1: Standard MacBinary II file (mbin1.bin) with non-sector-aligned
# data (300 bytes at offset 128) and resource (500 bytes at offset 512) forks.
#
docommand MBIN1 "${mkisofs} -J -r -hfs --macbin -quiet -o test1.iso mbin1.bin" 0 "" ""

if [ -x "${isoinfo}" ]; then
	{
		dd if=mbin1.bin bs=1 skip=512 count=500 2>/dev/null
		dd if=mbin1.bin bs=1 skip=128 count=300 2>/dev/null
	} > exp.dat
	docommand MBIN1_EXTRACT "${isoinfo} -i test1.iso -R -x /mbin1.bin > got.dat" 0 "" ""
	docommand MBIN1_CMP "cmp exp.dat got.dat" 0 "" ""
fi

#
# Test 2: MacBinary II file with a secondary header (mbin2.bin, headlen=10 ->
# 128-byte block before data fork; data=200 bytes at 256, rsrc=150 bytes at 512).
#
docommand MBIN2 "${mkisofs} -J -r -hfs --macbin -quiet -o test2.iso mbin2.bin" 0 "" ""

if [ -x "${isoinfo}" ]; then
	{
		dd if=mbin2.bin bs=1 skip=512 count=150 2>/dev/null
		dd if=mbin2.bin bs=1 skip=256 count=200 2>/dev/null
	} > exp.dat
	docommand MBIN2_EXTRACT "${isoinfo} -i test2.iso -R -x /mbin2.bin > got.dat" 0 "" ""
	docommand MBIN2_CMP "cmp exp.dat got.dat" 0 "" ""
fi

#
# Test 3: Truncated/false-positive .bin file (mbin_trunc.bin) declaring
# dflen=4096 while the host file is only 256 bytes. Should be rejected as
# MacBinary during probe and archived verbatim without failing with "did shrink".
#
docommand MBIN3 "${mkisofs} -J -r -hfs --macbin -quiet -o test3.iso mbin_trunc.bin" 0 "" ""

if [ -x "${isoinfo}" ]; then
	docommand MBIN3_EXTRACT "${isoinfo} -i test3.iso -R -x /mbin_trunc.bin > got.dat" 0 "" ""
	docommand MBIN3_CMP "cmp mbin_trunc.bin got.dat" 0 "" ""
fi

rm -f test1.iso test2.iso test3.iso exp.dat got.dat
success
