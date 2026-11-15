CC = gcc
CFLAGS = -Wall -Wextra -std=c11
LDLIBS = -lm

programme: main.o individu.o
	$(CC) main.o individu.o -o programme $(LDLIBS)

main.o: main.c individu.h
	$(CC) $(CFLAGS) -c main.c -o main.o

individu.o: individu.c individu.h
	$(CC) $(CFLAGS) -c individu.c -o individu.o

clean:
	rm -f main.o individu.o programme

.PHONY: clean

#faire make pour créer les fichiers main.o, individu.o, puis lancer le programme
#faire make clean pour nettoyer et supprimer les fichier compilés.