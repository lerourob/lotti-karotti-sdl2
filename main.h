#ifndef MAIN_H
#define MAIN_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include <SDL2/SDL_ttf.h>

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WINDOW_W 800
#define WINDOW_H 600
#define CASES 28


//Fait par Robin


//Etats du jeu
typedef enum {
    ETAT_PRESENTATION,
    ETAT_MENU,
    ETAT_PARAMETRE,
    ETAT_REGLE,
    ETAT_AI,
    ETAT_AFFICHAGE,
    ETAT_SON,
    ETAT_LANGUE,
    ETAT_ANNEXE,
    ETAT_CREDIT,
    ETAT_CHOIX_NB_JOUEUR,
    ETAT_CHOIX_NB_ORDI,
    ETAT_JEU,
    ETAT_PAUSE,
    ETAT_FIN
} EtatJeu;

//Une case du plateau
typedef struct {
    SDL_Rect rec;//Pour le dessin (x, y, w, h)
    int est_trou; //1 si c'est une case piège, 0 sinon
    int est_ouvert;//1 si le trou est actuellment ouvert 
    int id_joueur; //-1 si vide, sinon numéro du joueur (0 à 3)
} Case;

// Représente un participant (Humain ou Ordi)
typedef struct {
    int est_humain;// 1 Humain / 0 = IA
    int est_actif; //1 pour actif / 0 ppur mort
    int a_fini; //1 si un de ses lapins a atteint la carotte
    int lapins[4];// Position des 4 lapins (0 = Départ, 27 = Arrivée)

    double x_visu[4]; //Viseul lapin en x
    double y_visu[4]; //Viseul lapin en y

    SDL_Color couleur; // Couleur de ses lapins
    
} Participant;

//Structure principal
typedef struct {
    SDL_Window *window; //fenetre
    SDL_Renderer *renderer; //le rendu
    int running; //Pour la boucle du jeu

    // État du jeu
    EtatJeu etat_actuel; //etat actuel du jeu (menu, jeu..)

    // Polices
    TTF_Font *maPolice, *maPolice_Victoire, *maPolice_Petite, *maPolice_Regle, *maPolice_Petite_2;

    // Curseurs
    SDL_Cursor *curseur_main, *curseur_fleche, *curseur_carotte;
    SDL_Surface *surface_carotte;

    //Images
    SDL_Texture *image_dos_carte, *image_dos_carte_2, *image_carte_1, *image_carte_2, *image_carte_3, *image_carte_4;
    SDL_Texture *image_presentation, *image_presentation_2, *image_menu, *image_cre_par, *image_menu_bois, *image_menu_fleche, *image_carotte_fin, *image_bouton_icone;
    SDL_Texture *image_lapin_ind_1, *image_lapin_ind_2, *image_lapin_ind_3, *image_lapin_ind_4; 
    SDL_Texture *image_lapin_robot_1,*image_lapin_robot_2,*image_lapin_robot_3;
        //Fond choix perso
    SDL_Texture *image_fond_choix_1, *image_fond_choix_2, *image_fond_choix_3, *image_fond_choix_4, *image_fond_choix_5, *image_fond_choix_6;
        //fond jeu
    SDL_Texture *image_fond_1, *image_fond_2, *image_fond_3, *image_fond_4, *image_fond_5, *image_fond_6;
        //boussole
    SDL_Texture *image_boussole_1, *image_boussole_2, *image_boussole_3, *image_boussole_4, *image_boussole_5, *image_boussole_6; 
        //Pave lapin
    SDL_Texture *image_pave_lapin_1, *image_pave_lapin_2, *image_pave_lapin_3, *image_pave_lapin_4, *image_pave_lapin_5, *image_pave_lapin_6;
        //Trou
    SDL_Texture *image_case_trou_1, *image_case_trou_2, *image_case_trou_3, *image_case_trou_4, *image_case_trou_5, *image_case_trou_6;
        //Case depart
    SDL_Texture *image_case_depart_1, *image_case_depart_2, *image_case_depart_3, *image_case_depart_4, *image_case_depart_5, *image_case_depart_6;
        //Image fin
    SDL_Texture *image_fin_1, *image_fin_2, *image_fin_3, *image_fin_4, *image_fin_5, *image_fin_6;


    //Musiques et Sons
    Mix_Music *musique_intro, *musique_menu, *musique_choix;
    Mix_Music *musique_jeu_1,*musique_jeu_2, *musique_jeu_3, *musique_jeu_4, *musique_jeu_5, *musique_jeu_6;
    Mix_Chunk *son_plouf, *son_mario_falling, *son_kratos_falling, *son_slipandfall, *son_cri, *son_game, *son_leave;
    Mix_Chunk *son_victoire_mario, *son_victoire_kirby, *son_victoire_FF;
    Mix_Chunk *son_defaite_mario, *son_defaite_among;
    Mix_Chunk *son_feu_arti;
    Mix_Chunk *son_carotte_tour_1, *son_carotte_tour_2, *son_carotte_tour_3, *son_carotte_tour_4, *son_carotte_tour_5, *son_carotte_tour_6;

    //Variables du jeu
    int caseActuelle; 
    Case plateau[CASES]; //plateau de cases

    Participant joueurs[4];// Max 4 joueurs
    int nb_total;// Nombre total 
    int nb_humains;// Nombre d'humains 
    int nb_ia; //nbr d'ordinateur
    int tour_actuel;// C'est à qui ? (0, 1, 2 ou 3)

    int case_trou;
    int pos_trou[9]; // = {13, 25, 16, 23, 4, 21, 7, 19, 10}; (Init dans le code)
    int parcours_trou;
    int carte;
    int deja_gagne;
    Uint32 temps_victoire, temps_phelma;//Temps 
    int tout_le_monde_mort; //0 = Non, 1 = Oui

    int id_message_mort;      //0 = Personne. 1, 2, 3, 4 = Le joueur qui vient de perdre
    Uint32 temps_message_mort; //Le temps (en ms) où le message s'est affiché
    int est_deja_mort[4];

    Uint32 timer_ia; //Temps de l'ia
    int phase_ia;
    int difficulte_ia;

    int choix_affichage; //Choix de l'affichage entre 1 et 5, 1 est mis en initialisation

    int change_lang; //Choix de langue

    int deja_phelma;
                    
    
    //Paramètres Audio
    int volume;
    int bruitages_actifs; //soundeffect : 1 oui/ 0 non

    //Rectangles de l'interface (Positions)
    SDL_Rect pioche, pioche_carte, boussole, menu_bois;
    SDL_Rect bouton_jouer, bouton_parametre, bouton_credit, bouton_quitter, bouton_fleche_retour;
    SDL_Rect bouton_regle, bouton_AI, bouton_affichage, bouton_son, bouton_langue, bouton_annexe;
    SDL_Rect icone_c1, icone_c2, icone_c3, icone_c4, icone_c5;
    SDL_Rect barre_son, curseur_son, bouton_bruitage, zone_clic_barre;
    SDL_Rect bouton_langue_fr, bouton_langue_en;
    SDL_Rect bouton_ia_0, bouton_ia_1, bouton_ia_2, bouton_ia_3;
    SDL_Rect bouton_joueur_1, bouton_joueur_2, bouton_joueur_3, bouton_joueur_4;
    SDL_Rect rec_lapin_1_1, rec_lapin_2_1, rec_lapin_2_2, rec_lapin_3_1, rec_lapin_3_2, rec_lapin_3_3, rec_lapin_4_1, rec_lapin_4_2, rec_lapin_4_3, rec_lapin_4_4;
    SDL_Rect rec_icone, bouton_rejouer, bouton_rev_menu, bouton_rev_quitter;
    SDL_Rect bouton_ia_facile, bouton_ia_intermediaire, bouton_ia_difficile;
    SDL_Rect rec_image_ia_1, rec_image_ia_2, rec_image_ia_3;

        //Affichage
    SDL_Rect bouton_theme_prairie, bouton_theme_galaxie, bouton_theme_aquatique, bouton_theme_amour, bouton_theme_apocalypse, bouton_theme_phelma;

    SDL_Rect bouton_reprendre_pause, bouton_quitter_pause, bouton_menu_pause;



} Donnees;

#endif