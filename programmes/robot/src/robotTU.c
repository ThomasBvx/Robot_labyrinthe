// #include <stdio.h>
// //#include <CUnit/Basic.h>
// #include <string.h>
// #include <stdbool.h>
// //#include "robot.h"
// //#include "robot.c"

// #define EPSILON 0.0001


// //un exemple de structure de test unitaire

// int float_egaux(float a, float b, float epsilon) {
//     return fabs(a - b) < epsilon;
// }

// int init_suite_success(void) { 
//   return 0; 
// }

// int clean_suite_success(void) { 
//   return 0; 
// }

// void test_estChifre1(void){
//   CU_ASSERT_TRUE(CALC_estUnChiffre('1'));
// }

// void test_estChiffre2(void){
//   CU_ASSERT_FALSE(CALC_estUnChiffre('a'));
// }

// void test_reconnaitreParentheseOuvrante1(void){
//   unsigned int prochainDebut;
//   bool syntaxiquementOK;
//   CALC_reconnaitreParentheseOuvrante("(",0,&prochainDebut,&syntaxiquementOK);
//   CU_ASSERT_TRUE(prochainDebut == 1);
//   CU_ASSERT_TRUE(syntaxiquementOK);  

// }


// int main(int argc, char* *argv){
//  // CU_pSuite pSuiteBoiteBlanche = NULL;
//  // CU_pSuite pSuiteBoiteNoire = NULL;

//   /* initialisation du registre de tests */
//   //if (CUE_SUCCESS != CU_initialize_registry())
//     return CU_get_error();

//   /* ajout d'une suite de test */

//   //pSuiteBoiteNoire = CU_add_suite("Tests (boite noire)", init_suite_success, clean_suite_success);
//   if (NULL == pSuiteBoiteNoire) {
//     CU_cleanup_registry();
//     return CU_get_error();
//   }  

//   /* Ajout des tests  la suite de tests boite noire */
//   if ((NULL == CU_add_test(pSuiteBoiteBlanche, "'1' est un chiffre", test_estChifre1))
//       || (NULL == CU_add_test(pSuiteBoiteBlanche, "'a' n'est pas un chiffre", test_estChiffre2))
//       || (NULL == CU_add_test(pSuiteBoiteBlanche, "'(' est une parenthese ouvrante", test_reconnaitreParentheseOuvrante1))
      
//   ){
//       CU_cleanup_registry();
//       return CU_get_error();
//     }

//   /* Lancement des tests */
//  // CU_basic_set_mode(CU_BRM_VERBOSE);
//  // CU_basic_run_tests();
//   printf("\n");
//   CU_basic_show_failures(CU_get_failure_list());
//   printf("\n\n");

//   /* Nettoyage du registre */
//   CU_cleanup_registry();
//   return CU_get_error();
// }
