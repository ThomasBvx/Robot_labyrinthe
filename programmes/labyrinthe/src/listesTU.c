#include <stdio.h>
#include <CUnit/Basic.h>
#include<stdlib.h>
#include<stdbool.h>
#include "listes.h"


// Initialisation et nettoyage de la suite
int init_suite_success(void)
{
	return 0;

}
int clean_suite_success(void)
{
	return 0;
}

// Tests unitaires
void test_initListeVide(void)
{
	Liste *l = LIS_initListeVide();
    CU_ASSERT_PTR_NOT_NULL(l);
    if(l != NULL)
	{
        CU_ASSERT_EQUAL(l->nbElements, 0);
        free(l);
    }
}

void test_initListeListeVide(void)
{
    ListeListe *ll = LIS_initListeListeVide();
    CU_ASSERT_PTR_NOT_NULL(ll);
    if (ll != NULL)
	{
        CU_ASSERT_EQUAL(ll->nbElements, 0);
        free(ll);
    }
}

void test_obtenirElementListe(void)
{
    Liste *l = LIS_initListeVide();
    CU_ASSERT_PTR_NOT_NULL(l);
    if(l != NULL)
	{
        LIS_ajouterElementListe(l, 42);
        CU_ASSERT_EQUAL(LIS_obtenirElementListe(*l, 0), 42);
        free(l->elements);
        free(l);
    }
}

void test_obtenirTailleListe(void)
{
    Liste *l = LIS_initListeVide();
    CU_ASSERT_PTR_NOT_NULL(l);
    if(l != NULL)
	{
        CU_ASSERT_EQUAL(LIS_obtenirTailleListe(*l), 0);
        LIS_ajouterElementListe(l, 5);
        CU_ASSERT_EQUAL(LIS_obtenirTailleListe(*l), 1);
        free(l->elements);
        free(l);
    }
}

void test_obtenirElementListeListe(void)
{
    ListeListe *ll = LIS_initListeListeVide();
    CU_ASSERT_PTR_NOT_NULL(ll);
    if(ll != NULL)
	{
        Liste *l = LIS_initListeVide();
        CU_ASSERT_PTR_NOT_NULL(l);
        if (l != NULL)
		{
            LIS_ajouterElementListe(l, 99);
            LIS_ajouterElementListeListe(ll, *l);
            CU_ASSERT_EQUAL(LIS_obtenirElementListeListe(*ll, 0)->nbElements, 1);
            CU_ASSERT_EQUAL(LIS_obtenirElementListeListe(*ll, 0)->elements[0], 99);
            free(l->elements);
            free(l);
        }
        free(ll->elements);
        free(ll);
    }
}

void test_obtenirTailleListeListe()
{
    ListeListe *ll = LIS_initListeListeVide();
    
    // Vérifiez que la taille initiale est correcte
    CU_ASSERT_EQUAL(LIS_obtenirTailleListeListe(*ll), 0);
    
    // Ajoutez une liste pour tester
    Liste *l = LIS_initListeVide();
    LIS_ajouterElementListeListe(ll, *l);

    // Vérifiez que la taille est mise à jour
    CU_ASSERT_EQUAL(LIS_obtenirTailleListeListe(*ll), 1);
    
    // Libérez les structures
    free(ll);
    free(l);
}

void test_fixerElementListe(void)
{
    Liste *l = LIS_initListeVide();
    CU_ASSERT_PTR_NOT_NULL(l);
    if(l != NULL)
	{
        LIS_ajouterElementListe(l, 0); // Initialiser un élément
        LIS_fixerElementListe(l, 0, 100);
        CU_ASSERT_EQUAL(LIS_obtenirElementListe(*l, 0), 100);
        free(l->elements);
        free(l);
    }
}

void test_ajouterElementListe(void)
{
    Liste *l = LIS_initListeVide();
    CU_ASSERT_PTR_NOT_NULL(l);
    if(l != NULL)
	{
        LIS_ajouterElementListe(l, 10);
        CU_ASSERT_EQUAL(LIS_obtenirTailleListe(*l), 1);
        CU_ASSERT_EQUAL(LIS_obtenirElementListe(*l, 0), 10);
        free(l->elements);
        free(l);
    }
}

void test_ajouterElementListeListe(void)
{
    ListeListe *ll = LIS_initListeListeVide();
    CU_ASSERT_PTR_NOT_NULL(ll);
    if (ll != NULL)
	{
        Liste *l = LIS_initListeVide();
        CU_ASSERT_PTR_NOT_NULL(l);
        if(l != NULL)
		{
            LIS_ajouterElementListe(l, 5);
            LIS_ajouterElementListeListe(ll, *l);
            CU_ASSERT_EQUAL(LIS_obtenirTailleListeListe(*ll), 1);
            CU_ASSERT_EQUAL(LIS_obtenirTailleListe(*LIS_obtenirElementListeListe(*ll, 0)), 1);
            CU_ASSERT_EQUAL(LIS_obtenirElementListe(*LIS_obtenirElementListeListe(*ll, 0), 0), 5);
            free(l->elements);
            free(l);
        }
        free(ll->elements);
        free(ll);
    }
}

void test_inverseListe()
{
    // Initialisation de la liste
    Liste *l = LIS_initListeVide();
    CU_ASSERT_PTR_NOT_NULL_FATAL(l);

    // Ajouter des éléments à la liste
    LIS_ajouterElementListe(l, 10);
    LIS_ajouterElementListe(l, 20);
    LIS_ajouterElementListe(l, 30);

    // Inverser la liste (l est libérée dans cette fonction)
    Liste *lInversee = LIS_inverseListe(l);
    CU_ASSERT_PTR_NOT_NULL_FATAL(lInversee);

    // Vérifier la taille de la liste inversée
    CU_ASSERT_EQUAL(LIS_obtenirTailleListe(*lInversee), 3);

    // Vérifier les éléments dans l'ordre inversé
    CU_ASSERT_EQUAL(LIS_obtenirElementListe(*lInversee, 0), 30);
    CU_ASSERT_EQUAL(LIS_obtenirElementListe(*lInversee, 1), 20);
    CU_ASSERT_EQUAL(LIS_obtenirElementListe(*lInversee, 2), 10);

    // Libérer la mémoire de la liste inversée
    free(lInversee->elements);
    free(lInversee);
}

void test_estPresent(void)
{
    Liste *l = LIS_initListeVide();
    CU_ASSERT_PTR_NOT_NULL(l);
    if(l != NULL)
	{
        LIS_ajouterElementListe(l, 5);
        LIS_ajouterElementListe(l, 10);
        CU_ASSERT_TRUE(LIS_estPresent(*l, 5));
        CU_ASSERT_FALSE(LIS_estPresent(*l, 15));
        free(l->elements);
        free(l);
    }
}

// Main des tests
int main()
{
    CU_pSuite pSuite = NULL;

    if(CUE_SUCCESS != CU_initialize_registry())
        return CU_get_error();

    pSuite = CU_add_suite("Tests pour Listes et ListeListe", init_suite_success, clean_suite_success);
    if(NULL == pSuite)
	{
        CU_cleanup_registry();
        return CU_get_error();
    }

    // Ajouter les tests
    if ((NULL == CU_add_test(pSuite, "Test initialisation Liste vide", test_initListeVide)) ||
        (NULL == CU_add_test(pSuite, "Test initialisation ListeListe vide", test_initListeListeVide)) ||
        (NULL == CU_add_test(pSuite, "Test obtenir élément Liste", test_obtenirElementListe)) ||
        (NULL == CU_add_test(pSuite, "Test obtenir taille Liste", test_obtenirTailleListe)) ||
        (NULL == CU_add_test(pSuite, "Test obtenir élément ListeListe", test_obtenirElementListeListe)) ||
        (NULL == CU_add_test(pSuite, "Test obtenir taille ListeListe", test_obtenirTailleListeListe)) ||
        (NULL == CU_add_test(pSuite, "Test fixer élément Liste", test_fixerElementListe)) ||
        (NULL == CU_add_test(pSuite, "Test ajouter élément Liste", test_ajouterElementListe)) ||
        (NULL == CU_add_test(pSuite, "Test ajouter élément ListeListe", test_ajouterElementListeListe)) ||
        (NULL == CU_add_test(pSuite, "Test inverser Liste", test_inverseListe)) ||
        (NULL == CU_add_test(pSuite, "Test est présent dans Liste", test_estPresent))) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    CU_basic_set_mode(CU_BRM_VERBOSE);
    CU_basic_run_tests();
    CU_cleanup_registry();
    return CU_get_error();
}