CC = gcc
CFLAGS = -g -Wall -std=c99 -fPIC
CCLINK = gcc
RM = rm -f

libgrades.so : grades.o 
	$(CCLINK) -shared -o libgrades.so grades.o -L. -llinked-list

grades.o : grades.c grades.h linked-list.h
	$(CC) $(CFLAGS) -c grades.c -o grades.o

clean:
	$(RM) libgrades.so grades.o