#include <stdio.h>
#include <CUnit/Basic.h>
#include "chemin.h"
#include "direction.h"
#include "labyrinthe.h"
#include "listes.h"

int init_suite_success(void) { return 0; }
int clean_suite_success(void) { return 0; }

void libererManuellementListe(Liste *liste) {
    if (liste) {
        if (liste->elements) {
            free(liste->elements);
        }
        free(liste);
    }
}

void libererManuellementListeListe(ListeListe *listeListe) {
    if (listeListe) {
        for (int i = 0; i < listeListe->nbElements; i++) {
            libererManuellementListe(&listeListe->elements[i]);
        }
        free(listeListe->elements);
        free(listeListe);
    }
}

void test_actualiserOrientationRobot(void) {
    DIR_Direction orientationRobot;
    orientationRobot = HAUT;
    CHE_actualiserOrientationRobot(&orientationRobot, TD);
    CU_ASSERT_EQUAL(orientationRobot, DROITE);
    orientationRobot = BAS;
    CHE_actualiserOrientationRobot(&orientationRobot, TG);
    CU_ASSERT_EQUAL(orientationRobot, DROITE);
    orientationRobot = HAUT;
    CHE_actualiserOrientationRobot(&orientationRobot, TG);
    CU_ASSERT_EQUAL(orientationRobot, GAUCHE);
    orientationRobot = BAS;
    CHE_actualiserOrientationRobot(&orientationRobot, TD);
    CU_ASSERT_EQUAL(orientationRobot, GAUCHE);
    orientationRobot = DROITE;
    CHE_actualiserOrientationRobot(&orientationRobot, TD);
    CU_ASSERT_EQUAL(orientationRobot, BAS);
    orientationRobot = GAUCHE;
    CHE_actualiserOrientationRobot(&orientationRobot, TG);
    CU_ASSERT_EQUAL(orientationRobot, BAS);
    orientationRobot = HAUT;
    CHE_actualiserOrientationRobot(&orientationRobot, AV);
    CU_ASSERT_EQUAL(orientationRobot, HAUT);
}

void test_directionsEnCommandes() {
    Liste *cheminDir = LIS_initListeVide();
    LIS_ajouterElementListe(cheminDir, HAUT);
    LIS_ajouterElementListe(cheminDir, DROITE);
    LIS_ajouterElementListe(cheminDir, BAS);
    Liste *commandes = CHE_directionsEnCommandes(*cheminDir);
    CU_ASSERT_PTR_NOT_NULL(commandes);
    CU_ASSERT_EQUAL(LIS_obtenirTailleListe(*commandes), 5);
    CU_ASSERT_EQUAL(LIS_obtenirElementListe(*commandes, 0), AV);
    CU_ASSERT_EQUAL(LIS_obtenirElementListe(*commandes, 1), TD);
    libererManuellementListe(cheminDir);
    libererManuellementListe(commandes);
}

void test_creerMapDistance() {
    int cote = 3;
    LAB_Labyrinthe *lab = LAB_creerLabyrinthePlein(cote, 1, HAUT, 9, BAS);
    CU_ASSERT_PTR_NOT_NULL_FATAL(lab);
    CU_ASSERT_PTR_NOT_NULL_FATAL(lab->cases);
    LAB_casserMur(lab, 1, 2);
    LAB_casserMur(lab, 2, 5);
    LAB_casserMur(lab, 5, 6);
    LAB_casserMur(lab, 6, 9);
    ListeListe *mapDistance = CHE_creerMapDistance(*lab);
    CU_ASSERT_PTR_NOT_NULL(mapDistance);
    int expectedDistances = 5;
    CU_ASSERT_EQUAL(LIS_obtenirTailleListeListe(*mapDistance), expectedDistances);
    Liste *firstDistance = LIS_obtenirElementListeListe(*mapDistance, 0);
    CU_ASSERT_PTR_NOT_NULL(firstDistance);
    CU_ASSERT_EQUAL(LIS_obtenirTailleListe(*firstDistance), 1);
    CU_ASSERT_EQUAL(LIS_obtenirElementListe(*firstDistance, 0), LAB_obtenirEntree(*lab));
    Liste *lastDistance = LIS_obtenirElementListeListe(*mapDistance, expectedDistances - 1);
    CU_ASSERT_PTR_NOT_NULL(lastDistance);
    CU_ASSERT_TRUE(LIS_estPresent(*lastDistance, LAB_obtenirSortie(*lab)));
    LAB_libererLabyrinthe(lab);
}

void test_afficherMapDistance(void) {
    int cote = 3;
    int tailleLaby = cote * cote;
    LAB_Labyrinthe *lab = LAB_creerLabyrinthePlein(cote, 1, HAUT, tailleLaby, BAS);
    CU_ASSERT_PTR_NOT_NULL_FATAL(lab);
    LAB_casserMur(lab, 1, 2);
    LAB_casserMur(lab, 2, 3);
    LAB_casserMur(lab, 2, 5);
    LAB_casserMur(lab, 5, 6);
    LAB_casserMur(lab, 6, 9);
    ListeListe *mapDistance = CHE_creerMapDistance(*lab);
    CU_ASSERT_PTR_NOT_NULL(mapDistance);
    if (mapDistance != NULL) {
        CHE_afficherMapDistance(*mapDistance);
        free(mapDistance->elements);
        free(mapDistance);
    }
    free(lab->cases);
    free(lab);
}

void test_reconstituerChemin(void) {
    int cote = 3;
    int tailleLaby = cote * cote;
    LAB_Labyrinthe *lab = LAB_creerLabyrinthePlein(cote, 1, HAUT, tailleLaby, BAS);
    CU_ASSERT_PTR_NOT_NULL_FATAL(lab);
    LAB_casserMur(lab, 1, 2);
    LAB_casserMur(lab, 2, 5);
    LAB_casserMur(lab, 5, 6);
    LAB_casserMur(lab, 6, tailleLaby);
    ListeListe *mapDistance = CHE_creerMapDistance(*lab);
    CU_ASSERT_PTR_NOT_NULL(mapDistance);
    if (mapDistance != NULL) {
        Liste *chemin = CHE_reconstituerChemin(*lab, *mapDistance);
        CU_ASSERT_PTR_NOT_NULL(chemin);
        CU_ASSERT_EQUAL(LIS_obtenirTailleListe(*chemin), 5);
        CU_ASSERT_EQUAL(LIS_obtenirElementListe(*chemin, 0), 1);
        CU_ASSERT_EQUAL(LIS_obtenirElementListe(*chemin, 4), tailleLaby);
        free(chemin->elements);
        free(chemin);
        free(mapDistance->elements);
        free(mapDistance);
    }
    free(lab->cases);
    free(lab);
}

void test_cheminEnDirections() {
    LAB_Labyrinthe *lab = LAB_creerLabyrinthePlein(3, 1, HAUT, 9, BAS);
    LAB_casserMur(lab, 1, 2);
    LAB_casserMur(lab, 2, 5);
    LAB_casserMur(lab, 5, 6);
    LAB_casserMur(lab, 6, 9);
    Liste *chemin = LIS_initListeVide();
    LIS_ajouterElementListe(chemin, 1);
    LIS_ajouterElementListe(chemin, 2);
    LIS_ajouterElementListe(chemin, 5);
    LIS_ajouterElementListe(chemin, 6);
    LIS_ajouterElementListe(chemin, 9);
    Liste *cheminDir = CHE_cheminEnDirections(*lab, *chemin);
    CU_ASSERT_PTR_NOT_NULL(cheminDir);
    CU_ASSERT_EQUAL(LIS_obtenirTailleListe(*cheminDir), 5);
    CU_ASSERT_EQUAL(LIS_obtenirElementListe(*cheminDir, 0), 1);
    CU_ASSERT_EQUAL(LIS_obtenirElementListe(*cheminDir, 1), DROITE);
    CU_ASSERT_EQUAL(LIS_obtenirElementListe(*cheminDir, 2), BAS);
    CU_ASSERT_EQUAL(LIS_obtenirElementListe(*cheminDir, 3), DROITE);
    CU_ASSERT_EQUAL(LIS_obtenirElementListe(*cheminDir, 4), BAS);
    libererManuellementListe(chemin);
    libererManuellementListe(cheminDir);
    LAB_libererLabyrinthe(lab);
}

int main() {
    CU_initialize_registry();
    CU_pSuite pSuite = CU_add_suite("Tests pour les fonctions du chemin", init_suite_success, clean_suite_success);
    if ((NULL == CU_add_test(pSuite, "Test actualiserOrientationRobot", test_actualiserOrientationRobot)) ||
        (NULL == CU_add_test(pSuite, "Test directionsEnCommandes", test_directionsEnCommandes)) ||
        (NULL == CU_add_test(pSuite, "Test creerMapDistance", test_creerMapDistance)) ||
        (NULL == CU_add_test(pSuite, "Test afficherMapDistance", test_afficherMapDistance)) ||
        (NULL == CU_add_test(pSuite, "Test cheminEnDirections", test_cheminEnDirections)) ||
        (NULL == CU_add_test(pSuite, "Test reconstituerChemin", test_reconstituerChemin))) {
        CU_cleanup_registry();
        return CU_get_error();
    }
    CU_basic_set_mode(CU_BRM_VERBOSE);
    CU_basic_run_tests();
    CU_cleanup_registry();
    return CU_get_error();
}
