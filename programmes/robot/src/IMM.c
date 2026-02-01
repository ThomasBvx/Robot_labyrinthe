#include "IMM.h"
#include "commande.h"

COM_Commande IMM_chaineEnCommande(char* commande) 
{
    if(strcmp(commande, "AV") == 0) {
        return AV;
    } else if(strcmp(commande, "TD") == 0) {
        return TD; 
    } else if(strcmp(commande, "TG") == 0) {
        return TG; 
    } else if(strcmp(commande, ".") == 0) {
        return STOP;
    } else {
        fprintf(stderr, "Erreur : Lecture de commande : %s\n", commande);
        return -1;
    }
}

void IMM_entreeEnCommandes(COM_Commande* commandes, unsigned int* nombreCommandes)
{
	char entreeCommande[64];
    COM_Commande commande;
	*nombreCommandes = 0;

	while(fgets(entreeCommande, sizeof(entreeCommande), stdin) != NULL) {
		entreeCommande[strcspn(entreeCommande, "\n")] = '\0';

        commande = IMM_chaineEnCommande(entreeCommande);
        if(commande != -1)
            commandes[*nombreCommandes] = commande;

		(*nombreCommandes)++;
	}
}
