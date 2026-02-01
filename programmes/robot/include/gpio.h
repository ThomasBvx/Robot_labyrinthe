#ifndef __GPIO__
#define __GPIO__

// Moteur
#define GPIO_MOTEUR_EN1 18
#define GPIO_MOTEUR_EN2 19
#define GPIO_MOTEUR_IN1 23
#define GPIO_MOTEUR_IN2 22
#define GPIO_MOTEUR_IN3 26
#define GPIO_MOTEUR_IN4 16
// Suiveurs
#define GPIO_SUIVEUR_BD 6
#define GPIO_SUIVEUR_BG 5
#define GPIO_SUIVEUR_HG 21
#define GPIO_SUIVEUR_HD 20
// Buzzeur
#define GPIO_BUZZER 17
// Ultrason
#define GPIO_SON_TRIG  27
#define GPIO_SON_ECHO  24

void GPIO_configurerModeGpio();
int GPIO_initialiserGpio();

#endif