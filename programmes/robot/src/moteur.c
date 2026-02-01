#include <wiringPi.h>
#include <assert.h>
#include "moteur.h"

void MOT_controllerMoteur(unsigned int vitesseG, unsigned int vitesseD)
{
    pwmWrite(GPIO_MOTEUR_EN1, vitesseG);
    pwmWrite(GPIO_MOTEUR_EN2, vitesseD);
}

void MOT_configurerDirection(DIR_Direction direction)
{
    assert(direction == AVANT || direction == DEVIER_GAUCHE || direction == DEVIER_DROITE
        || direction == GAUCHE || direction == DROITE);

    if(direction == AVANT || direction == DEVIER_GAUCHE || direction == DEVIER_DROITE) 
    {
        digitalWrite(GPIO_MOTEUR_IN1, LOW);
        digitalWrite(GPIO_MOTEUR_IN2, HIGH);
        digitalWrite(GPIO_MOTEUR_IN3, HIGH);
        digitalWrite(GPIO_MOTEUR_IN4, LOW);
    } 
    else if(direction == GAUCHE) 
    {
        digitalWrite(GPIO_MOTEUR_IN1, HIGH);
        digitalWrite(GPIO_MOTEUR_IN2, LOW);
        digitalWrite(GPIO_MOTEUR_IN3, HIGH);
        digitalWrite(GPIO_MOTEUR_IN4, LOW);
    } 
    else if(direction == DROITE) 
    {
        digitalWrite(GPIO_MOTEUR_IN1, LOW);
        digitalWrite(GPIO_MOTEUR_IN2, HIGH);
        digitalWrite(GPIO_MOTEUR_IN3, LOW);
        digitalWrite(GPIO_MOTEUR_IN4, HIGH);
    }
}

void MOT_avancerDirection(DIR_Direction direction)
{
    assert(direction == AVANT || direction == DEVIER_GAUCHE || direction == DEVIER_DROITE
        || direction == GAUCHE || direction == DROITE);

    switch(direction)
    {
        case DEVIER_GAUCHE:
            MOT_configurerDirection(DEVIER_GAUCHE);
            MOT_controllerMoteur(MOT_VITESSE_GAUCHE, MOT_VITESSE_DROITE + MOT_VITESSE_DEVIATION);
            break;
        case DEVIER_DROITE:
            MOT_configurerDirection(DEVIER_DROITE);
            MOT_controllerMoteur(MOT_VITESSE_GAUCHE + MOT_VITESSE_DEVIATION, MOT_VITESSE_DROITE);
            break;
        case GAUCHE:
            MOT_configurerDirection(GAUCHE);
            MOT_controllerMoteur(MOT_VITESSE_VIRAGE_GAUCHE, MOT_VITESSE_VIRAGE_GAUCHE);
            break;
        case DROITE:
            MOT_configurerDirection(DROITE);
            MOT_controllerMoteur(MOT_VITESSE_VIRAGE_DROITE, MOT_VITESSE_VIRAGE_DROITE);
            break;
        default:
            MOT_configurerDirection(AVANT);
            MOT_controllerMoteur(MOT_VITESSE_GAUCHE, MOT_VITESSE_DROITE);
            break;
    }
}
