CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g

all: mystack

mystack: tester.o stack.o
	$(CC) $(CFLAGS) -o mystack tester.o stack.o

tester.o: tester.c
	$(CC) $(CFLAGS) -c tester.c -o tester.o

stack.o: stack.c
	$(CC) $(CFLAGS) -c stack.c -o stack.o

clean:
	rm -f mystack *.o
