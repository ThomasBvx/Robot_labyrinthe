#include<stdlib.h>
#include"chemin.h"
#include"direction.h"
#include"labyrinthe.h"
#include"listes.h"

//actualiserOrientationRobot
void CHE_actualiserOrientationRobot(DIR_Direction *orientationRobot, COM_Commande commande)
{
    if(commande != AV)
    {
        if((*orientationRobot == HAUT && commande == TD) ||
           (*orientationRobot == BAS && commande == TG))
            *orientationRobot = DROITE;
        else if((*orientationRobot == HAUT && commande == TG) ||
                (*orientationRobot == BAS && commande == TD))
                *orientationRobot = GAUCHE;
        else if((*orientationRobot == DROITE && commande == TD) ||
                (*orientationRobot == GAUCHE && commande == TG))
                *orientationRobot = BAS;
        else
            *orientationRobot = HAUT;

    }
}

//directionEnCommandes
Liste *CHE_directionsEnCommandes(Liste cheminDir)
{
    DIR_Direction orientationRobot, directionSuivante;
    Liste *cheminCommandes;
    int etapeChemin, indiceCommande;
    COM_Commande commande;

    indiceCommande = 0;
    orientationRobot = LIS_obtenirElementListe(cheminDir, 0);
    cheminCommandes = LIS_initListeVide();
	LIS_ajouterElementListe(cheminCommandes, AV);
    indiceCommande++;
    etapeChemin = 1;
    while(etapeChemin < LIS_obtenirTailleListe(cheminDir))
    {
		directionSuivante = LIS_obtenirElementListe(cheminDir, etapeChemin);
        if(orientationRobot == directionSuivante)
            commande = AV;
        else if((orientationRobot == HAUT && directionSuivante == DROITE) ||
                (orientationRobot == BAS && directionSuivante == GAUCHE) ||
                (orientationRobot == GAUCHE && directionSuivante == HAUT) ||
                (orientationRobot == DROITE && directionSuivante == BAS))
                commande = TD;
        else    
            commande = TG;

        if(commande != AV)
        {
			LIS_ajouterElementListe(cheminCommandes, commande);
            CHE_actualiserOrientationRobot(&orientationRobot, commande);
        }
        else
        {
			LIS_ajouterElementListe(cheminCommandes, commande);
            etapeChemin++;
        }
    }
    return cheminCommandes;
}

//creerMapDistance
ListeListe *CHE_creerMapDistance(LAB_Labyrinthe lab)
{
	ListeListe *mapDistance;
	Liste *lDistance;
	int distance, caseActuelle, caseV, i, j, tailleL;
	Liste *CaseVisitees;
	Liste *lDistanceSuiv;
	DIR_Direction *directions;

	mapDistance = LIS_initListeListeVide();
	lDistance = LIS_initListeVide();
	distance = 0;
	CaseVisitees = LIS_initListeVide();
	LIS_ajouterElementListe(CaseVisitees, LAB_obtenirEntree(lab));
	LIS_ajouterElementListe(lDistance, LAB_obtenirEntree(lab));
	LIS_ajouterElementListeListe(mapDistance, *lDistance);
	while(!(LIS_estPresent(*LIS_obtenirElementListeListe(*mapDistance, distance), LAB_obtenirSortie(lab))))
	{
		lDistanceSuiv = LIS_initListeVide();
		distance++;
		lDistance = LIS_obtenirElementListeListe(*mapDistance, distance - 1);
		tailleL = LIS_obtenirTailleListe(*lDistance);
		for(i = 0; i < tailleL; i++)
		{
			caseActuelle = LIS_obtenirElementListe(*lDistance, i);
			directions = LAB_directionsPossibles(lab, caseActuelle);
			for(j = 0; j < 4; j++)
			{
				if(directions[j] != -1)
				{
					caseV = LAB_caseVoisine(lab, caseActuelle, directions[j]);
					if(!(LIS_estPresent(*CaseVisitees, caseV)))
					{
						LIS_ajouterElementListe(lDistanceSuiv, caseV);
						LIS_ajouterElementListe(CaseVisitees, caseV);
					}
				}
			}
		}
		LIS_ajouterElementListeListe(mapDistance, *lDistanceSuiv);
	}
	return mapDistance;
}

//afficherMapDistance
void CHE_afficherMapDistance(ListeListe mapDistance)
{
	int i, j;

	for(i = 0; i < LIS_obtenirTailleListeListe(mapDistance); i++)
	{
		printf("%d : ", i);
		Liste *l = LIS_obtenirElementListeListe(mapDistance, i);
		for(j = 0; j < LIS_obtenirTailleListe(*l); j++)
		{
			printf("%d ", LIS_obtenirElementListe(*l, j));
		}
		printf("\n");
	}
}

//reconstituerChemin
Liste *CHE_reconstituerChemin(LAB_Labyrinthe lab, ListeListe mapDistance)
{
	int distance, caseSortie, caseEntree, i, j, caseParent, caseEnfant;
	Liste *chemin;
	Liste *lCasesDistance;
	DIR_Direction *directions;
	bool trouve;

	caseSortie = LAB_obtenirSortie(lab);
	caseEntree = LAB_obtenirEntree(lab);
	distance = LIS_obtenirTailleListeListe(mapDistance);
	chemin = LIS_initListeVide();
	LIS_ajouterElementListe(chemin,caseSortie);
	while(LIS_obtenirElementListe(*chemin, LIS_obtenirTailleListe(*chemin) - 1) != caseEntree)
	{
		distance--;
		caseParent = LIS_obtenirElementListe(*chemin, LIS_obtenirTailleListe(*chemin) - 1);
		directions = LAB_directionsPossibles(lab, caseParent);
		trouve = false;
		lCasesDistance = LIS_initListeVide();
		for(i = 0; i < 4; i++)
		{
			lCasesDistance = LIS_obtenirElementListeListe(mapDistance, distance);
			for(j = 0; j < LIS_obtenirTailleListe(*lCasesDistance); j++)
			{
				caseEnfant = LIS_obtenirElementListe(*lCasesDistance, j);
				if(LAB_caseVoisine(lab, caseParent, directions[i]) == caseEnfant && !trouve)
				{
					trouve = true;
					LIS_ajouterElementListe(chemin, caseEnfant);
				}
			}
		}
	}
	chemin = LIS_inverseListe(chemin);
	return chemin;
}

//cheminEnDirections
Liste *CHE_cheminEnDirections(LAB_Labyrinthe lab, Liste chemin)
{
	Liste *cheminDir;
	int etapeChemin, caseActuelle, caseSuivante, i;
	DIR_Direction direction;

	cheminDir = LIS_initListeVide();
	LIS_ajouterElementListe(cheminDir, DIR_directionOpposee(LAB_obtenirPositionEntree(lab)));
	DIR_Direction directions[4] = {HAUT, BAS, GAUCHE, DROITE};
	etapeChemin = 0;
	while(LIS_obtenirElementListe(chemin, etapeChemin) != LAB_obtenirSortie(lab))
	{
		caseActuelle = LIS_obtenirElementListe(chemin, etapeChemin);
		caseSuivante = LIS_obtenirElementListe(chemin, etapeChemin + 1);
		for(i = 0; i < 4; i++)
		{
			direction = directions[i];
			if(LAB_caseVoisine(lab, caseActuelle, direction) == caseSuivante)
			{
				if((LIS_obtenirElementListe(*cheminDir, LIS_obtenirTailleListe(*cheminDir) - 1) == direction))
				{
					if(LAB_estUneIntersection(lab, caseActuelle, direction))
						LIS_ajouterElementListe(cheminDir, direction);
				}
				else
					LIS_ajouterElementListe(cheminDir, direction);
			}
		}
		etapeChemin++;
	}
	if((LIS_obtenirElementListe(*cheminDir, LIS_obtenirTailleListe(*cheminDir) - 1) == LAB_obtenirPositionSortie(lab)))
	{
		if(LAB_estUneIntersection(lab, LAB_obtenirSortie(lab), (LIS_obtenirElementListe(*cheminDir, LIS_obtenirTailleListe(*cheminDir) - 1))))
			LIS_ajouterElementListe(cheminDir, LAB_obtenirPositionSortie(lab));
	}
	else
		LIS_ajouterElementListe(cheminDir, LAB_obtenirPositionSortie(lab));

	return cheminDir;
}
