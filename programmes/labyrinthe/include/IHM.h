#ifndef __IHM__
#define __IHM__

#include "labyrinthe.h"
#include "listes.h"

/**
 * \file IHM.h
 * \brief Interface Homme-Machine pour l'algorithmique des labyrinthes.
 * \date 26/11/24
 * 
 * Ce fichier définit les fonctions permettant de gérer l'interface entre
 * l'utilisateur et l'algorithme de gestion de labyrinthes. Il inclut la création
 * et l'interprétation d'un labyrinthe à partir de fichiers texte, ainsi que des
 * fonctions pour afficher et manipuler les données associées.
 */

/**
 * @brief Crée un labyrinthe à partir d'un fichier texte.
 *
 * Cette fonction génère un labyrinthe en lisant ses dimensions, son entrée, sa sortie,
 * et les murs à casser à partir d'un fichier texte donné. Le fichier doit respecter
 * un format spécifique.
 *
 * @param nomFichier Nom ou chemin du fichier texte contenant la configuration
 *                   du labyrinthe.
 *
 * @return Un pointeur vers la structure dynamique du labyrinthe nouvellement créé,
 *         ou `NULL` si la création échoue (par exemple, en cas de fichier invalide
 *         ou d'erreur de lecture).
 *
 * @note L'utilisateur doit libérer la mémoire associée au labyrinthe retourné.
 */
LAB_Labyrinthe *IHM_creerLabyrinthe(char *nomFichier);

/**
 * @brief Extrait les informations de la taille, de l'entrée et de la sortie d'un labyrinthe depuis un fichier texte.
 *
 * Cette fonction lit un fichier texte pour récupérer :
 * - La taille du labyrinthe.
 * - La case et la direction de l'entrée.
 * - La case et la direction de la sortie.
 *
 * Le format du fichier attendu est le suivant :
 * - Première ligne : taille du labyrinthe (entier).
 * - Deuxième ligne : case d'entrée et direction (ex. : "10H" pour la case 10, direction HAUT).
 * - Troisième ligne : case de sortie et direction (ex. : "6B" pour la case 6, direction BAS).
 *
 * @param nomFichier Nom du fichier contenant les informations du labyrinthe.
 * @param cote Pointeur pour stocker la taille du labyrinthe.
 * @param entree Pointeur pour stocker le numéro de la case d'entrée.
 * @param positionPorteEntree Pointeur pour stocker la direction de l'entrée.
 * @param sortie Pointeur pour stocker le numéro de la case de sortie.
 * @param positionPorteSortie Pointeur pour stocker la direction de la sortie.
 *
 * @return Un code de retour indiquant le résultat de l'opération :
 *         - `-1` : erreur d'ouverture du fichier.
 *         - `0` : problème de lecture ou format incorrect.
 *         - `1` : succès de l'extraction.
 *
 * @pre `nomFichier` doit être un fichier existant dans le format attendu.
 *      Les pointeurs `cote`, `entree`, `positionPorteEntree`, `sortie`, et `positionPorteSortie` doivent être valides (non nuls).
 *
 * @warning Si le fichier est mal formaté, la fonction retourne `0` et affiche un message d'erreur.
 */
int IHM_extraireCoteEntreeSortieDeTxt(const char *nomFichier, int *cote, int *entree, DIR_Direction *positionPorteEntree, int *sortie, DIR_Direction *positionPorteSortie);

/**
 * @brief Extrait les liens entre les cases d'un labyrinthe depuis un fichier texte.
 *
 * Cette fonction analyse un fichier texte contenant la configuration d'un labyrinthe
 * et extrait les liens entre les cases sous forme de paires d'entiers séparés par un tiret (par exemple : "1-2").
 *
 * @param nomFichier Nom du fichier texte contenant les informations sur les liens.
 * @param nbEntiers Pointeur pour stocker le nombre total d'entiers extraits.
 *                  Cette valeur correspond au double du nombre de liens.
 *
 * @return Un tableau dynamique contenant les numéros des cases connectées par des liens,
 *         ou `NULL` en cas d'erreur. Les cases sont listées dans l'ordre d'apparition dans le fichier.
 *
 * @details La fonction :
 *          - Ignore les trois premières lignes du fichier (taille, entrée, sortie).
 *          - Lit les lignes restantes pour extraire les paires d'entiers représentant les liens.
 *          - Alloue dynamiquement un tableau pour stocker ces informations.
 *
 * @note L'utilisateur doit libérer la mémoire allouée pour le tableau retourné.
 */
int *IHM_extraireLiens(const char *nomFichier, int *nbEntiers);

/**
 * @brief Affiche un labyrinthe.
 *
 * @param lab Labyrinthe à afficher.
 */
void IHM_afficherLabyrinthe(LAB_Labyrinthe lab);

/**
 * @brief Affiche un tableau d'entiers.
 *
 * @param entiers Tableau d'entiers à afficher.
 * @param nbEntiers Nombre d'entiers dans le tableau.
 */
void IHM_afficherEntiers(int *entiers, int nbEntiers);

/**
 * @brief Écrit les commandes dans un flux de sortie.
 *
 * @param sortieStandard Flux de sortie où écrire les commandes.
 * @param cheminCommandes Liste des commandes à écrire.
 *
 * @return Un entier indiquant le succès ou l'échec de l'opération.
 */
int IHM_commandesEnSortie(FILE *sortieStandard, Liste cheminCommandes);

#endif

