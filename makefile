.PHONY: compile test clean run

compile: main
	rm -f *.o

clean:
	rm -f *.o main test_main

main: main.o player.o maze.o ui.o game.o utils.o
	gcc main.o player.o maze.o ui.o game.o utils.o -o main -lncurses

main.o: main.c header_files/main.h
	gcc -c main.c -o main.o -Iheader_files

player.o: player.c header_files/player.h
	gcc -c player.c -o player.o -Iheader_files

maze.o: maze.c header_files/maze.h
	gcc -c maze.c -o maze.o -Iheader_files

ui.o: ui.c header_files/ui.h
	gcc -c ui.c -o ui.o -Iheader_files

game.o: game.c header_files/game.h
	gcc -c game.c -o game.o -Iheader_files

utils.o: utils.c header_files/utils.h
	gcc -c utils.c -o utils.o -Iheader_files

run: compile
	./main

test: test_functions.o unity.o player.o maze.o ui.o game.o utils.o
	gcc test_functions.o unity.o player.o maze.o ui.o game.o utils.o -o test_main -Iheader_files -lncurses
	./test_main

test_functions.o: test_Functions.c header_files/utils.h
	gcc -c test_Functions.c -o test_functions.o -Iheader_files

unity.o: unity/unity.c unity/unity.h
	gcc -c unity/unity.c -o unity.o -Iunity