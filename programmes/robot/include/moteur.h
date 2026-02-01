#ifndef __MOTEUR__
#define __MOTEUR__

#define MOT_VITESSE_GAUCHE 800//405
#define MOT_VITESSE_DROITE 823//425
#define MOT_VITESSE_VIRAGE_GAUCHE 550//460
#define MOT_VITESSE_VIRAGE_DROITE 573
#define MOT_VITESSE_DEVIATION 100
#define MOT_VITESSE_AJUSTEMENT 15

#include "gpio.h"
#include "direction.h"

void MOT_controllerMoteur(unsigned int vitesseG, unsigned int vitesseD);
void MOT_configurerDirection(DIR_Direction direction);
void MOT_avancerDirection(DIR_Direction direction);

#endif
