Result: main.o Matrix.o Integral.o
	gcc main.o -o Result
main.o: main.c
	gcc -c main.c

integral.o: Integral.c Integral.h
	gcc -c Integral.c

Matrix.o: Matrix.c Matrix.h
	gcc -c Matrix.c

clean:
	rm *.o Result