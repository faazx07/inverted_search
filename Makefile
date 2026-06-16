OBJ := $(patsubst %.c , %.o,$(wildcard *.c))
IV.exe: $(OBJ)
	gcc -o $@ $^
clean: 
	rm *.exe *.o