#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "labyrinthe.h"
#include "direction.h"
#include "commande.h"
#include "IHM.h"

//extraireCoteEntreeSortieDeTxt
int IHM_extraireCoteEntreeSortieDeTxt(const char *nomFichier, int *cote, int *entree, DIR_Direction *positionPorteEntree, int *sortie, DIR_Direction *positionPorteSortie)
{
    FILE* fichier;
    char ligne[5];
    int entreeTemp;
    char dirEntree;
    int sortieTemp;
    char dirSortie;

    fichier = fopen(nomFichier, "r");
    if (fichier == NULL)
	{
        perror("Erreur d'ouverture du fichier");
        return -1;
    }

	if (fgets(ligne, sizeof(ligne), fichier) == NULL)
	{
        fprintf(stderr, "Erreur : fichier vide ou problème lors de la lecture\n");
        fclose(fichier);
        return 0;
    }

    *cote = atoi(ligne);

    // Lecture de la deuxième ligne : case d'entrée et direction
    if (fgets(ligne, sizeof(ligne), fichier) == NULL)
	{
        fprintf(stderr, "Erreur : manque d'informations pour la case d'entrée\n");
        fclose(fichier);
        return 0;
    }
    if (sscanf(ligne, "%d%c", &entreeTemp, &dirEntree) != 2)
	{
        fprintf(stderr, "Erreur : format incorrect pour la case d'entrée\n");
        fclose(fichier);
        return 0;
    }
    *entree = entreeTemp;

	switch (dirEntree)
	{
		case 'H': 
			*positionPorteEntree =HAUT;
			break;
		case 'B': 
			*positionPorteEntree = BAS;
			break;
		case 'G': 
			*positionPorteEntree = GAUCHE;
			break;
		case 'D': 
			*positionPorteEntree = DROITE;
			break;
	}

    // Lecture de la troisième ligne : case de sortie et direction
    if (fgets(ligne, sizeof(ligne), fichier) == NULL)
	{
        fprintf(stderr, "Erreur : manque d'informations pour la case de sortie\n");
        fclose(fichier);
        return 0;
    }

    if (sscanf(ligne, "%d%c", &sortieTemp, &dirSortie) != 2)
	{
        fprintf(stderr, "Erreur : format incorrect pour la case de sortie\n");
        fclose(fichier);
        return 0;
    }
    *sortie = sortieTemp;
	switch (dirSortie)
	{
		case 'H': 
			*positionPorteSortie = HAUT;
			break;
		case 'B': 
			*positionPorteSortie = BAS;
			break;
		case 'G': 
			*positionPorteSortie = GAUCHE;
			break;
		case 'D': 
			*positionPorteSortie = DROITE;
			break;
	}

    fclose(fichier);
    return 1; 
}

//extraireLiens
int *IHM_extraireLiens(const char *nomFichier, int *nbEntiers)
{ 
	FILE* fichier;
	int *entiers; // Tableau dynamique pour stocker les entiers
    int entier1, entier2; // Variables temporaires pour lire les valeurs
	char ligne[6]; // Lire chaque ligne du fichier
	int i;
	int *temp;

	fichier = fopen(nomFichier, "r");
	entiers = NULL;
    if (fichier == NULL)
	{
        fprintf(stderr, "Erreur : impossible d'ouvrir le fichier %s\n", nomFichier);
        return NULL;
    }

    *nbEntiers = 0; // Initialiser le compteur d'entiers

	//sauter les 3 premieres lignes
	for (i = 0; i < 3; i++)
	{
		fgets(ligne, sizeof(ligne), fichier);
	}

    while (fgets(ligne, sizeof(ligne), fichier))
	{
    
        // Extraire les deux entiers de la ligne (séparés par un tiret)
        if (sscanf(ligne, "%d-%d", &entier1, &entier2) == 2)
		{
            // Ajouter le premier entier au tableau
            temp = realloc(entiers, (*nbEntiers + 1) * sizeof(int));
            if (temp == NULL)
			{
                fprintf(stderr, "Erreur : allocation mémoire échouée\n");
                free(entiers);
                fclose(fichier);
                return NULL;
            }
            entiers = temp;
            entiers[*nbEntiers] = entier1;
            (*nbEntiers)++;

            // Ajouter le deuxième entier au tableau
            temp = realloc(entiers, (*nbEntiers + 1) * sizeof(int));
            if (temp == NULL)
			{
                fprintf(stderr, "Erreur : allocation mémoire échouée\n");
                free(entiers);
                fclose(fichier);
                return NULL;
            }
            entiers = temp;
            entiers[*nbEntiers] = entier2;
            (*nbEntiers)++;
        }
    }
    fclose(fichier);
    return entiers;
}

// afficher Lab
void IHM_afficherLabyrinthe(LAB_Labyrinthe lab)
{
	int totalCases, i;

	totalCases = lab.taille * lab.taille;
	printf("Labyrinthe (taille: %d x %d):\n", lab.taille, lab.taille);
	printf("Entree: Case %d (Direction: %d)\n", lab.entree, lab.directionEntree);
	printf("Sortie: Case %d (Direction: %d)\n\n", lab.sortie, lab.directionSortie);

	for (i = 0; i < totalCases; i++)
	{
		printf("Case %d:\n", lab.cases[i].numero);
		printf("  HAUT   -> %d\n", lab.cases[i].liens[0]);
		printf("  BAS    -> %d\n", lab.cases[i].liens[1]);
		printf("  GAUCHE -> %d\n", lab.cases[i].liens[2]);
		printf("  DROITE -> %d\n", lab.cases[i].liens[3]);
		printf("\n");
	}
}

//creerLabyrinthe
LAB_Labyrinthe *IHM_creerLabyrinthe(char *nomFichier)
{
	int cote, entree, sortie, nbEntiers;
	DIR_Direction positionEntree, positionSortie;
	int* entiers;

	if (IHM_extraireCoteEntreeSortieDeTxt(nomFichier, &cote, &entree, &positionEntree, &sortie, &positionSortie))
	{
		LAB_Labyrinthe* labyrinthe = LAB_creerLabyrinthePlein(cote, entree, positionEntree, sortie, positionSortie);
    	entiers = IHM_extraireLiens(nomFichier, &nbEntiers);

		for (int i = 0; i <= nbEntiers-1; i = i + 2)
		{
			LAB_casserMur(labyrinthe, entiers[i], entiers[i + 1]);
		}
		return labyrinthe;
	}
	return NULL;
}


//afficherEntiers
void IHM_afficherEntiers(int *entiers, int nbEntiers)
{
    if (entiers == NULL || nbEntiers == 0)
	{
        printf("Aucun entier à afficher.\n");
        return;
    }
    printf("Entiers dans le fichier :\n");
    for (int i = 0; i < nbEntiers; i++)
	{
        printf("%d ", entiers[i]);
    }
    printf("\n");
}

int IHM_commandesEnSortie(FILE* sortieStandard, Liste cheminCommandes)
{
    COM_Commande commande;

    for (int i = 0; i < LIS_obtenirTailleListe(cheminCommandes); i ++) {
        commande = LIS_obtenirElementListe(cheminCommandes, i);

        switch (commande) {
            case AV:
                fprintf(sortieStandard, "AV\n");
                break;
            case TG:
                fprintf(sortieStandard, "TG\n");
                break;
            case TD:
                fprintf(sortieStandard, "TD\n");
                break;
            default:
                fprintf(stderr, "Erreur : format de commande invalide\n");
                return -1;
        }
    }
    fputc('.', sortieStandard);
    fputc('\n', sortieStandard);

    return 1;
}