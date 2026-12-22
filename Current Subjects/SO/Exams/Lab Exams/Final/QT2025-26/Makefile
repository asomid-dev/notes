all: concat gen_moves rps

concat: concat.c
	gcc -o concat concat.c

gen_moves: gen_moves
	gcc -o gen_moves gen_moves.c

rps: rps
	gcc -o rps rps.c

clean:
	rm -fr concat gen_moves rps

tar:
	tar zcfv final.tar.gz *.c
