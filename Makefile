CC ?= gcc
CFLAGS = -O2 -std=c17 -Wall -Wextra -Werror -ffp-contract=off

all: bench_conformal

bench_conformal: src/conformal_q16_tu.c src/bench_conformal.c
	$(CC) $(CFLAGS) -c src/conformal_q16_tu.c -o tu.o
	$(CC) $(CFLAGS) src/bench_conformal.c tu.o -lm -o bench_conformal

test: bench_conformal
	python3 verify_conformal_z3.py
	./bench_conformal

clean:
	rm -f tu.o bench_conformal
