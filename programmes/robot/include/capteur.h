#ifndef __CAPTEUR__
#define __CAPTEUR__

#include <stdbool.h>
#include "gpio.h"

#define CAP_VITESSE_SON 0.0343 // en m/us
#define CAP_DISTANCE_LIMITE 10

bool CAP_detecterLigne(unsigned int GPIO_suiveurLigne);
int CAP_evaluerDistance();

#endif