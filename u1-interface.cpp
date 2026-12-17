#include "u1-interface.h"

//Robin
void init_Donnees_Jeu(Donnees *d) {

    //Initialisation des variables 
    d->etat_actuel = ETAT_PRESENTATION;
    d->running = 1; //pour la boucle du jeu
    d->caseActuelle = 0; //La case actuelle des lapins
    d->case_trou = -1; //Le trou est a la position -1
    d->parcours_trou = 0; 
    d->carte = 0; //On initialise a 0 ppur eviter les bugs
    d->deja_gagne = 0; //Personne n'a gagné au debut
    d->tout_le_monde_mort = 0; //Personne n'a perdu au debut
    d->difficulte_ia = 1; //On met l'ia faible avant tout
    d->deja_phelma = 0; //Gestion pour l'easter egg de phelma

    d->volume = 64; //Volume initial entre 0 et 128
    d->bruitages_actifs = 1; //Les bruitages sont activés

    d->change_lang = 0; //Change la langue 0 : Français/ 1 : anglais

    // Tableaux des trous
    int tableaux_trous[] = {13, 25, 16, 23, 4, 21, 7, 19, 10}; //Position des trous
    for(int i = 0; i < 9; i ++) 
        d->pos_trou[i] = tableaux_trous[i];


    //Chargement Images

        //Image carte    
    d->image_dos_carte = loadImage("assets/image/dos_carte_normale.png", d->renderer);
    d->image_dos_carte_2 = loadImage("assets/image/dos_carte_normale_2.png", d->renderer);
    d->image_carotte_fin = loadImage("assets/image/case_carotte.png", d->renderer);
    d->image_carte_1 = loadImage("assets/image/carte_lapin_1.png", d->renderer);
    d->image_carte_2 = loadImage("assets/image/carte_lapin_2.png", d->renderer);
    d->image_carte_3 = loadImage("assets/image/carte_lapin_3.png", d->renderer);
    d->image_carte_4 = loadImage("assets/image/carte_lapin_4.png", d->renderer);

        //Image fixe jeu
    d->image_presentation = loadImage("assets/image/croque_carotte_fond_prairie_2.png", d->renderer);
    d->image_presentation_2 = loadImage("assets/image/croque_carotte_fond_prairie_3.png", d->renderer);
    d->image_menu = loadImage("assets/image/menu_prairie.png", d->renderer);
    d->image_menu_bois = loadImage("assets/image/bois_fond.png", d->renderer);
    d->image_menu_fleche = loadImage("assets/image/croque_carotte_fleche.png", d->renderer);
    d->image_cre_par = loadImage("assets/image/fond_bois_cp.png", d->renderer);
    d->image_bouton_icone = loadImage("assets/image/bouton_icone.png", d->renderer);

        //Image lapins dessins
    d->image_lapin_ind_1 = loadImage("assets/image/lapin_individuelle_1.png", d->renderer);
    d->image_lapin_ind_2 = loadImage("assets/image/lapin_individuelle_2.png", d->renderer);
    d->image_lapin_ind_3 = loadImage("assets/image/lapin_individuelle_3.png", d->renderer);
    d->image_lapin_ind_4 = loadImage("assets/image/lapin_individuelle_4.png", d->renderer);
    d->image_lapin_robot_1 = loadImage("assets/image/lapin_robot_1.png", d->renderer);
    d->image_lapin_robot_2 = loadImage("assets/image/lapin_robot_2.png", d->renderer);
    d->image_lapin_robot_3 = loadImage("assets/image/lapin_robot_3.png", d->renderer);

        //Image choix joueur
    d->image_fond_choix_1 = loadImage("assets/image/fond_choix_prairie.png", d->renderer);
    d->image_fond_choix_2 = loadImage("assets/image/fond_choix_espace.png", d->renderer);
    d->image_fond_choix_3 = loadImage("assets/image/fond_choix_aquatique.png", d->renderer);
    d->image_fond_choix_4 = loadImage("assets/image/fond_choix_amour.jpg", d->renderer);
    d->image_fond_choix_5 = loadImage("assets/image/fond_choix_apocalypse.png", d->renderer);
    d->image_fond_choix_6 = loadImage("assets/image/fond_choix_phelma.jpg", d->renderer);

        //Image fond :
    d->image_fond_1 = loadImage("assets/image/fond_jeu_prairie.png", d->renderer);
    d->image_fond_2 = loadImage("assets/image/fond_jeu_espace.png", d->renderer);
    d->image_fond_3 = loadImage("assets/image/fond_jeu_aquatique.png", d->renderer);
    d->image_fond_4 = loadImage("assets/image/fond_jeu_amour.png", d->renderer);
    d->image_fond_5 = loadImage("assets/image/fond_jeu_apocalypse.png", d->renderer);
    d->image_fond_6 = loadImage("assets/image/fond_jeu_phelma.jpg", d->renderer);

        //image case dzpart :
    d->image_case_depart_1 = loadImage("assets/image/case_depart_prairie.png", d->renderer);
    d->image_case_depart_2 = loadImage("assets/image/case_depart_terre.png", d->renderer);
    d->image_case_depart_3 = loadImage("assets/image/case_depart_aquatique.png", d->renderer);
    d->image_case_depart_4 = loadImage("assets/image/case_depart_amour.png", d->renderer);
    d->image_case_depart_5 = loadImage("assets/image/case_depart_apocalypse.png", d->renderer);
    d->image_case_depart_6 = loadImage("assets/image/case_depart_phelma.png", d->renderer);

        //Image cases :
    d->image_pave_lapin_1 = loadImage("assets/image/pave_prairie.png", d->renderer); 
    d->image_pave_lapin_2 = loadImage("assets/image/pave_lune.png", d->renderer); 
    d->image_pave_lapin_3 = loadImage("assets/image/pave_aquatique.png", d->renderer); 
    d->image_pave_lapin_4 = loadImage("assets/image/pave_amour.png", d->renderer); 
    d->image_pave_lapin_5 = loadImage("assets/image/pave_apocalypse.png", d->renderer); 
    d->image_pave_lapin_6 = loadImage("assets/image/pave_phelma.png", d->renderer); 


        //Image trou
    d->image_case_trou_1 = loadImage("assets/image/case_trou_prairie.png", d->renderer);
    d->image_case_trou_2 = loadImage("assets/image/case_trou_noir.png", d->renderer);
    d->image_case_trou_3 = loadImage("assets/image/case_trou_aquatique.png", d->renderer);
    d->image_case_trou_4 = loadImage("assets/image/case_trou_amour.png", d->renderer);
    d->image_case_trou_5 = loadImage("assets/image/case_trou_apocalypse.png", d->renderer);
    d->image_case_trou_6 = loadImage("assets/image/case_trou_phelma.png", d->renderer);
    
        //Image boussole
    d->image_boussole_1 = loadImage("assets/image/boussole_prairie.png", d->renderer);
    d->image_boussole_2 = loadImage("assets/image/boussole_espace.png", d->renderer);
    d->image_boussole_3 = loadImage("assets/image/boussole_aquatique.png", d->renderer);
    d->image_boussole_4 = loadImage("assets/image/boussole_amour.png", d->renderer);
    d->image_boussole_5 = loadImage("assets/image/boussole_apocalypse.png", d->renderer);
    d->image_boussole_6 = loadImage("assets/image/boussole_phelma.png", d->renderer);

        //Image fin
    d->image_fin_1 = loadImage("assets/image/fond_fin_prairie.jpg", d->renderer);
    d->image_fin_2 = loadImage("assets/image/fond_fin_planete.png", d->renderer);
    d->image_fin_3 = loadImage("assets/image/fond_fin_aquatique.png", d->renderer);
    d->image_fin_4 = loadImage("assets/image/fond_fin_amour.png", d->renderer);
    d->image_fin_5 = loadImage("assets/image/fond_fin_apocalypse.png", d->renderer);
    d->image_fin_6 = loadImage("assets/image/fond_fin_phelma.jpg", d->renderer);


//Chargement Audio
    //Chargement musique
    d->musique_menu = Mix_LoadMUS("assets/musique/musique_menu_zelda.mp3");
    d->musique_choix = Mix_LoadMUS("assets/musique/deltarune_chap_3.mp3");
    d->musique_intro = Mix_LoadMUS("assets/musique/musique_intro.mp3"); 

    d->musique_jeu_1 = Mix_LoadMUS("assets/musique/big_blue.mp3"); 
    d->musique_jeu_2 = Mix_LoadMUS("assets/musique/undertale_megalovania.mp3"); 
    d->musique_jeu_3 = Mix_LoadMUS("assets/musique/underwater.mp3"); 
    d->musique_jeu_4 = Mix_LoadMUS("assets/musique/careless_whisper.mp3"); 
    d->musique_jeu_5 = Mix_LoadMUS("assets/musique/elden_ring.mp3"); 
    d->musique_jeu_6 = Mix_LoadMUS("assets/musique/Rap_Phelma.mp3"); 
    
    //Chargement soundeffcts
    d->son_plouf = Mix_LoadWAV("assets/musique/son_plouf.wav");
    d->son_mario_falling = Mix_LoadWAV("assets/musique/mario_falling.wav");
    d->son_kratos_falling = Mix_LoadWAV("assets/musique/kratos_falling_meme.wav");
    d->son_slipandfall = Mix_LoadWAV("assets/musique/slipandfall.wav");
    d->son_cri = Mix_LoadWAV("assets/musique/cri_de_wilhelm.mp3");
    d->son_game = Mix_LoadWAV("assets/musique/ssbannouncer-game.mp3");
    d->son_leave = Mix_LoadWAV("assets/musique/ssb_leave.mp3");
    d->son_victoire_mario = Mix_LoadWAV("assets/musique/victoire_mario.wav");
    d->son_victoire_kirby = Mix_LoadWAV("assets/musique/victoire_kirby.wav");
    d->son_victoire_FF = Mix_LoadWAV("assets/musique/victoire_FF.wav");

    d->son_carotte_tour_1 =  Mix_LoadWAV("assets/musique/wii_sound.mp3");
    d->son_carotte_tour_2 =  Mix_LoadWAV("assets/musique/switch_sound.mp3");
    d->son_carotte_tour_3 =  Mix_LoadWAV("assets/musique/bubble_sound.mp3");
    d->son_carotte_tour_4 =  Mix_LoadWAV("assets/musique/bell_sound.mp3");
    d->son_carotte_tour_5 =  Mix_LoadWAV("assets/musique/explosion_sound.mp3");
    d->son_carotte_tour_6 =  Mix_LoadWAV("assets/musique/phelma_phelma.mp3");

    d->son_feu_arti = Mix_LoadWAV("assets/musique/minecraft_firework.mp3");

    d->son_defaite_mario = Mix_LoadWAV("assets/musique/defaite_mario.mp3");
    d->son_defaite_among = Mix_LoadWAV("assets/musique/defaite_among_us.mp3");

    //Chargement Police
    d->maPolice_Victoire = TTF_OpenFont("assets/police/Gameplay.ttf", 100);
    d->maPolice = TTF_OpenFont("assets/police/Gameplay.ttf", 60);
    d->maPolice_Petite = TTF_OpenFont("assets/police/Gameplay.ttf", 35);
    d->maPolice_Petite_2 = TTF_OpenFont("assets/police/Gameplay.ttf", 33);
    d->maPolice_Regle = TTF_OpenFont("assets/police/Bungee_Regular.ttf", 23);

    //Chargement Curseurs
    d->curseur_main = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_HAND);
    d->curseur_fleche = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_ARROW); 
    d->surface_carotte = IMG_Load("assets/image/curseur_carotte.png");
    if (d->surface_carotte != NULL) {
        d->curseur_carotte = SDL_CreateColorCursor(d->surface_carotte, 0, 0);
        SDL_FreeSurface(d->surface_carotte); 
    }

    //Définition des Rectangles (Positions)
    d->pioche = (SDL_Rect){WINDOW_W - 155, 0, 160, 250};
    d->pioche_carte = (SDL_Rect){WINDOW_W - 150, 20, 132, 200};
    d->boussole = (SDL_Rect){0, WINDOW_H-150, 150, 150};
    d->menu_bois = (SDL_Rect){WINDOW_W/2 -200, WINDOW_H/2 - 300, 400, 600};

    d->bouton_jouer = (SDL_Rect){WINDOW_W/2 - 125, WINDOW_H/2 - 170, 275, 100};
    d->bouton_parametre = (SDL_Rect){WINDOW_W/2 - 135, WINDOW_H/2 - 60, 275, 100};
    d->bouton_credit = (SDL_Rect){WINDOW_W/2 - 125, WINDOW_H/2 + 50, 275, 100};
    d->bouton_quitter = (SDL_Rect){WINDOW_W/2 - 125, WINDOW_H/2 + 160, 275, 100};
    d->bouton_fleche_retour = (SDL_Rect){0, 0, 80, 80};

    d->bouton_regle = (SDL_Rect){100, 150, 180, 50};
    d->bouton_AI = (SDL_Rect){100, 220, 530, 50}; 
    d->bouton_affichage = (SDL_Rect){100, 290, 230, 50};
    d->bouton_son = (SDL_Rect){100, 360, 100, 50};
    d->bouton_langue = (SDL_Rect){100, 430, 175, 50};
    d->bouton_annexe = (SDL_Rect){100, 500, 200, 50};

    d->bouton_langue_fr = (SDL_Rect){270, 220, 200, 50};
    d->bouton_langue_en = (SDL_Rect){280, 400, 200, 50};

    d->icone_c1 = (SDL_Rect){20, 180, 100, 150};
    d->icone_c2 = (SDL_Rect){130, 180, 100, 150};
    d->icone_c3 = (SDL_Rect){240, 180, 100, 150};
    d->icone_c4 = (SDL_Rect){20, 350, 100, 150};
    d->icone_c5 = (SDL_Rect){-30, 500, 200, 100};

    d->barre_son = (SDL_Rect){200, 250, 400, 10};
    d->curseur_son = (SDL_Rect){0, 0, 20, 40};    
    d->bouton_bruitage = (SDL_Rect){200, 400, 350, 60};
    d->zone_clic_barre = (SDL_Rect){d->barre_son.x - 10, d->barre_son.y - 20, d->barre_son.w + 20, 50};

    d->bouton_ia_0 = (SDL_Rect){100, 200, 200, 50};
    d-> bouton_ia_1 = (SDL_Rect){100, 290, 200, 50};
    d->bouton_ia_2 = (SDL_Rect){100, 380, 200, 50};
    d->bouton_ia_3 = (SDL_Rect){100, 470, 200, 50};
    d->bouton_joueur_1 = (SDL_Rect){100, 200, 200, 50};
    d->bouton_joueur_2 = (SDL_Rect){100, 290, 200, 50};
    d->bouton_joueur_3 = (SDL_Rect){100, 380, 200, 50};
    d->bouton_joueur_4 = (SDL_Rect){100, 470, 200, 50};

    d->rec_lapin_1_1 = (SDL_Rect){300, 160, 170, 160};

    d->rec_lapin_2_1 = (SDL_Rect){300, 250, 170, 160};
    d->rec_lapin_2_2 = (SDL_Rect){390, 250, 170, 160};

    d->rec_lapin_3_1 = (SDL_Rect){300, 340, 170, 160};
    d->rec_lapin_3_2 = (SDL_Rect){390, 340, 170, 160};
    d->rec_lapin_3_3 = (SDL_Rect){480, 340, 170, 160};

    d->rec_lapin_4_1 = (SDL_Rect){300, 430, 170, 160};
    d->rec_lapin_4_2 = (SDL_Rect){390, 430, 170, 160};
    d->rec_lapin_4_3 = (SDL_Rect){480, 430, 170, 160};
    d->rec_lapin_4_4 = (SDL_Rect){570, 430, 170, 160};

    d->bouton_rejouer = (SDL_Rect){200, 200, 200, 60};
    d->bouton_rev_menu = (SDL_Rect){200, 300, 200, 60};
    d->bouton_rev_quitter = (SDL_Rect){200, 400, 200, 60};

    d->rec_icone = (SDL_Rect){0, 0, 80, 70};
    d->bouton_reprendre_pause = (SDL_Rect){250, 220, 250, 60};
    d->bouton_menu_pause =(SDL_Rect){250, 380, 200, 60};
    //d->bouton_quitter_pause = (SDL_Rect) {250, 420, 180, 60};
    
    //Affichage
    d->bouton_theme_prairie = (SDL_Rect){305, 175, 170, 60};
    d->bouton_theme_galaxie = (SDL_Rect){300, 255, 180, 60};
    d->bouton_theme_aquatique = (SDL_Rect){270, 345, 240, 60};
    d->bouton_theme_amour = (SDL_Rect){310, 435, 160, 60};
    d->bouton_theme_apocalypse = (SDL_Rect){250, 525, 300, 60};
    d->bouton_theme_phelma = (SDL_Rect){WINDOW_W - 50, WINDOW_H - 50, 50, 50};

    //Difficulté ia
    d->bouton_ia_facile = (SDL_Rect){300, 210, 180, 60};
    d->bouton_ia_intermediaire = (SDL_Rect){240, 310, 330, 60};
    d->bouton_ia_difficile = (SDL_Rect){300, 410, 200, 60};

    d->rec_image_ia_1 = (SDL_Rect){500, 180, 130, 130};
    d->rec_image_ia_2 = (SDL_Rect){580, 280, 130, 130};
    d->rec_image_ia_3 = (SDL_Rect){500, 380, 130, 130};

    //Donne les parametee et le comportement de l'ia en mode facile

    d->choix_affichage = 1; //Pour changer le theme
    d->nb_humains = 0;
    d->nb_ia = 0;
    d->tour_actuel = 0;

    //Génération du Plateau
    int centreX = WINDOW_W / 2;
    int centreY = WINDOW_H / 2;
    double angle = 0.0;
    double rayonActuel = 280;
    int decalage = 50;

    for (int i = 0; i < CASES; i++) {

        if (i < 19){  //dessine un cercle
            d->plateau[i].rec.w = 60; d->plateau[i].rec.h = 60;
            double varAngle = (rand() % 10) / 50.0; //Plateau pas toujours identique
            angle += 0.5 + varAngle;
            rayonActuel -= 7.5;
            d->plateau[i].rec.x = centreX + cos(angle) * rayonActuel;
            d->plateau[i].rec.y = centreY + sin(angle) * rayonActuel;      
        } 

        else if (i == 19){ //Inverse le cercle 
            d->plateau[i].rec.x = d->plateau[i-1].rec.x;   
            d->plateau[i].rec.y =  d->plateau[i-1].rec.y + decalage;
        } 

        else if (i > 19 && i < 27) {
            angle -= 0.5;
            //(rand() % 10) / 50.0; 
            rayonActuel -= 6.0;
            d->plateau[i].rec.x = centreX + cos(angle) * rayonActuel + 10;
            d->plateau[i].rec.y = centreY + sin(angle) * rayonActuel + decalage;
            decalage -= 7;
        } 
        
        else {
            d->plateau[i].rec.x = centreX; d->plateau[i].rec.y = centreY; 
        }  
    }
}