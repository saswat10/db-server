flags=-O0 -Wall -std=c2x
ldflags=

all: htable

htable: htable.o
	cc ${flags} $^ -o $@ ${ldflags}

htable.o: htable.c
	cc ${flags} -c $^

clean:
	rm -f *.o htable