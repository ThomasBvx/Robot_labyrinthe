#include <pthread.h>
#include "gpio.h"
#include "IHM.h"
#include "IMM.h"
#include "commande.h"
#include "capteur.h"
#include "moteur.h"
#include "robot.h"
#include "mutex.h"

int main(int argc, char** argv)
{
    if(GPIO_initialiserGpio() == -1)
    {
        printf("Erreur initialisation GPIO\n");
        return -1;
    } 

    GPIO_configurerModeGpio();

    pthread_t threadFreinageDurgence;

    if(pthread_create(&threadFreinageDurgence, NULL, ROB_freinageDurgence, NULL) != 0) 
    {
        fprintf(stderr, "Erreur lors de la création du thread du freinageDurgence\n");
        return -1;
    }

    LCD_HANDLE handleLcd = IHM_initialiserLcd();

	COM_Commande commandes[64];
	unsigned int nombreCommandes = 0;

	IMM_entreeEnCommandes(commandes, &nombreCommandes);
 
    ROB_sortirDuLabyrinthe(commandes, nombreCommandes, handleLcd);

    pthread_cancel(threadFreinageDurgence);
    pthread_join(threadFreinageDurgence, NULL);

    pthread_mutex_destroy(&MUT_controleMoteurs);
    
    return 0;
}
