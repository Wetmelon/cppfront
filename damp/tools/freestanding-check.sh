#!/usr/bin/env sh
# The freestanding mode of the Cpp2 runtime (cpp2util.h with CPP2_FREESTANDING, which cppfront's
# -freestanding emits), checked on a lowered experiment as Damp checks its core
# (C:/workspace/damp/tools/contract_check.sh).
#
#   freestanding-check.sh embedded <c++> <lowered.cpp> <stamp> <include dir> [flags...]
#   freestanding-check.sh compile  <c++> <lowered.cpp> <object> [flags...]
#
# embedded: every #include that a header of <include dir>, cppfront's include/ (cpp2util.h),
#           processes in the lowering names a header that C++23 lists as freestanding, so none is a heap container,
#           iostream or other hosted header. Read from the preprocessor's record of the directives
#           it took (-E -dI), not from the header's text, which holds both modes' includes; and not
#           from -M, which lists a header the program included first under the program only.
# compile:  the lowering compiles (-c) with <c++> and the flags: with -ffreestanding, libstdc++
#           refuses every hosted header (bits/requires_hosted.h), so this also proves what the
#           lowering reaches transitively. When <c++> does not exist the check is skipped and
#           passes, and <object> is left empty.
set -u

mode=$1
cxx=$2
src=$3
out=$4
shift 4

case "$mode" in
embedded)
    inc=$1
    shift
    # C++23 [tab:headers.cpp.fs]: the freestanding headers, whole or in part. Not <memory> or
    # <functional>: in part freestanding, but on a hosted library they are the heap and
    # std::function.
    allowed=' atomic bit cfloat climits compare concepts coroutine cstdarg cstddef cstdint cstdlib exception initializer_list iterator limits new ratio source_location tuple type_traits typeinfo utility version '
    if ! directives=$($cxx "$@" -I"$inc" -E -dI "$src"); then
        echo "embedded-check FAILED: $src does not preprocess" >&2
        exit 1
    fi
    # file<TAB>header for each #include <header> taken inside a header of <include dir>
    taken=$(printf '%s\n' "$directives" | awk -v inc="$inc/" '
        /^# [0-9]+ "/ { f = $0; sub(/^# [0-9]+ "/, "", f); sub(/".*$/, "", f); next }
        /^[ \t]*#[ \t]*include[ \t]*</ {
            h = $0; sub(/^[^<]*</, "", h); sub(/>.*$/, "", h)
            if (index(f, inc) == 1) { print f "\t" h }
        }')
    if [ -z "$taken" ]; then
        echo "embedded-check FAILED: $src reaches no header of $inc (no cpp2util.h?)" >&2
        exit 1
    fi
    bad=$(printf '%s\n' "$taken" | while IFS="$(printf '\t')" read -r file header; do
        case "$allowed" in
            *" $header "*) ;;
            *) echo "  $file includes <$header>" ;;
        esac
    done)
    if [ -n "$bad" ]; then
        printf '%s\n' "$bad" >&2
        echo "embedded-check FAILED: in freestanding mode cpp2util.h includes the hosted headers above ($src)" >&2
        exit 1
    fi
    echo "embedded-check OK: $(printf '%s\n' "$taken" | wc -l | tr -d ' ') headers taken by cpp2util.h, all freestanding ($src)"
    echo ok > "$out"
    ;;

compile)
    if [ ! -e "$cxx" ] && ! command -v "$cxx" > /dev/null 2>&1; then
        echo "freestanding-check skipped: no $cxx"
        : > "$out"
        exit 0
    fi
    if ! $cxx "$@" -c "$src" -o "$out"; then
        echo "freestanding-check FAILED: $src does not compile with ${cxx##*/} $*" >&2
        exit 1
    fi
    echo "freestanding-check OK: $src compiles with ${cxx##*/}"
    ;;

*)
    echo "usage: freestanding-check.sh embedded <c++> <lowered.cpp> <stamp> <include dir> [flags...]" >&2
    echo "       freestanding-check.sh compile  <c++> <lowered.cpp> <object> [flags...]" >&2
    exit 2
    ;;
esac
