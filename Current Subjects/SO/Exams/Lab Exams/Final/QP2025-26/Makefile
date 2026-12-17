all: catbuf genfile conchar

catbuf: catbuf.c
	gcc -o catbuf catbuf.c

genfile: genfile.c
	gcc -o genfile genfile.c

conchar: conchar.c
	gcc -o conchar conchar.c

clean: catbuf
	rm -fr catbuf genfile ff conchar
