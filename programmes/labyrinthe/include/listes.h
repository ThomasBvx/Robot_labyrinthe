#ifndef __LISTES__
#define __LISTES__

#include<stdlib.h>
#include<stdbool.h>

/**
 * \file listes.h
 * \brief Implémentation de listes en C.
 * \author [Ton nom ou équipe]
 * \date 26/11/24
 */

/**
 * \struct Liste
 * \brief Structure représentant une liste dynamique d'entiers.
 */
typedef struct {
    int *elements;      /**< Pointeur vers le tableau d'entiers. */
    int nbElements;     /**< Nombre d'éléments dans la liste. */
} Liste;

/**
 * \struct ListeListe
 * \brief Structure représentant une liste de listes dynamiques.
 */
typedef struct {
    Liste *elements;    /**< Pointeur vers le tableau de listes. */
    int nbElements;     /**< Nombre de listes dans la structure. */
} ListeListe;

/**
 * \brief Initialise une liste vide.
 *
 * Alloue dynamiquement une nouvelle liste et initialise son nombre d'éléments à zéro.
 *
 * \return Un pointeur vers une liste vide nouvellement allouée.
 *
 * \note La liste retournée est allouée dynamiquement. L'utilisateur doit la libérer avec \ref LIS_libererListe.
 */
Liste *LIS_initListeVide();

/**
 * \brief Initialise une liste de listes vide.
 *
 * Alloue dynamiquement une nouvelle structure de liste de listes et initialise son nombre d'éléments à zéro.
 *
 * \return Un pointeur vers une liste de listes vide nouvellement allouée.
 *
 * \note La structure retournée est allouée dynamiquement. L'utilisateur doit la libérer avec \ref LIS_libererListeListe.
 */
ListeListe *LIS_initListeListeVide();

/**
 * \brief Obtient un élément d'une liste à un indice donné.
 *
 * Retourne l'élément de la liste situé à l'indice spécifié.
 *
 * \param l La liste à parcourir.
 * \param indice Indice de l'élément à récupérer (doit être compris entre 0 et nbElements - 1).
 * 
 * \return L'élément de la liste à l'indice spécifié.
 * \pre `indice` doit être un indice valide de la liste.
 */
int LIS_obtenirElementListe(Liste l, int indice);

/**
 * \brief Obtient la taille (nombre d'éléments) d'une liste.
 *
 * \param l La liste dont on souhaite obtenir la taille.
 * 
 * \return Le nombre d'éléments dans la liste.
 */
int LIS_obtenirTailleListe(Liste l);

/**
 * \brief Obtient un élément (liste) d'une liste de listes à un indice donné.
 *
 * Retourne un pointeur vers la liste située à l'indice spécifié dans la liste de listes.
 *
 * \param ll La liste de listes à parcourir.
 * \param indiceListe Indice de la liste à récupérer (doit être compris entre 0 et nbElements - 1).
 * 
 * \return Un pointeur vers la liste à l'indice spécifié.
 * \pre `indiceListe` doit être un indice valide de la liste de listes.
 */
Liste *LIS_obtenirElementListeListe(ListeListe ll, int indiceListe);

/**
 * \brief Obtient la taille (nombre d'éléments) d'une liste de listes.
 *
 * \param ll La liste de listes dont on souhaite obtenir la taille.
 * 
 * \return Le nombre de listes dans la liste de listes.
 */
int LIS_obtenirTailleListeListe(ListeListe ll);

/**
 * \brief Modifie l'élément d'une liste à un indice donné.
 *
 * \param l Un pointeur vers la liste à modifier.
 * \param indice Indice de l'élément à modifier (doit être compris entre 0 et nbElements - 1).
 * \param entier Nouvelle valeur à affecter à l'élément.
 */
void LIS_fixerElementListe(Liste *l, int indice, int entier);

/**
 * \brief Ajoute un élément à la fin d'une liste.
 *
 * \param l Un pointeur vers la liste où ajouter l'élément.
 * \param entier L'élément à ajouter.
 */
void LIS_ajouterElementListe(Liste *l, int entier);

/**
 * \brief Modifie l'élément d'une liste de listes à un indice donné.
 *
 * \param ll Un pointeur vers la liste de listes à modifier.
 * \param indice Indice de l'élément à modifier (doit être compris entre 0 et nbElements - 1).
 * \param liste La nouvelle liste à affecter à l'élément.
 */
void LIS_fixerElementListeListe(ListeListe *ll, int indice, Liste liste);

/**
 * \brief Ajoute une nouvelle liste à la fin d'une liste de listes.
 *
 * \param ll Un pointeur vers la liste de listes où ajouter la nouvelle liste.
 * \param liste La liste à ajouter.
 */
void LIS_ajouterElementListeListe(ListeListe *ll, Liste liste);

/**
 * \brief Vérifie si un élément est présent dans une liste.
 *
 * \param l La liste à parcourir.
 * \param element L'élément à rechercher.
 * 
 * \return `true` si l'élément est présent, sinon `false`.
 */
bool LIS_estPresent(Liste l, int element);

/**
 * \brief Inverse les éléments d'une liste.
 *
 * Crée une nouvelle liste contenant les éléments de la liste d'origine dans l'ordre inverse.
 *
 * \param l Un pointeur vers la liste à inverser.
 * 
 * \return Un pointeur vers la nouvelle liste inversée. La liste d'origine est libérée après l'opération.
 * \note La nouvelle liste retournée doit être libérée avec \ref LIS_libererListe.
 */
Liste *LIS_inverseListe(Liste *l);

/**
 * \brief Libère la mémoire allouée pour une liste.
 *
 * \param l Un pointeur vers la liste à libérer.
 */
void LIS_libererListe(Liste *l);

/**
 * \brief Libère la mémoire allouée pour une liste de listes.
 *
 * Libère la mémoire allouée pour chaque liste contenue dans la liste de listes, 
 * puis libère la liste de listes elle-même.
 *
 * \param ll Un pointeur vers la liste de listes à libérer.
 */
void LIS_libererListeListe(ListeListe *ll);

#endif

