#include <CUnit/Basic.h>
#include "direction.h"

// Test pour la fonction DIR_directionOpposee
void test_directionOpposee(void)
{
    // Test : HAUT -> BAS
    CU_ASSERT_EQUAL(DIR_directionOpposee(HAUT), BAS);

    // Test : BAS -> HAUT
    CU_ASSERT_EQUAL(DIR_directionOpposee(BAS), HAUT);

    // Test : GAUCHE -> DROITE
    CU_ASSERT_EQUAL(DIR_directionOpposee(GAUCHE), DROITE);

    // Test : DROITE -> GAUCHE
    CU_ASSERT_EQUAL(DIR_directionOpposee(DROITE), GAUCHE);

    // Test : Cas invalide, devrait retourner -1
    CU_ASSERT_EQUAL(DIR_directionOpposee(-1), -1);
}

// Ajout du test à la suite
int main()
{
    if(CU_initialize_registry() != CUE_SUCCESS)
	{
        return CU_get_error();
    }

    CU_pSuite suite = CU_add_suite("Test de DIR_directionOpposee", NULL, NULL);
    if(suite == NULL)
	{
        CU_cleanup_registry();
        return CU_get_error();
    }

    // Ajouter le test unitaire pour DIR_directionOpposee
    if(CU_add_test(suite, "Test de DIR_directionOpposee", test_directionOpposee) == NULL)
	{
        CU_cleanup_registry();
        return CU_get_error();
    }

    CU_basic_set_mode(CU_BRM_VERBOSE);
    CU_basic_run_tests();
    CU_cleanup_registry();
    return CU_get_error();
}