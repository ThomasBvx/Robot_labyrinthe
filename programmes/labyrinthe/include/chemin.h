#ifndef __CHEMIN__
#define __CHEMIN__

#include "labyrinthe.h"
#include "listes.h"
#include "direction.h"
#include "commande.h"

/**
 * \file chemin.h
 * \brief Algorithmes de parcours du labyrinthe et de résolution
 * \date 26/11/24
 */

/**
 * @brief Met à jour l'orientation du robot en fonction d'une commande donnée.
 *
 * Cette fonction ajuste l'orientation actuelle du robot en fonction de la commande reçue.
 * Si la commande n'est pas `AV` (Avancer), l'orientation du robot est modifiée pour tourner
 * à droite (TD), à gauche (TG) ou reste inchangée.
 *
 * @param orientationRobot Pointeur vers la direction actuelle du robot. Ce paramètre est
 * modifié pour refléter la nouvelle orientation.
 * @param commande La commande à exécuter pour changer l'orientation du robot.
 *                 Les valeurs possibles sont :
 *                 - `AV` : Avancer (n'affecte pas l'orientation).
 *                 - `TD` : Tourner à droite.
 *                 - `TG` : Tourner à gauche.
 *
 * @note Les directions possibles pour `orientationRobot` sont :
 *       - `HAUT` : Le robot est orienté vers le haut.
 *       - `BAS` : Le robot est orienté vers le bas.
 *       - `DROITE` : Le robot est orienté vers la droite.
 *       - `GAUCHE` : Le robot est orienté vers la gauche.
 */
void CHE_actualiserOrientationRobot(DIR_Direction *orientationRobot, COM_Commande commande);

/**
 * @brief Convertit une liste de directions en une liste de commandes pour un robot.
 *
 * Cette fonction prend une liste de directions représentant un chemin dans le labyrinthe et
 * génère une liste de commandes que le robot peut exécuter pour suivre ce chemin. L'orientation
 * du robot est mise à jour au fur et à mesure selon les commandes générées.
 *
 * @param cheminDir Liste de directions représentant le chemin à suivre. Chaque élément doit
 *                  correspondre à une valeur valide de `DIR_Direction`.
 * 
 * @return Pointeur vers une nouvelle liste contenant les commandes générées. Les commandes
 *         incluent `AV` (Avancer), `TD` (Tourner à droite) et `TG` (Tourner à gauche).
 *
 * @note La liste retournée est allouée dynamiquement et doit être libérée après utilisation.
 */
Liste *CHE_directionsEnCommandes(Liste cheminDir);

/**
 * @brief Crée une carte des distances dans un labyrinthe à partir de l'entrée jusqu'à la sortie.
 *
 * Cette fonction génère une structure de données représentant les distances (en nombre de pas)
 * depuis l'entrée du labyrinthe jusqu'à toutes les cases atteignables. La carte s'arrête à la sortie.
 * Par exemple, la liste d'indice 0 contient uniquement la case d'entrée.
 *
 * @param lab Pointeur vers le labyrinthe à analyser.
 * 
 * @return Pointeur vers une liste de listes, où chaque liste représente les cases accessibles
 *         à une distance donnée de l'entrée.
 *
 * @note La structure retournée est allouée dynamiquement et doit être libérée après utilisation.
 */
ListeListe *CHE_creerMapDistance(LAB_Labyrinthe lab);

/**
 * @brief Affiche une carte des distances dans un format lisible.
 *
 * Cette fonction permet de visualiser une carte des distances générée par `CHE_creerMapDistance`.
 *
 * @param mapDistance Carte des distances à afficher.
 */
void CHE_afficherMapDistance(ListeListe mapDistance);

/**
 * @brief Reconstitue le chemin optimal dans un labyrinthe de la sortie vers l'entrée.
 *
 * Utilise une carte des distances pour déterminer le chemin le plus court depuis la sortie
 * du labyrinthe jusqu'à l'entrée, en suivant les distances décroissantes.
 *
 * @param lab Pointeur vers le labyrinthe à analyser.
 * @param mapDistance Carte des distances générée par la fonction `CHE_creerMapDistance`.
 * 
 * @return Pointeur vers une liste représentant le chemin optimal de l'entrée à la sortie.
 *
 * @note La liste retournée est allouée dynamiquement et doit être libérée après utilisation.
 */
Liste *CHE_reconstituerChemin(LAB_Labyrinthe lab, ListeListe mapDistance);

/**
 * @brief Convertit un chemin en une liste de directions correspondant aux déplacements dans le labyrinthe.
 *
 * À partir d'une liste de cases représentant un chemin dans le labyrinthe, cette fonction génère
 * une liste de directions nécessaires pour suivre ce chemin. Les directions tiennent compte des
 * intersections et des changements de direction.
 *
 * @param lab Pointeur vers le labyrinthe utilisé pour déterminer les directions.
 * @param chemin Liste de cases représentant le chemin dans le labyrinthe.
 * 
 * @return Pointeur vers une liste de directions correspondant au chemin donné.
 *
 * @note La liste retournée est allouée dynamiquement et doit être libérée après utilisation.
 */
Liste *CHE_cheminEnDirections(LAB_Labyrinthe lab, Liste chemin);

#endif
