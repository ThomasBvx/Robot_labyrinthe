# Répertoires
SRCDIR = src
LIBDIR = lib
BINDIR = bin
DOCDIR = doc/html doc/latex
TESTDIR = test
INCLUDEDIR = include
TESTS_EXEC = $(TESTDIR)/labyrintheTU $(TESTDIR)/listesTU $(TESTDIR)/cheminTU $(TESTDIR)/directionTU

# Commandes et options
CC = gcc
AR = ar
CFLAGS = -Wall -pedantic -g -I$(INCLUDEDIR)
LDFLAGS = -lm -lcunit

# Fichiers
EXEC = $(BINDIR)/labyrinthe
SRC_FILES = $(SRCDIR)/main.c $(SRCDIR)/direction.c $(SRCDIR)/labyrinthe.c $(SRCDIR)/chemin.c $(SRCDIR)/listes.c $(SRCDIR)/IHM.c  
OBJ_FILES = $(SRC_FILES:.c=.o)
DOXYFILE = Doxyfile

# Fichiers spécifiques pour chaque test unitaire
LABYRINTH_TEST_SRC = $(SRCDIR)/labyrintheTU.c $(SRCDIR)/direction.c $(SRCDIR)/labyrinthe.c $(SRCDIR)/chemin.c $(SRCDIR)/listes.c $(SRCDIR)/IHM.c 
LISTS_TEST_SRC = $(SRCDIR)/listesTU.c $(SRCDIR)/listes.c 
CHEMIN_TEST_SRC = $(SRCDIR)/cheminTU.c $(SRCDIR)/direction.c $(SRCDIR)/labyrinthe.c $(SRCDIR)/chemin.c $(SRCDIR)/listes.c 
DIRECTION_TEST_SRC = $(SRCDIR)/directionTU.c $(SRCDIR)/direction.c

LABYRINTH_TEST_OBJ = $(LABYRINTH_TEST_SRC:.c=.o)
LISTS_TEST_OBJ = $(LISTS_TEST_SRC:.c=.o)
CHEMIN_TEST_OBJ = $(CHEMIN_TEST_SRC:.c=.o)
DIRECTION_TEST_OBJ = $(DIRECTION_TEST_SRC:.c=.o)

.PHONY: doc

# Règles principales
all: $(EXEC) $(TESTS_EXEC) doc

prg: $(EXEC)

# Compilation et édition de liens pour l'exécutable principal
$(EXEC): $(OBJ_FILES)
	mkdir -p $(BINDIR)
	$(CC) -o $@ $^ $(LDFLAGS)

# Compilation des tests unitaires
$(TESTDIR)/labyrintheTU: $(LABYRINTH_TEST_OBJ)
	mkdir -p $(TESTDIR)
	$(CC) -o $@ $^ $(LDFLAGS)

$(TESTDIR)/listesTU: $(LISTS_TEST_OBJ)
	mkdir -p $(TESTDIR)
	$(CC) -o $@ $^ $(LDFLAGS)

$(TESTDIR)/cheminTU: $(CHEMIN_TEST_OBJ)
	mkdir -p $(TESTDIR)
	$(CC) -o $@ $^ $(LDFLAGS)

$(TESTDIR)/directionTU: $(DIRECTION_TEST_OBJ)
	mkdir -p $(TESTDIR)
	$(CC) -o $@ $^ $(LDFLAGS)

# Règles pour compiler les fichiers sources en objets
$(SRCDIR)/%.o: $(SRCDIR)/%.c
	$(CC) -o $@ -c $< $(CFLAGS)

tests: $(TESTS_EXEC)
	@echo "Exécution des tests unitaires :"
	@for test in $(TESTS_EXEC); do \
	    echo "Exécution de $$test :"; \
	    ./$$test; \
	done

doc: $(DOXYFILE)
	@doxygen $(DOXYFILE)

# Nettoyage
clean:
	rm -rf $(BINDIR)/labyrinthe
	rm -f $(SRCDIR)/*.o
	rm -f $(TESTDIR)/*.o
	rm -f $(TESTS_EXEC)
	rm -rf $(DOCDIR)

