#include <stdio.h>
#include <wiringPi.h>
#include "gpio.h"

void GPIO_configurerModeGpio()
{
    // Moteur
    pinMode(GPIO_MOTEUR_EN1, PWM_OUTPUT);
    pinMode(GPIO_MOTEUR_EN2, PWM_OUTPUT);
    pinMode(GPIO_MOTEUR_IN1, OUTPUT);
    pinMode(GPIO_MOTEUR_IN2, OUTPUT);
    pinMode(GPIO_MOTEUR_IN3, OUTPUT);
    pinMode(GPIO_MOTEUR_IN4, OUTPUT);
    pwmSetClock(96);

    // Suiveur
	pinMode(GPIO_SUIVEUR_HG, INPUT);
	pinMode(GPIO_SUIVEUR_HD, INPUT);
	pinMode(GPIO_SUIVEUR_BG, INPUT);
	pinMode(GPIO_SUIVEUR_BD, INPUT);

    // Ultra son
    pinMode(GPIO_BUZZER, OUTPUT);
}

int GPIO_initialiserGpio()
{
    return wiringPiSetupGpio();
}