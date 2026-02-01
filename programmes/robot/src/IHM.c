#include "IHM.h"

int IHM_initialiserLcd()
{
    pcf8574Setup(AF_BASE,0x27); //pcf8574 I2C address
    
    int handle = lcdInit(2, 16, 4, AF_RS, AF_E, AF_DB4, AF_DB5, AF_DB6, AF_DB7, 0, 0, 0, 0);
    
    if(handle < 0)
    {
        fprintf(stderr, "Erreur : initialisation du LCD\n");
        exit(EXIT_FAILURE);
    }
    
    for(int i = 0; i < 8; i++) {
		pinMode(AF_BASE+i,OUTPUT);
    	digitalWrite(AF_LED,1);
    	digitalWrite(AF_RW,0);
	}

    lcdClear(handle);
    lcdPosition(handle, 0, 0);
    return handle;
}

void IHM_afficherSurLcd(int handle, int x, int y, COM_Commande action)
{
	lcdClear(handle);
	lcdPosition(handle, x, y);
	switch(action)
	{
		case AV: 
			lcdPuts(handle, "Avancer |");
			lcdPosition(handle, 8,1);
			lcdPuts(handle, "\\/");
			break;
		case TD: 
			lcdPuts(handle, "Virage a droite <-");
			break;
		case TG: 
			lcdPuts(handle, "Virage a gauche ->");
			break;
		case STOP: 
			lcdPuts(handle, "Obstacle devant!");
			break;
		default: 
			lcdPuts(handle, "Action invalide");
			break;
	}
}

void IHM_signalBuzzer()
{
	digitalWrite(GPIO_BUZZER, HIGH);
	delay(300);
	digitalWrite(GPIO_BUZZER, LOW);
	delay(300);
}