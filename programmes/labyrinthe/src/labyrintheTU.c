#include <stdio.h>
#include <CUnit/Basic.h>
#include <string.h>
#include <stdbool.h>
#include "labyrinthe.h"
#include "direction.h"
#include "IHM.h"

int init_suite_success(void)
{
	return 0; 
}

int clean_suite_success(void)
{
	return 0; 
}

//test_obtenirEntree
void test_obtenirEntree(void)
{
	LAB_Labyrinthe* labyrinthe = LAB_creerLabyrinthePlein(5, 6, GAUCHE, 20, DROITE);
	CU_ASSERT_TRUE(LAB_obtenirEntree(*labyrinthe) == 6);
}

//test_obtenirSortie
void test_obtenirSortie(void)
{
	LAB_Labyrinthe* labyrinthe = LAB_creerLabyrinthePlein(5, 6, GAUCHE, 20, DROITE);
	CU_ASSERT_TRUE(LAB_obtenirSortie(*labyrinthe) == 20);
}

//test_obtenirPositionEntree
void test_obtenirPositionEntree(void)
{
	LAB_Labyrinthe* labyrinthe = LAB_creerLabyrinthePlein(5, 6, GAUCHE, 20, DROITE);
	CU_ASSERT_TRUE(LAB_obtenirPositionEntree(*labyrinthe) == GAUCHE);
}

//test_obtenirPositionSortie
void test_obtenirPositionSortie(void)
{
	LAB_Labyrinthe* labyrinthe = LAB_creerLabyrinthePlein(5, 6, GAUCHE, 20, DROITE);
	CU_ASSERT_TRUE(LAB_obtenirPositionSortie(*labyrinthe) == DROITE);
}

//test_obtenirTaille
void test_obtenirTaille(void)
{
	LAB_Labyrinthe* labyrinthe = LAB_creerLabyrinthePlein(5, 6, GAUCHE, 20, DROITE);
	CU_ASSERT_TRUE(LAB_obtenirTaille(*labyrinthe) == 5);
}

//test_sontAccessibles
void test_sontAccessibles1(void)
{
	LAB_Labyrinthe* labyrinthe = LAB_creerLabyrinthePlein(5, 6, GAUCHE, 20, DROITE);
	LAB_casserMur(labyrinthe, 2, 3);
	CU_ASSERT_TRUE(LAB_sontAccessibles(*labyrinthe, 2, 3));
}

void test_sontAccessibles2(void)
{
	LAB_Labyrinthe* labyrinthe = LAB_creerLabyrinthePlein(5, 6, GAUCHE, 20, DROITE);
	CU_ASSERT_FALSE(LAB_sontAccessibles(*labyrinthe, 2, 3));
}

//test_caseVoisine
void test_caseVoisine1(void)
{
	int resultat_test;

	LAB_Labyrinthe* labyrinthe = IHM_creerLabyrinthe("test/TU_labyrinthe1.txt");
	resultat_test = LAB_caseVoisine(*labyrinthe, 13, HAUT);
	CU_ASSERT_TRUE(resultat_test == 8);
}

void test_caseVoisine2(void)
{
	int resultat_test;

	LAB_Labyrinthe* labyrinthe = IHM_creerLabyrinthe("test/TU_labyrinthe1.txt");
	resultat_test = LAB_caseVoisine(*labyrinthe, 13, GAUCHE);
	CU_ASSERT_TRUE(resultat_test == 12);
}

void test_caseVoisine3(void)
{
	int resultat_test;

	LAB_Labyrinthe* labyrinthe = IHM_creerLabyrinthe("test/TU_labyrinthe1.txt");
	resultat_test = LAB_caseVoisine(*labyrinthe, 13, BAS);
	CU_ASSERT_TRUE(resultat_test == 0);
}

void test_caseVoisine4(void)
{
	int resultat_test;

	LAB_Labyrinthe* labyrinthe = IHM_creerLabyrinthe("test/TU_labyrinthe1.txt");
	resultat_test = LAB_caseVoisine(*labyrinthe, 13, DROITE);
	CU_ASSERT_TRUE(resultat_test == 0);
}

//test_obtenirDirection
void test_obtenirDirection1(void)
{
	LAB_Labyrinthe* labyrinthe = LAB_creerLabyrinthePlein(5, 6, GAUCHE, 20, DROITE);
	CU_ASSERT_TRUE(LAB_obtenirDirection(*labyrinthe, 1, 2) == DROITE);
}

void test_obtenirDirection2(void)
{  
	LAB_Labyrinthe* labyrinthe = LAB_creerLabyrinthePlein(5, 6, GAUCHE, 20, DROITE);
	CU_ASSERT_TRUE(LAB_obtenirDirection(*labyrinthe, 1, 6) == BAS);
}

void test_obtenirDirection3(void)
{
	LAB_Labyrinthe* labyrinthe = LAB_creerLabyrinthePlein(5, 6, GAUCHE, 20, DROITE);
	CU_ASSERT_TRUE(LAB_obtenirDirection(*labyrinthe, 6, 1) == HAUT);
}

void test_obtenirDirection4(void)
{
	LAB_Labyrinthe* labyrinthe = LAB_creerLabyrinthePlein(5, 6, GAUCHE, 20, DROITE);
	CU_ASSERT_TRUE(LAB_obtenirDirection(*labyrinthe, 2, 1) == GAUCHE);
}

void test_obtenirDirection5(void)
{  
	LAB_Labyrinthe* labyrinthe = LAB_creerLabyrinthePlein(5, 6, GAUCHE, 20, DROITE);
	CU_ASSERT_FALSE(LAB_obtenirDirection(*labyrinthe, 1, 2) == HAUT);
}

void test_obtenirDirection6(void)
{
	LAB_Labyrinthe* labyrinthe = LAB_creerLabyrinthePlein(5, 6, GAUCHE, 20, DROITE);
	CU_ASSERT_FALSE(LAB_obtenirDirection(*labyrinthe, 1, 2) == BAS);
}

void test_obtenirDirection7(void)
{
	LAB_Labyrinthe* labyrinthe = LAB_creerLabyrinthePlein(5, 6, GAUCHE, 20, DROITE);
	CU_ASSERT_FALSE(LAB_obtenirDirection(*labyrinthe, 1, 2) == GAUCHE);
}

void test_obtenirDirection8(void)
{  
	LAB_Labyrinthe* labyrinthe = LAB_creerLabyrinthePlein(5, 6, GAUCHE, 20, DROITE);
	CU_ASSERT_FALSE(LAB_obtenirDirection(*labyrinthe, 2, 1) == DROITE);
}

void test_estDansLabyrinthe1(void)
{
	LAB_Labyrinthe* labyrinthe = LAB_creerLabyrinthePlein(5, 6, GAUCHE, 20, DROITE);
	CU_ASSERT_TRUE(LAB_estDansLabyrinthe(*labyrinthe, 1))
}

void test_estDansLabyrinthe2(void)
{
	LAB_Labyrinthe* labyrinthe = LAB_creerLabyrinthePlein(5, 6, GAUCHE, 20, DROITE);
	CU_ASSERT_FALSE(LAB_estDansLabyrinthe(*labyrinthe, 26))
}

//---------------------------------------------------------------------------------------------------------------//

int main(int argc, char* *argv)
{
	CU_pSuite pSuiteBoiteBlanche = NULL;
	CU_pSuite pSuiteBoiteNoire = NULL;

	/* initialisation du registre de tests */
	if (CUE_SUCCESS != CU_initialize_registry())
    	return CU_get_error();

	/* ajout d'une suite de test */
	pSuiteBoiteBlanche = CU_add_suite("Tests (boite blanche)", init_suite_success, clean_suite_success);
	if(NULL == pSuiteBoiteBlanche)
	{
    	CU_cleanup_registry();
    	return CU_get_error();
	}

	pSuiteBoiteNoire = CU_add_suite("Tests (boite noire)", init_suite_success, clean_suite_success);
	if(NULL == pSuiteBoiteNoire)
	{
		CU_cleanup_registry();
    	return CU_get_error();
	}  

  /* Ajout des tests � la suite de tests boite noire */
  if((NULL == CU_add_test(pSuiteBoiteBlanche, "Numero de la case d'entree dans le sujet est 6", test_obtenirEntree))
      || (NULL == CU_add_test(pSuiteBoiteBlanche, "Numero de la case de sortie dans le sujet est 20", test_obtenirSortie))
      || (NULL == CU_add_test(pSuiteBoiteBlanche, "Position de la case d'entree dans le sujet est GAUCHE", test_obtenirPositionEntree))
      || (NULL == CU_add_test(pSuiteBoiteBlanche, "Position de la case de sortie dans le sujet est DROITE", test_obtenirPositionSortie))
      || (NULL == CU_add_test(pSuiteBoiteBlanche, "La taille du labyrinthe sur le sujet est de 5", test_obtenirTaille))
      || (NULL == CU_add_test(pSuiteBoiteBlanche, "Dans un labyrinthe de taille 5, les cases 2 et 3 sont accessibles APRES avoir cassé le mur", test_sontAccessibles1))
      || (NULL == CU_add_test(pSuiteBoiteBlanche, "Dans un labyrinthe de taille 5, les cases 2 et 3 sont non accessibles SANS avoir cassé le mur", test_sontAccessibles2))
      || (NULL == CU_add_test(pSuiteBoiteBlanche, "Dans un labyrinthe de taille 5, la case 2 est à DROITE de la case 1", test_obtenirDirection1))
      || (NULL == CU_add_test(pSuiteBoiteBlanche, "Dans un labyrinthe de taille 5, la case 6 est en BAS de la case 1", test_obtenirDirection2))
      || (NULL == CU_add_test(pSuiteBoiteBlanche, "Dans un labyrinthe de taille 5, la case 1 est en HAUT de la case 6", test_obtenirDirection3))
      || (NULL == CU_add_test(pSuiteBoiteBlanche, "Dans un labyrinthe de taille 5, la case 1 est à GAUCHE de la case 2", test_obtenirDirection4))
      || (NULL == CU_add_test(pSuiteBoiteBlanche, "Dans un labyrinthe de taille 5, la case 2 est PAS EN HAUT de la case 1", test_obtenirDirection5))
      || (NULL == CU_add_test(pSuiteBoiteBlanche, "Dans un labyrinthe de taille 5, la case 2 est PAS EN BAS de la case 1", test_obtenirDirection6))
      || (NULL == CU_add_test(pSuiteBoiteBlanche, "Dans un labyrinthe de taille 5, la case 2 est PAS À GAUCHE de la case 1", test_obtenirDirection7))
      || (NULL == CU_add_test(pSuiteBoiteBlanche, "Dans un labyrinthe de taille 5, la case 1 est PAS À DROITE de la case 2", test_obtenirDirection8))

      || (NULL == CU_add_test(pSuiteBoiteBlanche, "Dans un labyrinthe de taille 5, la case 1 est dans le labyrinthe", test_estDansLabyrinthe1))
      || (NULL == CU_add_test(pSuiteBoiteBlanche, "Dans un labyrinthe de taille 5, la case 26 n'est pas dans le labyrinthe", test_estDansLabyrinthe2))


      || (NULL == CU_add_test(pSuiteBoiteBlanche, "Dans le labyrinthe du sujet, la case Voisine ACCESSIBLE en HAUT de la case 13 est 8", test_caseVoisine1))
      || (NULL == CU_add_test(pSuiteBoiteBlanche, "Dans le labyrinthe du sujet, la case Voisine ACCESSIBLE à GAUCHE de la case 13 est 12", test_caseVoisine2))
      || (NULL == CU_add_test(pSuiteBoiteBlanche, "Dans le labyrinthe du sujet, la case Voisine ACCESSIBLE en BAS de la case 13 est 0 (non accessible)", test_caseVoisine3))
      || (NULL == CU_add_test(pSuiteBoiteBlanche, "Dans le labyrinthe du sujet, la case Voisine ACCESSIBLE à DROITE de la case 13 est 0 (non accessible)", test_caseVoisine4))
      )
    
    
//---------------------------------------------------------------------------------------------------------------//
    {
    	CU_cleanup_registry();
    	return CU_get_error();
    }

  	/* Lancement des tests */
	CU_basic_set_mode(CU_BRM_VERBOSE);
	CU_basic_run_tests();
	printf("\n");
	CU_basic_show_failures(CU_get_failure_list());
	printf("\n\n");

  	/* Nettoyage du registre */
  	CU_cleanup_registry();
	return CU_get_error();
}
