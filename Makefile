OBJ := $(patsubst %.c, %.o, $(wildcard *.c))

Invert.exe: $(OBJ)
	gcc -o $@ $^

clean:
	rm -f *.o *.exe
