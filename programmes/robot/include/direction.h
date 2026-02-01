#ifndef __DIRECTION__
#define __DIRECTION__

/**
*\file direction.h
*\brief Implentation du TAD Direction pour la suivie des lignes sur le robot
*\date 26/11/24
 */

typedef enum {
    AVANT,
    GAUCHE,
    DROITE,
	DEVIER_GAUCHE,
	DEVIER_DROITE
} DIR_Direction;

#endif