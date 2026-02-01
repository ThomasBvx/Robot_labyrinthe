#include <stdbool.h>
#include "moteur.h"
#include "robot.h"
#include "mutex.h"

void *ROB_freinageDurgence(void *arg)
{
    bool moteurEstArrete = false;
    
    while(true)
    {
        if(CAP_evaluerDistance() < CAP_DISTANCE_LIMITE)
        {
            pthread_mutex_lock(&MUT_controleMoteurs);

                if(!moteurEstArrete)
                {
                    MOT_controllerMoteur(0, 0);
                    moteurEstArrete = true;
                }
                
            printf("dis lim\n");
            
            IHM_signalBuzzer();

            pthread_mutex_unlock(&MUT_controleMoteurs);
        }
        else
        {
            moteurEstArrete = false;
        }
    }
}

void ROB_suivreLigne()
{
    if(CAP_detecterLigne(GPIO_SUIVEUR_HD)) 
    {
        MOT_avancerDirection(DEVIER_DROITE);
    } 
    else if(CAP_detecterLigne(GPIO_SUIVEUR_HG)) 
    {
        MOT_avancerDirection(DEVIER_GAUCHE);
    } 
    else 
    {
        MOT_avancerDirection(AVANT);
    }
}

void ROB_sortirDuLabyrinthe(COM_Commande *commandes, unsigned int nombreCommandes, LCD_HANDLE LCD_handle)
{
    int cmd = 0;
    int lastCmd = -1;
    unsigned int temps = millis();
    unsigned int dernierTempsB = temps;
    unsigned int delai = 300;
    
    while(cmd < nombreCommandes) {
        COM_Commande commande = commandes[cmd];
	
	    if(lastCmd != cmd) {
	        IHM_afficherSurLcd(LCD_handle, 0, 0, commande);
	        lastCmd = cmd;
	    }
	    temps = millis();

        switch(commande) 
        {
            case AV:
                ROB_suivreLigne();

	            if(CAP_detecterLigne(GPIO_SUIVEUR_BG) && (temps - dernierTempsB) > delai) 
                {
                    lastCmd = cmd;
		            cmd++;
	                dernierTempsB = temps;
                }
                if(CAP_detecterLigne(GPIO_SUIVEUR_BD) && (temps - dernierTempsB) > delai) 
                {
                    lastCmd = cmd;
		            cmd++;
                    dernierTempsB = temps;
                }
                break;
            case TG:
                MOT_avancerDirection(GAUCHE);
                if(CAP_detecterLigne(GPIO_SUIVEUR_HG)) 
                {
		            lastCmd = cmd;
		            cmd++;
	            }
                break;
	        case TD:
                MOT_avancerDirection(DROITE);
                if (CAP_detecterLigne(GPIO_SUIVEUR_HD)) 
                {
		            lastCmd = cmd;
		            cmd++;
	            }
                break;
    	    case STOP:
	            cmd = nombreCommandes;
	            break;	    
	        default:
                fprintf(stderr, "Erreur : direction invalide:%d\n", commande);
                cmd++;
	            break;
        }
    }

    MOT_controllerMoteur(0, 0);
}