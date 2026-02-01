/**
 * \file labyrinthe.h
 * \brief Interface du TAD Labyrinthe
 * \date 26/11/24
 */

#ifndef __LABYRINTHE__
#define __LABYRINTHE__

#include <stdio.h>
#include <stdbool.h>
#include "direction.h"

/**
 * @brief Représente une case d'un labyrinthe.
 */
typedef struct {
    unsigned int numero; /**< Numéro unique de la case (commençant à 1). */
    unsigned int liens[4]; /**< Liens dans les directions [HAUT, BAS, GAUCHE, DROITE]. */
} LAB_Case;

/**
 * @brief Représente un labyrinthe.
 */
typedef struct {
    unsigned int taille; /**< Nombre de cases sur un côté du labyrinthe (le labyrinthe est carré). */
    unsigned int entree; /**< Numéro de la case d'entrée. */
    DIR_Direction directionEntree; /**< Direction de l'entrée du labyrinthe. */
    unsigned int sortie; /**< Numéro de la case de sortie. */
    DIR_Direction directionSortie; /**< Direction de la sortie du labyrinthe. */
    LAB_Case *cases; /**< Tableau dynamique des cases du labyrinthe. */
} LAB_Labyrinthe;

/**
 * @brief Crée un labyrinthe avec des murs pleins et des cases d'entrée et de sortie spécifiées.
 *
 * @param cote Taille d'un côté du labyrinthe (nombre de cases par côté, doit être > 0).
 * @param entree Numéro de la case d'entrée (doit être différent de `sortie`).
 * @param positionEntree Direction de l'entrée de la case d'entrée.
 * @param sortie Numéro de la case de sortie (doit être différent de `entree`).
 * @param positionSortie Direction de la sortie de la case de sortie.
 * @return Pointeur vers un objet `LAB_Labyrinthe` initialisé ou `NULL` en cas d'erreur.
 * @pre `entree` et `sortie` doivent être compris entre 1 et `cote * cote` et être différents.
 * @note L'utilisateur doit libérer la mémoire allouée avec @ref LAB_libererLabyrinthe.
 */
LAB_Labyrinthe *LAB_creerLabyrinthePlein(unsigned int cote, unsigned int entree, DIR_Direction positionEntree, unsigned int sortie, DIR_Direction positionSortie);

/**
 * @brief Supprime le mur entre deux cases adjacentes.
 *
 * @param lab Pointeur vers le labyrinthe.
 * @param case1 Numéro de la première case (valide dans le labyrinthe).
 * @param case2 Numéro de la deuxième case (valide dans le labyrinthe).
 * @pre Les deux cases doivent être valides et adjacentes.
 * @note La direction est déterminée automatiquement avec @ref LAB_obtenirDirection.
 */
void LAB_casserMur(LAB_Labyrinthe *lab, unsigned int case1, unsigned int case2);

/**
 * @brief Vérifie si une case appartient au labyrinthe.
 *
 * @param lab Labyrinthe à vérifier.
 * @param numeroCase Numéro de la case.
 * @return `true` si la case est dans le labyrinthe, `false` sinon.
 * @pre Le champ `taille` du labyrinthe doit être initialisé correctement.
 */
bool LAB_estDansLabyrinthe(LAB_Labyrinthe lab, unsigned int numeroCase);

/**
 * @brief Vérifie si deux cases sont accessibles directement.
 *
 * @param lab Labyrinthe à vérifier.
 * @param case1 Numéro de la première case.
 * @param case2 Numéro de la deuxième case.
 * @return `true` si les deux cases sont accessibles l'une depuis l'autre, `false` sinon.
 * @pre Les deux cases doivent être valides dans le labyrinthe.
 */
bool LAB_sontAccessibles(LAB_Labyrinthe lab, unsigned int case1, unsigned int case2);

/**
 * @brief Trouve le voisin d'une case dans une direction donnée.
 *
 * @param lab Labyrinthe contenant la case.
 * @param num_case Numéro de la case de départ.
 * @param direction Direction dans laquelle chercher le voisin.
 * @return Numéro de la case voisine ou -1 si aucune case voisine n'existe.
 * @pre `num_case` et `direction` doivent être valides.
 */
unsigned int LAB_caseVoisine(LAB_Labyrinthe lab, unsigned int num_case, DIR_Direction direction);

/**
 * @brief Récupère le numéro de la case d'entrée du labyrinthe.
 *
 * @param lab Labyrinthe.
 * @return Numéro de la case d'entrée.
 */
unsigned int LAB_obtenirEntree(LAB_Labyrinthe lab);

/**
 * @brief Récupère le numéro de la case de sortie du labyrinthe.
 *
 * @param lab Labyrinthe.
 * @return Numéro de la case de sortie.
 */
unsigned int LAB_obtenirSortie(LAB_Labyrinthe lab);

/**
 * @brief Récupère la taille d'un côté du labyrinthe.
 *
 * @param lab Labyrinthe.
 * @return Taille d'un côté du labyrinthe.
 */
unsigned int LAB_obtenirTaille(LAB_Labyrinthe lab);

/**
 * @brief Récupère la direction de l'entrée.
 *
 * @param lab Labyrinthe.
 * @return Direction de l'entrée.
 */
DIR_Direction LAB_obtenirPositionEntree(LAB_Labyrinthe lab);

/**
 * @brief Récupère la direction de la sortie.
 *
 * @param lab Labyrinthe.
 * @return Direction de la sortie.
 */
DIR_Direction LAB_obtenirPositionSortie(LAB_Labyrinthe lab);

/**
 * @brief Liste les directions accessibles depuis une case.
 *
 * @param lab Labyrinthe contenant la case.
 * @param num_case Numéro de la case.
 * @return Tableau dynamique des directions accessibles ou `NULL` si aucune.
 * @note L'utilisateur doit libérer le tableau retourné avec `free`.
 */
DIR_Direction *LAB_directionsPossibles(LAB_Labyrinthe lab, unsigned int num_case);

/**
 * @brief Trouve la direction reliant deux cases.
 *
 * @param lab Labyrinthe.
 * @param case1 Numéro de la case de départ.
 * @param case2 Numéro de la case d'arrivée.
 * @return Direction reliant les deux cases ou -1 si elles ne sont pas adjacentes.
 */
DIR_Direction LAB_obtenirDirection(LAB_Labyrinthe lab, unsigned int case1, unsigned int case2);

/**
 * @brief Libère la mémoire allouée pour un labyrinthe.
 *
 * @param lab Pointeur vers le labyrinthe.
 */
void LAB_libererLabyrinthe(LAB_Labyrinthe *lab);

/**
 * @brief Vérifie si une case est une intersection.
 *
 * @param lab Labyrinthe.
 * @param num_case Numéro de la case.
 * @param direction Direction pour vérifier l'intersection.
 * @return `true` si la case est une intersection, sinon `false`.
 * @note Utilise @ref LAB_directionsPossibles pour déterminer les directions possibles.
 */
bool LAB_estUneIntersection(LAB_Labyrinthe lab, unsigned int num_case, DIR_Direction direction);

#endif

