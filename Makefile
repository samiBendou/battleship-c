CC=gcc
CFLAGS=-Wall -Wextra

client: out/client.o lib.a
	$(CC) -o out/bin/client out/client.o -L. out/lib/lib.a

server: out/server.o lib.a
	$(CC) -o out/bin/server out/server.o -L. out/lib/lib.a

out/%.o: src/%.c src/%.h
	$(CC) -c -o $@ $< $(CFLAGS)

out/lib/%.o: src/lib/%.c src/lib/%.h
	$(CC) -c -Iinc -o $@ $< $(CFLAGS) 

lib.a: out/lib/terminal.o out/lib/graphics.o out/lib/game.o out/lib/network.o out/lib/common.o
	ar rcs out/lib/lib.a $^

clean:
	rm -rf out/* && mkdir out/bin && mkdir out/lib