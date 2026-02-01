# Répertoires
SRCDIR = src
LIBDIR = lib
BINDIR = bin
DOCDIR = doc/html doc/latex
TESTDIR = test
INCLUDEDIR = include
TESTS_EXEC = $(TESTDIR)/robotTU 

# Commandes et options
CC = gcc
AR = ar
CFLAGS = -Wall -pedantic -g -I$(INCLUDEDIR)
LDFLAGS = -lm -lcunit -lwiringPi -lwiringPiDev

# Fichiers
EXEC = $(BINDIR)/robot
SRC_FILES = $(SRCDIR)/main.c $(SRCDIR)/mutex.c $(SRCDIR)/capteur.c $(SRCDIR)/gpio.c $(SRCDIR)/IHM.c $(SRCDIR)/IMM.c $(SRCDIR)/moteur.c $(SRCDIR)/robot.c
OBJ_FILES = $(SRC_FILES:.c=.o)
DOXYFILE = Doxyfile

# Fichiers spécifiques pour chaque test unitaire
ROBOT_TEST_SRC = $(SRCDIR)/robotTU.c

ROBOT_TEST_OBJ = $(ROBOT_TEST_SRC:.c=.o)

.PHONY: doc

# Règles principales
all: $(EXEC) $(TESTS_EXEC)

prg: $(EXEC)

# Compilation et édition de liens pour l'exécutable principal
$(EXEC): $(OBJ_FILES)
	mkdir -p $(BINDIR)
	$(CC) -o $@ $^ $(LDFLAGS)

# Compilation des tests unitaires
$(TESTDIR)/robotTU: $(ROBOT_TEST_OBJ)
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
	rm -rf $(BINDIR)/robot
	rm -f $(SRCDIR)/*.o
	rm -f $(TESTDIR)/*.o
	rm -f $(TESTS_EXEC)
	rm -rf $(DOCDIR)
