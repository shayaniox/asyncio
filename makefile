CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -g -I.
LDFLAGS :=
LDLIBS  :=

run: main
	@./main

main: main.c errfunc.c
	$(CC) $(CFLAGS) $^ -o $@

errfunc.o: errfunc.c errfunc.h
	$(CC) $(CFLAGS) -c $< -o $@

main.o: main.c main.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f main *.o
