#ifndef U4_FONCTIONS_H
#define U4_FONCTIONS_H

#include "main.h"

//Robin
//Initialise toute la SDL (image,texte, musique..)
int init_SDL(Donnees *d);

//Robin
//Charge une image
SDL_Texture *loadImage(const char path[], SDL_Renderer *renderer);

//Léon
//Verifie si la case est occupé
int estCaseOccupe(Donnees *d, int numero_case);

//Léon
//Verifie si un joueur est eliminé
int estJoueurElimine(Donnees *d, int id_joueur);

//Léon
//Passer au tour de l'autre joueur si un joueur est eliminé
void passerAuProchainJoueur(Donnees *d);

//Léon
//Initialie l'etat de la partie
void lancerLaPartie(Donnees *d);

//Léon
//Simule le deplaceemnt de l'ia
int calculer_dest_ia(Donnees *d, int pos_depart, int saut);

//Léon
//Donne les parametres et le comportement de l'ia en mode facile
void IA_Simple(Donnees *d);

//Léon
//Donne les parametres et le comportement de l'ia en mode intermediaire
void IA_Moyenne(Donnees *d);

//Léon
//Donne si la case est susceptible d'etre un trou
int est_a_risque(Donnees *d, int n);

//Léon
//Calcul une valeur ppur un certain plateau donné
int calculer_score_ia(Donnees *d);

//Léon
//Donne les parametres et le comportement  de l'ia en mode expert
void IA_Experte(Donnees *d);

//Léon
//Gere tout le comportement de l'ia
void gestion_Tour_IA(Donnees *d);

//Robin
//Libere la memoire pour le son
void nettoyerMusique(Mix_Music* musique);
   
//Robin
//Libere la memoire pour les soundeffect
void nettoyerSon(Mix_Chunk* son);
   
//Robin
//Nettoie image
void nettoyerImage(SDL_Texture *image);
    
//Robin
//Eviter toutes les fuites memoires de la police
void nettoyerPolice(TTF_Font *Police);
    
//Robin
//Pour les fuites de memoire des curseur
void nettoyerCurseur(SDL_Cursor *curseur);
   
//Robin
//nettoie tout pour eviter les fuites memoires
void nettoyer_Tout(Donnees *d);

#endif