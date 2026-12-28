lms: main.o common.o book.o search.o display.o issue.o file.o
	cc main.o common.o book.o search.o display.o issue.o file.o -o lms

main.o: main.c
	cc -c main.c

common.o: common.c
	cc -c common.c

book.o: book.c
	cc -c book.c

search.o: search.c
	cc -D_GNU_SOURCE -c search.c

display.o: display.c
	cc -c display.c

issue.o: issue.c
	cc -c issue.c

file.o: file.c
	cc -c file.c

clean:
	rm -f *.o lms
