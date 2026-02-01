#ifndef __IMM__
#define __IMM__

#include <stdio.h>
#include <string.h>
#include "commande.h"

COM_Commande IMM_chaineEnCommande(char* commande);
void IMM_entreeEnCommandes(COM_Commande* commandes, unsigned int* nombreCommandes);

#endif