CC     := clang
CFLAGS := -std=c23 -Wall -Wfatal-errors
TESTS  := test_00 test_01 test_02

all: test build/tests/

build/tests/:
	mkdir -p build/tests/
test: build/tests/ $(TESTS)
	@failed=0; \
	printf -- '-%.0s' {1..100};\
	printf -- '\n';\
	printf '[info] process tests\n\n';\
	for t in $(TESTS); do \
		printf '== RUN  %s\n' ./build/$$t; \
		if ./build/$$t; \
		then printf '\033[32mResult: PASS %s\033[0m\n\n' $$t; \
		else printf '\033[31mResult: FAIL %s (exit %d)\033[0m\n\n' $$t $$?; failed=1; fi; \
	done; \
	printf -- '-%.0s' {1..100};\
	printf -- '\n';\
	exit $$failed
build/tests/test_%.o: tests/test_%.c
	$(CC) $(CFLAGS) -c $< -o $@
test_%: build/tests/test_%.o
	$(CC) $(CFLAGS) $< -o build/$@
clean: 
	rm -rf build/
	
.PHONY: test clean
.PRECIOUS: build/tests/test_%.o