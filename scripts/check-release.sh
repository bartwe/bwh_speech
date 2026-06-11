#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR=$(cd "$(dirname "$0")/.." && pwd)
BUILD_DIR=${BWH_SPEECH_BUILD_DIR:-/tmp/bwh_speech-check}
CC_CLANG=${CC_CLANG:-clang}
CC_GCC=${CC_GCC:-gcc}
CXX_CLANG=${CXX_CLANG:-clang++}
CXX_GCC=${CXX_GCC:-g++}

C_TESTS=(
   smoke
   queue
   parser
   abi_probe
   compile_no_stdio
   dll_build
)

CFLAGS_BASE=(
   -std=c89
   -pedantic-errors
   -Wall
   -Wextra
   -Wconversion
   -Wsign-conversion
   -Werror
   -Wstrict-prototypes
   -Wold-style-definition
   -Wmissing-prototypes
   -Wmissing-declarations
   -Wshadow
   -Wundef
   -Wpointer-arith
   -Wcast-align
   -Wcast-qual
   -Wwrite-strings
   -Wnested-externs
   -Wredundant-decls
   -Wbad-function-cast
   -Wswitch-enum
   -Wformat=2
   -Winit-self
   -Wuninitialized
   -Wstrict-overflow=5
   -fno-common
   -fno-builtin
   -funsigned-char
   -O2
   -g
)

CXXFLAGS_BASE=(
   -std=c++98
   -pedantic-errors
   -Wall
   -Wextra
   -Wconversion
   -Wsign-conversion
   -Werror
   -Wmissing-declarations
   -Wshadow
   -Wundef
   -Wpointer-arith
   -Wcast-align
   -Wcast-qual
   -Wwrite-strings
   -Wformat=2
   -Winit-self
   -fno-common
   -funsigned-char
   -O2
   -g
)

SANITIZE=(
   -fsanitize=undefined,address
   -fno-omit-frame-pointer
)

ASAN_OPTIONS=${ASAN_OPTIONS:-detect_leaks=0}
UBSAN_OPTIONS=${UBSAN_OPTIONS:-halt_on_error=1:print_stacktrace=1}
export ASAN_OPTIONS UBSAN_OPTIONS

cd "$ROOT_DIR"
mkdir -p "$BUILD_DIR"

check_tool()
{
   if ! command -v "$1" >/dev/null 2>&1; then
      echo "missing tool: $1" >&2
      exit 1
   fi
}

compile_header()
{
   compiler=$1
   name=$2
   source=$BUILD_DIR/header_$name.c

   printf '#define BWH_SPEECH_IMPLEMENTATION\n#include "bwh_speech.h"\nint main(void) { return 0; }\n' > "$source"
   "$compiler" "${CFLAGS_BASE[@]}" -I. "$source" -o "$BUILD_DIR/header_$name"
}

compile_two_tu()
{
   compiler=$1
   name=$2

   printf '#define BWH_SPEECH_IMPLEMENTATION\n#include "bwh_speech.h"\n' > "$BUILD_DIR/tu_impl.c"
   cat > "$BUILD_DIR/tu_use.c" <<'EOF'
#include "bwh_speech.h"
int main(void)
{
    bwh_speech_state st;
    short pcm[16];
    if (!bwh_speech_init(&st, 16000)) return 1;
    if (!bwh_speech_say_arpabet(&st, "HH AH0 L OW1")) return 1;
    bwh_speech_render_i16(&st, pcm, 16U);
    return 0;
}
EOF
   "$compiler" "${CFLAGS_BASE[@]}" -I. "$BUILD_DIR/tu_impl.c" "$BUILD_DIR/tu_use.c" -o "$BUILD_DIR/two_tu_$name"
   "$BUILD_DIR/two_tu_$name"
}

compile_static()
{
   compiler=$1
   name=$2

   cat > "$BUILD_DIR/static_use.c" <<'EOF'
#define BWH_SPEECH_STATIC
#define BWH_SPEECH_IMPLEMENTATION
#include "bwh_speech.h"
int main(void)
{
    bwh_speech_state st;
    bwh_speech_voice voice;
    short pcm[16];
    int stress;
    if (!bwh_speech_init(&st, 16000)) return 1;
    if (bwh_speech_state_size() < sizeof(bwh_speech_state)) return 1;
    bwh_speech_default_voice(&voice);
    bwh_speech_set_voice(&st, &voice);
    bwh_speech_get_voice(&st, &voice);
    if (!bwh_speech_say_arpabet(&st, "S IH1 L")) return 1;
    if (!bwh_speech_queue_arpabet(&st, "HH AH0 L OW1")) return 1;
    if (bwh_speech_input_queue_count(&st) == 0U) return 1;
    bwh_speech_render_i16(&st, pcm, 16U);
    (void)bwh_speech_phoneme_queue_count(&st);
    (void)bwh_speech_busy(&st);
    if (bwh_speech_arpabet_id("AH0", &stress) != BWH_SPEECH_PH_AH) return 1;
    if (bwh_speech_arpabet_name(BWH_SPEECH_PH_AH)[0] != 'A') return 1;
    bwh_speech_reset(&st);
    return 0;
}
EOF
   "$compiler" "${CFLAGS_BASE[@]}" -I. "$BUILD_DIR/static_use.c" -o "$BUILD_DIR/static_$name"
   "$BUILD_DIR/static_$name"
}

run_tests_c()
{
   compiler=$1
   name=$2
   test_name=

   for test_name in "${C_TESTS[@]}"; do
      "$compiler" "${CFLAGS_BASE[@]}" -I. "tests/$test_name.c" -o "$BUILD_DIR/$test_name.$name"
      "$BUILD_DIR/$test_name.$name"
      "$compiler" "${CFLAGS_BASE[@]}" "${SANITIZE[@]}" -I. "tests/$test_name.c" -o "$BUILD_DIR/$test_name.$name.san"
      "$BUILD_DIR/$test_name.$name.san"
   done
}

run_tests_cxx()
{
   compiler=$1
   name=$2

   "$compiler" "${CXXFLAGS_BASE[@]}" -I. tests/smoke_cpp.cpp -o "$BUILD_DIR/smoke_cpp.$name"
   "$BUILD_DIR/smoke_cpp.$name"
   "$compiler" "${CXXFLAGS_BASE[@]}" "${SANITIZE[@]}" -I. tests/smoke_cpp.cpp -o "$BUILD_DIR/smoke_cpp.$name.san"
   "$BUILD_DIR/smoke_cpp.$name.san"
}

build_demo()
{
   compiler=$1
   name=$2

   "$compiler" "${CFLAGS_BASE[@]}" -I. demo.c -o "$BUILD_DIR/demo_$name"
   "$BUILD_DIR/demo_$name" "$BUILD_DIR/demo_$name.wav" "HH AH0 L OW1 | W ER1 L D" >/dev/null
}

run_arpabet_companion()
{
   compiler=$1
   name=$2
   dir=${ARPABET_H_DIR:-}

   if [ "${BWH_SPEECH_SKIP_ARPABET:-0}" = "1" ]; then
      echo "skipping arpabet_h companion test"
      return
   fi
   if [ -z "$dir" ] && [ -f ../arpabet_h/bwh_arpabet.h ]; then
      dir=../arpabet_h
   fi
   if [ -z "$dir" ]; then
      echo "skipping arpabet_h companion test: set ARPABET_H_DIR"
      return
   fi
   if [ ! -f "$dir/bwh_arpabet.h" ]; then
      echo "missing bwh_arpabet.h in ARPABET_H_DIR: $dir" >&2
      exit 1
   fi
   "$compiler" "${CFLAGS_BASE[@]}" -I. -I"$dir" tests/companion_arpabet.c -o "$BUILD_DIR/companion.$name"
   "$BUILD_DIR/companion.$name"
}

check_tool "$CC_GCC"
check_tool "$CC_CLANG"
check_tool "$CXX_GCC"
check_tool "$CXX_CLANG"

echo "checking standalone implementation include"
compile_header "$CC_GCC" gcc
compile_header "$CC_CLANG" clang

echo "checking two-translation-unit build"
compile_two_tu "$CC_GCC" gcc
compile_two_tu "$CC_CLANG" clang

echo "checking BWH_SPEECH_STATIC build"
compile_static "$CC_GCC" gcc
compile_static "$CC_CLANG" clang

echo "building and running C tests"
run_tests_c "$CC_GCC" gcc
run_tests_c "$CC_CLANG" clang

echo "building and running C++ tests"
run_tests_cxx "$CXX_GCC" gcc
run_tests_cxx "$CXX_CLANG" clang

echo "building demo"
build_demo "$CC_GCC" gcc
build_demo "$CC_CLANG" clang

echo "checking arpabet_h companion"
run_arpabet_companion "$CC_GCC" gcc
run_arpabet_companion "$CC_CLANG" clang

if [ "${BWH_SPEECH_SKIP_FUZZ:-0}" != "1" ]; then
   echo "building fuzz harnesses"
   scripts/build-fuzzers.sh
fi

echo "release checks passed"
