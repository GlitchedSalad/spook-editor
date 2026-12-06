spook: spook.c
	gcc spook.c -o spook -Wall -Wextra -pedantic -std=c99

clean:
	rm -rf spook *.o