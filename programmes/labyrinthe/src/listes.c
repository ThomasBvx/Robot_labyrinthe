#include<stdlib.h>
#include<stdbool.h>
#include"listes.h"

Liste *LIS_initListeVide()
{
    Liste *l;

    l = (Liste*)malloc(sizeof(Liste));
    l->nbElements = 0;
    return l;
}

ListeListe *LIS_initListeListeVide()
{
    ListeListe *ll;

    ll = (ListeListe*)malloc(sizeof(ListeListe));
    ll->nbElements = 0;
    return ll;
}

int LIS_obtenirElementListe(Liste l, int indice)
{
    return l.elements[indice];
}

int LIS_obtenirTailleListe(Liste l)
{
    return l.nbElements;
}

Liste *LIS_obtenirElementListeListe(ListeListe ll, int indiceListe)
{
	return &(ll.elements[indiceListe]);
}

int LIS_obtenirTailleListeListe(ListeListe ll)
{
    return ll.nbElements;
}

void LIS_fixerElementListe(Liste *l, int indice, int entier)
{
    l->elements[indice] = entier;
}

void LIS_ajouterElementListe(Liste *l, int entier)
{
	if(l->nbElements == 0)
		l->elements = (int*)malloc(sizeof(int));
	else
    	l->elements = (int*)realloc(l->elements, l->nbElements * sizeof(int) + sizeof(int));
    l->elements[l->nbElements] = entier;
    l->nbElements++;
}

void LIS_fixerElementListeListe(ListeListe *ll, int indice, Liste liste)
{
    ll->elements[indice] = liste;
}

void LIS_ajouterElementListeListe(ListeListe *ll, Liste liste)
{
	if(ll->nbElements == 0)
		ll->elements = (Liste*)malloc(sizeof(Liste));
	else
    	ll->elements = (Liste*)realloc(ll->elements, ll->nbElements * sizeof(Liste) + sizeof(Liste));
    ll->elements[ll->nbElements] = liste;
    ll->nbElements++;
}

bool LIS_estPresent(Liste l, int element)
{
	int i;

	for(i = 0; i < l.nbElements; i++)
	{
		if(LIS_obtenirElementListe(l, i) == element)
			return true;
	}
	return false;
}

Liste *LIS_inverseListe(Liste *l)
{
	Liste *lInv;
	int i;

	lInv = LIS_initListeVide();
	for(i = LIS_obtenirTailleListe(*l) - 1; i >= 0; i--)
		LIS_ajouterElementListe(lInv, LIS_obtenirElementListe(*l, i));
	free(l);
	return lInv;
}

void LIS_libererListe(Liste *l)
{
	free(l->elements);
	free(l);
}

void LIS_libererListeListe(ListeListe *ll)
{
	int i;

	for(i = 0; i < ll->nbElements; i++)
		free((ll->elements[i]).elements);
	free(ll);
}