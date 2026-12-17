#ifndef U2_DESSIN_H
#define U2_DESSIN_H

#include "main.h"

//Emilien
//Dessine un cercle plein
void SDL_RenderFillCircle(SDL_Renderer* renderer, int x, int y, int radius);

//Robin
//Affiche et genere un texte
void afficherTexte(SDL_Renderer *renderer, TTF_Font *police, const char texte[], int x, int y, int r, int g, int b, int a);

//Robin
//Gere l'eclairager des actions
void Ombre(SDL_Point mousePos, SDL_Renderer *renderer, SDL_Rect bouton_action);

//Robin
void Ombre_Fonce(SDL_Point mousePos, SDL_Renderer *renderer, SDL_Rect bouton_action);

//Emilien
//Texte des annexes
void afficherTexteAnnexe_Fr(SDL_Renderer *renderer, TTF_Font *maPolice_Regle);

//Emilien
void afficherTexteAnnexe_En(SDL_Renderer *renderer, TTF_Font *maPolice_Regle);

//Emilien
//Texte des credits
void afficherTexteCredits_Fr(SDL_Renderer *renderer, TTF_Font *maPolice_Petite);

//Emilien
void afficherTexteCredits_En(SDL_Renderer *renderer, TTF_Font *maPolice_Petite);

//Emilien
//Dessine tout 
void dessinerTout(Donnees *d);

#endif