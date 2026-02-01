#ifndef __ROBOT__
#define __ROBOT__

#include "moteur.h"
#include "commande.h"
#include "capteur.h"
#include "IHM.h"

void *ROB_freinageDurgence(void *arg);
void ROB_suivreLigne();
void ROB_sortirDuLabyrinthe(COM_Commande *commandes, unsigned int nombreCommandes, LCD_HANDLE LCD_handle);

#endif