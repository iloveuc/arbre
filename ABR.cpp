#include <cstdlib>
#include <iostream>
#include <unistd.h>
#include <string>
#include "ABR.h"

using namespace std;

//------------------------------------------------------
// Inserer un noeud z dans l'arbre A
//------------------------------------------------------

noeud* ABR::inserer(int k)
{
  noeud* rac = this->racine;
	noeud* inserer = NULL;
	while(rac != NULL){
		inserer = rac;
		if(k < rac->val){
			rac = rac->filsG;
		}
		else{
			rac = rac->filsD;
		}
	}
	noeud* z = new noeud(k);
	if(inserer == NULL){
		this->racine = z;
	}
	else if(z->val < inserer->val){
		inserer->filsG = z;
		z->pere = inserer;
	}
	else{
		inserer->filsD = z;
		z->pere = inserer;
	}
	//cout << "inserer: " << inserer << endl;
	//cout << "z->pere: " << z->pere << endl;
	return z;
}


//------------------------------------------------------
// Parcours infixe
//------------------------------------------------------

void ABR::parcoursInfixe(noeud* x)
{
  if(x->filsG != NULL){
		parcoursInfixe(x->filsG);
	}
	cout << x->val << endl;
	if(x->filsD != NULL){
		parcoursInfixe(x->filsD);
	}
}

//------------------------------------------------------
// Noeud de valeur minimale dans l'arbre
//------------------------------------------------------

noeud* ABR::minimum(noeud* x)
{
  if(x->filsG != NULL){
		x = minimum(x->filsG);
	}
	return x;
}

//------------------------------------------------------
// Recherche d'un noeud de valeur k
//------------------------------------------------------

noeud* ABR::rechercher(int k)
{
	noeud* rac = this->racine;
	while(rac != NULL){
		if(rac->val == k){
			return rac;
		}
		else if(k < rac->val){
			rac = rac->filsG;
		}
		else{
			rac = rac->filsD;
		}
	}
	return NULL;
}

//------------------------------------------------------
// Recherche du successeur du noeud x
//------------------------------------------------------

noeud* ABR::successeur(noeud *x)
{
  if(x->filsD != NULL){
		return this->minimum(x->filsD);
	}
	noeud* p = x->pere;
	//cout<<p<<endl;
	//cout<< x << endl; 
	//cout<< x->pere << endl;
	while((p != NULL) && (x == p->filsD)){
		//cout << "while" << endl;
		x = p;
		p = p->pere;
	}
	return p;
}

//------------------------------------------------------
// Suppression d'un noeud
//------------------------------------------------------

/*void ArbreBinaire::remplacer(noeud* x, noeud* z){
    noeud* p = x->pere;
    x->pere = NULL;
    if (!p) racine = z;
    else if (x == p->filsG) p->filsG = z;
    else p->filsD = z;
    if (z) z->pere = p;
}*/

void ABR::supprimer(noeud* z){
  if(z->filsG == NULL){
		remplacer(z, z->filsD);
	}
	else if(z->filsD == NULL){
		remplacer(z, z->filsG);
	}
	else{
		noeud* p = successeur(z);
		remplacer(p, p->filsD);
		p->filsD = z->filsD; 
		z->filsD = NULL;
		p->filsG = z->filsG; 
		z->filsG = NULL;
		if(p->filsD != NULL){
			p->filsD->pere = p;
		}
		if(p->filsG != NULL){
			p->filsG->pere = p;
		}
		remplacer(z, p);
	}
}


//------------------------------------------------------
// Rotations
//------------------------------------------------------

void ABR::rotationGauche(noeud* z){
  //noeud* p = z->filsD;
	noeud* parent = z->pere;
	noeud* p = z->filsD;
	z->filsD = p->filsG;
	if(p->filsG != NULL){
		p->filsG->pere = z;
	}
	p->filsG = z;
	z->pere = p;
	p->pere =  parent;
	if(parent != NULL){
		if(parent->filsD == z){
			parent->filsD = p;
		}
		else{
			parent->filsG = p;
		}
	}
}

void ABR::rotationDroite(noeud* z){
  noeud* parent = z->pere;
	noeud* p = z->filsG;
	z->filsG = p->filsD;
	if(p->filsD != NULL){
		p->filsD->pere = z;
	}
	p->filsD = z;
	z->pere = p;
	p->pere =  parent;
	if(parent != NULL){
		if(parent->filsG == z){
			parent->filsG = p;
		}
		else{
			parent->filsD = p;
		}
	}
}
