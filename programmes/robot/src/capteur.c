#include <wiringPi.h>
#include "capteur.h"

bool CAP_detecterLigne(unsigned int GPIO_suiveurLigne)
{
	return digitalRead(GPIO_suiveurLigne);
}

int CAP_evaluerDistance()
{
	unsigned long duree;
    float distance;

    digitalWrite(GPIO_SON_TRIG, LOW);
    delay(2);

    digitalWrite(GPIO_SON_TRIG, HIGH);
    delayMicroseconds(10);
    digitalWrite(GPIO_SON_TRIG, LOW);

    while(digitalRead(GPIO_SON_ECHO) == LOW)
    {

    };
    unsigned long debut = micros();  

    while(digitalRead(GPIO_SON_ECHO) == HIGH)
    {

    };
    unsigned long fin = micros();  

    duree = fin - debut;

    distance = duree * CAP_VITESSE_SON / 2;

    return distance;
}