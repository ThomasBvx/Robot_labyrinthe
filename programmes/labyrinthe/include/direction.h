#ifndef __DIRECTION__
#define __DIRECTION__

/**
*\file direction.h
*\brief Implentation du TAD Direction pour définir les orientations des cases du labyrinthe
*\date 26/11/24
 */


typedef enum {
    HAUT,
    BAS,
    GAUCHE,
    DROITE
} DIR_Direction;

DIR_Direction DIR_directionOpposee(DIR_Direction direction);

#endif