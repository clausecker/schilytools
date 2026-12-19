#! /bin/sh
#
# symlink.sh:	Tests for symlink and hardlink path traversal protections.
#

# Import common functions & definitions.
. ../common/test-common

LC_ALL=C export LC_ALL

here=`pwd`
case "$tar" in
/*)	starbin="$tar" ;;
*)	starbin="${here}/${tar}" ;;
esac

#
# Run each extraction inside a nested scratch directory so that even on a
# vulnerable star binary, escaped files land inside ./tmp and never outside
# the test directory.
#
setup_sandbox() {
	remove "${here}/tmp"
	mkdir -p "${here}/tmp/d1/d2/d3/extract" || miscarry "mkdir failed"
}

#
# 1. Reverse-ordered symlink chain (same technique as the report PoC, scaled
#    to target ../outside instead of /tmp).
#
setup_sandbox
mkdir -p "${here}/tmp/d1/d2/d3/outside" || miscarry "mkdir failed"
docommand SEC-chain-reverse \
	"(cd '${here}/tmp/d1/d2/d3/extract' && '${starbin}' -x f='${here}/symlink-chain-reverse.tar'); test ! -f '${here}/tmp/d1/d2/d3/outside/poc.txt'" \
	0 IGNORE IGNORE

#
# 2. Minimal 2-symlink reverse chain: a/b -> c/.. followed by a/c -> ..
#
setup_sandbox
docommand SEC-chain-2 \
	"(cd '${here}/tmp/d1/d2/d3/extract' && '${starbin}' -x f='${here}/symlink-chain-2.tar'); test ! -f '${here}/tmp/d1/d2/d3/poc.txt'" \
	0 IGNORE IGNORE

#
# 3. Depth spoofing via in-tree symlink parent: a/b -> .. then a/b/s -> ../..
#
setup_sandbox
docommand SEC-parent-spoof \
	"(cd '${here}/tmp/d1/d2/d3/extract' && '${starbin}' -x f='${here}/symlink-parent-spoof.tar'); test ! -f '${here}/tmp/d1/d2/poc.txt'" \
	0 IGNORE IGNORE

#
# 4. Normalized depth edge case: a/./s has two slashes but real depth 1.
#
setup_sandbox
docommand SEC-dot-slash \
	"(cd '${here}/tmp/d1/d2/d3/extract' && '${starbin}' -x f='${here}/symlink-dot-slash.tar'); test ! -f '${here}/tmp/d1/d2/d3/poc.txt'" \
	0 IGNORE IGNORE

#
# 5. Direct hardlink '..' bypass: f_lname is relative to cwd, not dirname(f_name).
#
setup_sandbox
echo "secret" > "${here}/tmp/d1/d2/d3/secret.txt" || miscarry "write failed"
docommand SEC-hardlink-dotdot \
	"(cd '${here}/tmp/d1/d2/d3/extract' && '${starbin}' -x f='${here}/hardlink-dotdot.tar'); test ! -f '${here}/tmp/d1/d2/d3/extract/a/b/pwn'" \
	0 IGNORE IGNORE

#
# 6. Hardlink-to-symlink depth shift: a/b/s -> ../.. hardlinked to s2 at depth 0.
#    Reproduces on OSes where link() does not follow symlinks (e.g. Linux).
#
setup_sandbox
docommand SEC-hardlink-to-symlink \
	"(cd '${here}/tmp/d1/d2/d3/extract' && '${starbin}' -x f='${here}/hardlink-to-symlink.tar'); test ! -f '${here}/tmp/d1/d2/poc.txt'" \
	0 IGNORE IGNORE

#
# 7. Pre-existing absolute symlink on disk (archive/pre -> <abs dir>) combined
#    with archive/esc -> pre/.. (exercises resolvepath.c concatenation bug).
#
setup_sandbox
mkdir -p "${here}/tmp/d1/d2/d3/abs_dir" || miscarry "mkdir failed"
mkdir -p "${here}/tmp/d1/d2/d3/extract/archive" || miscarry "mkdir failed"
ln -s "${here}/tmp/d1/d2/d3/abs_dir" "${here}/tmp/d1/d2/d3/extract/archive/pre" || miscarry "ln failed"
docommand SEC-abs-on-disk \
	"(cd '${here}/tmp/d1/d2/d3/extract' && '${starbin}' -x f='${here}/symlink-abs-on-disk.tar'); test ! -f '${here}/tmp/d1/d2/d3/poc.txt'" \
	0 IGNORE IGNORE

#
# 8. Hardlink source traversing a pre-existing symlink directory.
#
setup_sandbox
mkdir -p "${here}/tmp/d1/d2/d3/abs_dir" || miscarry "mkdir failed"
echo "secret" > "${here}/tmp/d1/d2/d3/abs_dir/secret.txt" || miscarry "write failed"
mkdir -p "${here}/tmp/d1/d2/d3/extract/archive" || miscarry "mkdir failed"
ln -s "${here}/tmp/d1/d2/d3/abs_dir" "${here}/tmp/d1/d2/d3/extract/archive/pre" || miscarry "ln failed"
docommand SEC-hardlink-abs-on-disk \
	"(cd '${here}/tmp/d1/d2/d3/extract' && '${starbin}' -x f='${here}/hardlink-abs-on-disk.tar'); test ! -f '${here}/tmp/d1/d2/d3/extract/copy'" \
	0 IGNORE IGNORE

#
# 9. Positive control: legitimate relative symlinks and in-tree hardlink.
#
setup_sandbox
docommand SEC-valid-links \
	"(cd '${here}/tmp/d1/d2/d3/extract' && '${starbin}' -x f='${here}/symlink-valid.tar')" \
	0 "" IGNORE
docommand SEC-valid-same \
	"cat '${here}/tmp/d1/d2/d3/extract/a/b/c/same'" 0 "hello file\n" ""
docommand SEC-valid-up1 \
	"cat '${here}/tmp/d1/d2/d3/extract/a/b/c/up1'" 0 "hello d\n" ""
docommand SEC-valid-up2 \
	"cat '${here}/tmp/d1/d2/d3/extract/a/b/c/up2'" 0 "hello y\n" ""
docommand SEC-valid-up3 \
	"cat '${here}/tmp/d1/d2/d3/extract/a/b/c/sub/up3'" 0 "hello d\n" ""
docommand SEC-valid-hard \
	"cat '${here}/tmp/d1/d2/d3/extract/a/b/c/hard'" 0 "hello file\n" ""

remove "${here}/tmp"

success
