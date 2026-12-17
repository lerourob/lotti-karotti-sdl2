#include "main.h"
#include "u1-interface.h"
#include "u2-dessin.h"
#include "u3-callbacks.h"
#include "u4-fonctions.h"

#include <cstring> //memset

//Robin

int main(int argc, char *argv[]) {
    //Montrer qu'on ne se sert pas de ces variables
    (void)argc; 
    (void)argv;
    srand(time(NULL)); //Genere des nombres pseudo aléatoire

    Donnees d; 

    memset(&d, 0, sizeof(Donnees));  // Tous les pointeurs deviennent NULL, et les variables a 0 afin d'eviter les erreurs

    //Initialisation de la SDL
    if (init_SDL(&d) != 0) 
        return EXIT_FAILURE;

    //Initialisation des Données du Jeu (Images, sons, variables...)
    init_Donnees_Jeu(&d); //u1

    //Intro
    if (d.musique_intro) 
        Mix_PlayMusic(d.musique_intro, -1);
    Mix_VolumeMusic(d.volume);
    
    //Boucle Principale
    while (d.running == 1){
        gestionEvenements(&d); //Actions Geré par u3
        dessinerTout(&d); //Dessins Geré par u2
                
        SDL_Delay(16); ////Environ 60 images par seconde (1000 = 1s), donc 1000/16 environ egale a 62;
    }

    //Nettoyage
    nettoyer_Tout(&d); //Geré par u4

    return EXIT_SUCCESS;
}