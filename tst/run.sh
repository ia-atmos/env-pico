#!/bin/sh
# Runs the tests of the Atmos binding, headless.
#
#   tst/run.sh [name ...]
#
# With no names, runs every tst/*.atm, one at a time (some tests share
# output files), with the plain compiler and the environment of the root
# (`atmos --env=<root>/`, which also compiles the C of c/src, once, into
# tst/build/). ATMOS is a checkout of
# https://github.com/ia-atmos/lang, already built (default: ../lang, next to
# the root). Needs xvfb-run. Set PICO_ASAN=1 to run under the address
# sanitizer.

cd "$(dirname "$(realpath "$0")")" || exit 1
ROOT="$(dirname "$PWD")"

ATMOS="${ATMOS:-$ROOT/../lang}"
if [ ! -x "$ATMOS/atmos" ]; then
    echo "tst/run.sh : $ATMOS/atmos not found : set ATMOS=/path/to/lang" >&2
    exit 1
fi
ATM="$(realpath "$ATMOS")/atmos --env=$ROOT/"

# the root of the repository, for `pico.check` (c/tst/out, c/tst/asr)
export PICO_ROOT="$ROOT"

# PICO_ASAN=1: builds with --debug=asan, and ignores the leaks of the
# libraries under SDL
if [ -n "$PICO_ASAN" ]; then
    ATM="$ATM --debug=asan"
fi
if [ -n "$PICO_ASAN" ] && [ -z "$LSAN_OPTIONS" ]; then
    export LSAN_OPTIONS="suppressions=$PWD/lsan.supp:print_suppressions=0"
fi

if [ $# -eq 0 ]; then
    set -- $(ls *.atm | sed 's/\.atm$//')
fi

mkdir -p ../c/tst/out
fail=0
for t in "$@"; do
    # t-*.atm: under `--test`, pico is headless by itself (no display, no xvfb)
    case "$t" in
        t-*) run="env -u DISPLAY PICO_CHECK_INT= PICO_CHECK_ASR=1 $ATM --test" ;;
        *)   run="env PICO_TESTS=1 PICO_CHECK_INT= PICO_CHECK_ASR=1 SDL_AUDIODRIVER=dummy xvfb-run -a $ATM" ;;
    esac
    if $run "$t.atm" > "../c/tst/out/$t.log" 2>&1
    then
        echo "OK   $t"
    else
        echo "FAIL $t    (see c/tst/out/$t.log)"
        fail=1
    fi
done

if [ $fail -eq 0 ]; then
    echo "All tests passed!"
fi
exit $fail
