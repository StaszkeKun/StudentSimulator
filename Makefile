all: compile link

compile:
	g++ -Iinclude -c *.cpp

link:
	g++ *.o -o agh -Llib -lsfml-window -lsfml-graphics -lsfml-system

clean:
	rm -f *.o