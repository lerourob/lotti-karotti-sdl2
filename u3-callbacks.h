#ifndef U3_CALLBACKS_H
#define U3_CALLBACKS_H

#include "main.h"

//Robin
//Gestion des musiques
void lancerMusique(Mix_Music *musique);

//Robin
//Gestion musique selon option
void lancerMusiqueChoix(Donnees *d, int choix_affichage);

//Robin
//Gestion des interaction souris et joueur 
void gestionEvenements(Donnees *d);

#endif