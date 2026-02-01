#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>
#include "labyrinthe.h"
#include "direction.h"

LAB_Labyrinthe *LAB_creerLabyrinthePlein(unsigned int cote, unsigned int entree, DIR_Direction positionEntree, unsigned int sortie, DIR_Direction positionSortie) 
{

    unsigned int i, j;

    assert(entree >= 1 && entree <= cote * cote
        && sortie >= 1 && sortie <= cote * cote
        && entree != sortie);

    unsigned int totalCases = cote * cote;
    LAB_Labyrinthe *lab;

    lab = (LAB_Labyrinthe *)malloc(sizeof(LAB_Labyrinthe));
	lab->cases = (LAB_Case*)malloc(totalCases * sizeof(LAB_Case));

    lab->taille = cote;
    lab->entree = entree;
    lab->directionEntree = positionEntree;
    lab->sortie = sortie;
    lab->directionSortie = positionSortie;
	
    for(i = 0; i < totalCases; i++)
	{
		lab->cases[i].numero = i + 1;  
		for (j = 0; j < 4; j++)
		{
			lab->cases[i].liens[j] = 0;  
		}
	}

    return lab;
}


//obtenirTaille
unsigned int LAB_obtenirTaille(LAB_Labyrinthe lab)
{
	return lab.taille;
}

//obtenirEntree
unsigned int LAB_obtenirEntree(LAB_Labyrinthe lab)
{
	return lab.entree;
}

//obtenirSortie
unsigned int LAB_obtenirSortie(LAB_Labyrinthe lab)
{
	return lab.sortie;
}

//obtenirPositionEntree
DIR_Direction LAB_obtenirPositionEntree(LAB_Labyrinthe lab)
{
	return lab.directionEntree;
}

//obtenirPositionSortie
DIR_Direction LAB_obtenirPositionSortie(LAB_Labyrinthe lab)
{
	return lab.directionSortie;
}

//estDansLabyrinthe
bool LAB_estDansLabyrinthe(LAB_Labyrinthe lab, unsigned int numeroCase)
{
	unsigned int cote, totalCases;

	cote = LAB_obtenirTaille(lab);
	totalCases = cote*cote;
	if(numeroCase < 1 || numeroCase > totalCases)
	{
        	return false;
    	}
	else
	{
		return true;
	}
}

//obtenirDirection
DIR_Direction LAB_obtenirDirection(LAB_Labyrinthe labyrinthe, unsigned int case1, unsigned int case2)
{
    assert(LAB_estDansLabyrinthe(labyrinthe, case1) && LAB_estDansLabyrinthe(labyrinthe, case2));

    unsigned int cote;

    cote = LAB_obtenirTaille(labyrinthe);
    if(case2 == case1 - cote)
	{
        return HAUT;
    	}
	else if(case2 == case1 + 1)
	{
        return DROITE;
    	}
	else if(case2 == case1 + cote)
	{
        return BAS;
   	}
	else if(case2 == case1 - 1)
	{
        return GAUCHE;
   	}
	else
	{
        return -1;
    	}
}

//caseVoisine
unsigned int LAB_caseVoisine(LAB_Labyrinthe lab, unsigned int num_case, DIR_Direction direction)
{
	assert(LAB_estDansLabyrinthe(lab, num_case));

	switch(direction)
	{
		case HAUT: 
			return lab.cases[num_case - 1].liens[0];
			break;
		case BAS: 
			return lab.cases[num_case - 1].liens[1];
			break;
		case GAUCHE: 
			return lab.cases[num_case - 1].liens[2];
			break;
		case DROITE: 
			return lab.cases[num_case - 1].liens[3];
			break;
		default:
			return 0;
			break;
	}
}

//casserMur
void LAB_casserMur(LAB_Labyrinthe *labyrinthe, unsigned int case1, unsigned int case2)
{	
	assert((LAB_estDansLabyrinthe(*labyrinthe, case1) && LAB_estDansLabyrinthe(*labyrinthe, case2)));

	DIR_Direction direction;

	direction = LAB_obtenirDirection(*labyrinthe, case1, case2);
	switch(direction)
	{
		case HAUT: 
			labyrinthe->cases[case1 - 1].liens[0] = case2;
			labyrinthe->cases[case2 - 1].liens[1] = case1;
			break;
		case BAS: 
			labyrinthe->cases[case1 - 1].liens[1] = case2;
			labyrinthe->cases[case2 - 1].liens[0] = case1;
			break;
		case GAUCHE: 
			labyrinthe->cases[case1 - 1].liens[2] = case2;
			labyrinthe->cases[case2 - 1].liens[3] = case1;
			break;
		case DROITE: 
			labyrinthe->cases[case1 - 1].liens[3] = case2;
			labyrinthe->cases[case2 - 1].liens[2] = case1;
			break;
	}
}

//sontAccessibles
bool LAB_sontAccessibles(LAB_Labyrinthe lab, unsigned int case1, unsigned int case2)
{
	assert((LAB_estDansLabyrinthe(lab, case1) && LAB_estDansLabyrinthe(lab, case2)));	

	DIR_Direction direction;

	direction = LAB_obtenirDirection(lab, case1, case2);
	return LAB_caseVoisine(lab, case1, direction) == case2;
}

//directionsPossibles
DIR_Direction *LAB_directionsPossibles(LAB_Labyrinthe lab, unsigned int numCase)
{	
    assert(LAB_estDansLabyrinthe(lab, numCase));

    DIR_Direction *directionPos;
    unsigned int i, numCaseHaut, numCaseBas, numCaseGauche, numCaseDroite, largeurLab;

    largeurLab = LAB_obtenirTaille(lab);
    directionPos = (DIR_Direction*)malloc(4 * sizeof(DIR_Direction));
    
    for(i = 0; i < 4; i++)
    {
        directionPos[i] = -1;
    }
    
    numCaseHaut = numCase - largeurLab;
    numCaseBas = numCase + largeurLab;
    numCaseGauche = numCase - 1;
    numCaseDroite = numCase + 1;
    
    if(LAB_estDansLabyrinthe(lab, numCaseHaut) && LAB_sontAccessibles(lab, numCase, numCaseHaut))
    {
        directionPos[0] = HAUT;
    }
    if(LAB_estDansLabyrinthe(lab,numCaseBas) && LAB_sontAccessibles(lab, numCase, numCaseBas))
    {
        directionPos[1] = BAS;
    }
    if(LAB_estDansLabyrinthe(lab, numCaseGauche) && LAB_sontAccessibles(lab, numCase, numCaseGauche))
    {
        directionPos[2] = GAUCHE;
    }
    if(LAB_estDansLabyrinthe(lab, numCaseDroite) && LAB_sontAccessibles(lab, numCase, numCaseDroite))
    {
        directionPos[3] = DROITE;
    }
    return directionPos;
}

//estUneIntersection
bool LAB_estUneIntersection(LAB_Labyrinthe lab, unsigned int num_case, DIR_Direction direction)
{
	assert(LAB_estDansLabyrinthe(lab, num_case));

	DIR_Direction *directions;
	unsigned int i;

	directions = LAB_directionsPossibles(lab, num_case);
	for(i = 0; i < 4; i++)
	{
		if(directions[i] == HAUT || directions[i] == BAS)
		{
			if(direction == GAUCHE || direction == DROITE)
				return true;
		}
		else if(directions[i] == GAUCHE || directions[i] == DROITE)
		{
			if(direction == HAUT || direction == BAS)
				return true;
		}
	}
	return false;
}

// Liberer le labyrinthe 
void LAB_libererLabyrinthe(LAB_Labyrinthe* lab)
{
	if(lab != NULL)
	{
		if(lab->cases != NULL) //On libère aussi les cases !
		{
			free(lab->cases);
		}
		free(lab);
	}
}
