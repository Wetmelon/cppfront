#!/usr/bin/env sh
# Lower every regression test the way regression-tests/run-tests.sh does and diff the result
# against regression-tests/test-results/. A lowering that changed is compiled (-fsyntax-only), so
# a change that emits broken Cpp1 fails here. Exit 1 on any change or compile failure.
#
#   lowering-diff.sh <cppfront.exe> <repo root> <c++ compiler> [--update]
#
# cppfront's messages (<test>.cpp2.output) are compared too. --update copies the changed lowerings
# and messages into test-results/: run it once the diff shows only what the change meant to
# change, and commit them with it.
set -u
exe=$(realpath "$1")
repo=$(realpath "$2")
cxx=$3
update=${4:-}
tests="$repo/regression-tests"
expected="$tests/test-results"
work=$(mktemp -d)
cp "$tests"/*.cpp2 "$work"/
cp "$tests"/*.h2 "$work"/ 2> /dev/null
cd "$work" || exit 1

changed=0
broken=0
# Same bytes but for line endings (git's checkout on Windows writes CRLF). Busybox diff has no
# --strip-trailing-cr.
same() {
    tr -d '\r' < "$1" > "$1.lf"
    tr -d '\r' < "$2" > "$1.expected.lf"
    cmp -s "$1.lf" "$1.expected.lf"
}
for f in *.cpp2 *.h2; do
    [ -e "$f" ] || continue
    base=${f%.*}
    case "$f" in
        *.cpp2) gen="$base.cpp" ;;
        *) gen="$base.h" ;;
    esac
    opt=""
    case "$f" in pure2*) opt="-p -include-std" ;; esac
    "$exe" "$f" -o "$gen" $opt > "$f.output" 2>&1
    # cppfront's messages too: an error test has nothing else to compare
    if [ -e "$expected/$f.output" ] && ! same "$f.output" "$expected/$f.output"; then
        changed=$((changed + 1))
        echo "MESSAGES $f.output"
        [ "$update" = "--update" ] && cp "$f.output" "$expected/$f.output"
    fi
    if [ -e "$gen" ] && [ -e "$expected/$gen" ] && same "$gen" "$expected/$gen"; then
        continue
    fi
    if [ ! -e "$gen" ] && [ ! -e "$expected/$gen" ]; then
        # an error test: no lowering expected, none made; a new one has only its messages to record
        if [ ! -e "$expected/$f.output" ]; then
            changed=$((changed + 1))
            echo "NEW      $f.output"
            [ "$update" = "--update" ] && cp "$f.output" "$expected/$f.output"
        fi
        continue
    fi
    changed=$((changed + 1))
    if [ ! -e "$gen" ]; then
        echo "MISSING  $gen (cppfront: $(head -c 200 "$f.output"))"
        continue
    fi
    [ -e "$expected/$gen" ] && echo "CHANGED  $gen" || echo "NEW      $gen"
    case "$gen" in
        *.cpp)
            if ! $cxx -std=c++23 -fsyntax-only -I"$repo/include" -I"$work" "$gen" > "$gen.cxx.log" 2>&1; then
                broken=$((broken + 1))
                echo "  does not compile: $(grep -m1 'error' "$gen.cxx.log")"
            fi
            ;;
    esac
    if [ "$update" = "--update" ]; then
        cp "$gen" "$expected/$gen"
        cp "$f.output" "$expected/$f.output"
    fi
done
echo "lowering: $changed changed, $broken do not compile (outputs in $work)"
[ "$changed" -eq 0 ] || [ "$update" = "--update" ] || exit 1
# --update keeps a lowering meant not to compile (a test of a C++ error), and still lists it
[ "$broken" -eq 0 ] || [ "$update" = "--update" ] || exit 1
