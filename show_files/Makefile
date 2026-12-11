OBJFILES = main.o vector.o show_engine.o
CFLAGS   = -Wall -g
EXE 	 = show

$(EXE): $(OBJFILES)
	$(CC) $(CFLAGS) $^ -o $@

vector.o: ../own_lib/vector.c ../own_lib/vector.h
	$(CC) $(CFLAGS) $< -c -o $@

show_engine.o: show_engine.c show_engine.h
	$(CC) $(CFLAGS) $< -c -o $@

main.o: main.c show_engine.h
	$(CC) $(CFLAGS) $< -c -o $@

run: $(EXE)
	./$(EXE)

install: $(EXE)
	mkdir -p ~/.local/bin
	cp $(EXE) ~/.local/bin

clean_garb:
	rm -f *.o

clean:
	rm -f $(EXE) *.o
