a.out : main.o analyzer.o
	gcc -o a.out main.o analyzer.o

main.o : main.c
	gcc -c main.c

analyzer.o : analyzer.c
	gcc -c analyzer.c

clean :
	rm *.o *.out
