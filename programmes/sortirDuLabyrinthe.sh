#!/bin/bash

# Repertoires programmes
LABY_DIR="labyrinthe"
LABY_TEST_DIR="test"
ROBOT_DIR="robot"

# Path executables
EXEC_LABY="$LABY_DIR/bin/labyrinthe"
EXEC_ROBOT="$ROBOT_DIR/bin/robot"

# Fichier entre labyrinthe
fichier_entree="$1"

if [ $# -lt 1 ]; then
    echo "Utilisation: $0 <fichier_labyrinthe.txt>"
    exit 1
fi
if [ ! -f "$fichier_entree" ]; then
    echo "Erreur le fichier du labyrinthe : ${fichier_entree} n'existe pas."
    exit -1
fi

# Compilation des programmes si pas disponibles
if [ ! -f "$EXEC_LABY" ]; then
    make prg -C "$LABY_DIR"
fi

if [ ! -f "$EXEC_ROBOT" ]; then
    make prg -C "$ROBOT_DIR"
fi

echo "Resolution du Labyrinthe..."
debut=$(date +%s%3N)

./$EXEC_LABY $fichier_entree | ./$EXEC_ROBOT

fin=$(date +%s%3N)

secondes=$(( ($fin - $debut) / 1000))
millisecondes=$(( ($fin - $debut) % 1000))

echo "Temps d'exécution: ${secondes}.$(printf "%.3d" $millisecondes) secondes"