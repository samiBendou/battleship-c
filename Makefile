CC=gcc
CFLAGS=-IW.

out/%.o: src/%.c
	$(CC) -c -o $@ $< $(CFLAGS)

bin-%: out/%.o
	$(CC) -o out/bin/$* out/$*.o

clean:
	rm -rf out/* && mkdir out/bin