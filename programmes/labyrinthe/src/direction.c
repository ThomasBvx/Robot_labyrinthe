#include"direction.h"

DIR_Direction DIR_directionOpposee(DIR_Direction direction)
{
	if(direction == HAUT)
		return BAS;
	else if(direction == BAS)
		return HAUT;
	else if(direction == GAUCHE)
		return DROITE;
	else if(direction == DROITE)
		return GAUCHE;
	return -1;
}