#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "direction.h"
#include "labyrinthe.h"
#include "chemin.h"
#include "listes.h"
#include "IHM.h"


int main(int argc, char **argv)
{

	if (argc <= 1)
	{
		printf("Utilisation: %s <fichier_entre_labyrinthe> [fichier_sortie_labyrinthe]\n", argv[0]);
		return -1;
	}

	LAB_Labyrinthe *lab;

	lab = IHM_creerLabyrinthe(argv[1]);
	//IHM_afficherLabyrinthe(*lab);

	ListeListe *map;
	map = CHE_creerMapDistance(*lab);

	Liste *chemin;
	chemin = CHE_reconstituerChemin(*lab, *map);

	Liste *cheminDirections;
	cheminDirections = CHE_cheminEnDirections(*lab, *chemin);

    Liste *cheminCommandes;
    cheminCommandes = CHE_directionsEnCommandes(*cheminDirections);
    
    IHM_commandesEnSortie(stdout, *cheminCommandes);

	LIS_libererListe(chemin);
	LIS_libererListe(cheminDirections);
	LIS_libererListe(cheminCommandes);
	LIS_libererListeListe(map);

	return EXIT_SUCCESS;
}
