CFLAGS = -g -Wall -Wextra -Wno-unused-parameter
CC = gcc

PROGRAMS = main main_reseau Rec_ReseauV1 Rec_ReseauV2 Rec_ReseauV3 test_recRes graphe_main main_test

.PHONY: all clean

all: $(PROGRAMS)

main: ChaineMain.o Chaine.o SVGwriter.o -lm
	$(CC) -o $@ $^ $(CFLAGS) 

main_reseau: ReconstitueReseau.o Reseau.o SVGwriter.o Chaine.o -lm
	$(CC) -o $@ $^ $(CFLAGS) 

ReconstitueReseau.o: ReconstitueReseau.c
	$(CC) -o $@ -c $^ $(CFLAGS)

ChaineMain.o: ChaineMain.c 
	$(CC) -o $@ -c $^ $(CFLAGS)


Chaine.o: Chaine.c Chaine.h SVGwriter.h 
	$(CC) -o $@ -c $< $(CFLAGS) 


SVGwriter.o: SVGwriter.c SVGwriter.h
	$(CC) -o $@ -c $< $(CFLAGS)

Reseau.o: Reseau.c Reseau.h
	$(CC) -o $@ -c $< $(CFLAGS) 

Hachage.o: Hachage.c Hachage.h
	$(CC) -o $@ -c $< $(CFLAGS) 

ArbreQuat.o: ArbreQuat.c ArbreQuat.h
	$(CC) -o $@ -c $< $(CFLAGS)

Rec_ReseauV1.o: Rec_ReseauV1.c
	$(CC) -o $@ -c $^ $(CFLAGS)
	
Rec_ReseauV1: Rec_ReseauV1.o Reseau.o  Chaine.o SVGwriter.o
	$(CC) -o $@ $^ $(CFLAGS) -lm

Rec_ReseauV2.o: Rec_ReseauV2.c
	$(CC) -o $@ -c $^ $(CFLAGS)

Rec_ReseauV2: Rec_ReseauV2.o Reseau.o  Chaine.o SVGwriter.o
	$(CC) -ggdb -o $@ $^ $(CFLAGS) -lm

Rec_ReseauV3.o: Rec_ReseauV3.c
	$(CC) -o $@ -c $^ $(CFLAGS)

Rec_ReseauV3: Rec_ReseauV3.o Reseau.o  Chaine.o SVGwriter.o
	$(CC) -ggdb -o $@ $^ $(CFLAGS) -lm

test_recRes.o: test_recRes.c
	$(CC) -o $@ -c $^ $(CFLAGS)

test_recRes: test_recRes.o Reseau.o  Chaine.o SVGwriter.o
	$(CC) -ggdb -o $@ $^ $(CFLAGS) -lm

Struct_File.o: Struct_File.c
	$(CC) -o $@ -c $^ $(CFLAGS)

ListeEntier.o: ListeEntier.c
	$(CC) -o $@ -c $^ $(CFLAGS)

graphe.o: graphe.c
	$(CC) -o $@ -c $^ $(CFLAGS)

graphe_main.o:graphe_main.c
	$(CC) -o $@ -c $^ $(CFLAGS)

graphe_main: graphe_main.o graphe.o Reseau.o Chaine.o Struct_File.o ListeEntier.o SVGwriter.o
	$(CC) -ggdb -o $@ $^ $(CFLAGS) -lm

main_test.o: main_test.c
	$(CC) -o $@ -c $^ $(CFLAGS)

main_test: main_test.o graphe.o Reseau.o Chaine.o Struct_File.o ListeEntier.o SVGwriter.o
	$(CC) -ggdb -o $@ $^ $(CFLAGS) -lm

clean:
	rm -f *.o *~ $(PROGRAMS)