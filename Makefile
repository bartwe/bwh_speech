CC ?= cc
CXX ?= c++
CFLAGS ?= -std=c89 -Wall -Wextra -pedantic -O2
CXXFLAGS ?= -std=c++98 -Wall -Wextra -pedantic -O2

C_TESTS = smoke queue parser abi_probe compile_no_stdio dll_build

.PHONY: all test demo check clean

all: test demo

test: $(C_TESTS:%=tests/%) tests/smoke_cpp
	@for t in $(C_TESTS); do ./tests/$$t; done
	./tests/smoke_cpp

demo: demo.c bwh_speech.h
	$(CC) $(CFLAGS) -I. -o demo demo.c

check:
	bash scripts/check-release.sh

tests/smoke: tests/smoke.c bwh_speech.h
	$(CC) $(CFLAGS) -I. -o tests/smoke tests/smoke.c

tests/queue: tests/queue.c bwh_speech.h
	$(CC) $(CFLAGS) -I. -o tests/queue tests/queue.c

tests/parser: tests/parser.c bwh_speech.h
	$(CC) $(CFLAGS) -I. -o tests/parser tests/parser.c

tests/abi_probe: tests/abi_probe.c bwh_speech.h
	$(CC) $(CFLAGS) -I. -o tests/abi_probe tests/abi_probe.c

tests/compile_no_stdio: tests/compile_no_stdio.c bwh_speech.h
	$(CC) $(CFLAGS) -I. -o tests/compile_no_stdio tests/compile_no_stdio.c

tests/dll_build: tests/dll_build.c bwh_speech.h
	$(CC) $(CFLAGS) -I. -o tests/dll_build tests/dll_build.c

tests/smoke_cpp: tests/smoke_cpp.cpp bwh_speech.h
	$(CXX) $(CXXFLAGS) -I. -o tests/smoke_cpp tests/smoke_cpp.cpp

clean:
	rm -f tests/smoke tests/queue tests/parser tests/abi_probe
	rm -f tests/compile_no_stdio tests/dll_build tests/smoke_cpp demo
