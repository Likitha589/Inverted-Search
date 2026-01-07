OBJ :=$(patsubst %.c,%.o,$(wildcard *.c))

Calc.exe : $(OBJ)
	gcc -o $@ $^

clean:
	rm *.exe *.o
