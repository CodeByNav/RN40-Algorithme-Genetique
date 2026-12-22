CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g
LDLIBS = -lm

programme: main.o individu.o population.o
	$(CC) main.o individu.o population.o -o programme $(LDLIBS)

main.o: main.c individu.h population.h
	$(CC) $(CFLAGS) -c main.c -o main.o

individu.o: individu.c individu.h
	$(CC) $(CFLAGS) -c individu.c -o individu.o 

population.o: population.c population.h
	$(CC) $(CFLAGS) -c population.c -o population.o

clean:
	rm -f main.o individu.o population.o programme

.PHONY: clean

#faire make pour créer les fichiers main.o, individu.o, puis lancer le programme
#faire make clean pour nettoyer et supprimer les fichier compilés.