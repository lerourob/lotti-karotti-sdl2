#include "u3-callbacks.h"
#include "u4-fonctions.h"
#include "u2-dessin.h"
#include "u1-interface.h"

//Robin
//Lane une musique et arrete la precedente
void lancerMusique(Mix_Music *musique){
    Mix_HaltMusic();
    if (musique != NULL) 
        Mix_PlayMusic(musique, -1);
}

//Robin
//lance une musique selon le theme
void lancerMusiqueChoix(Donnees *d, int choix_affichage){
    if (choix_affichage == 1)
        lancerMusique(d->musique_jeu_1);
    if (choix_affichage == 2)
        lancerMusique(d->musique_jeu_2);
    if (choix_affichage == 3)
        lancerMusique(d->musique_jeu_3);
    if (choix_affichage == 4)
        lancerMusique(d->musique_jeu_4);
    if (choix_affichage == 5)
        lancerMusique(d->musique_jeu_5);
    if (choix_affichage == 6)
        lancerMusique(d->musique_jeu_6);
}
    
//Robin/Léon
//Gere tous les evenements entre utilisateurs et ordinateur
void gestionEvenements(Donnees *d) {

    //Gestion du theme phelma
    if (d->deja_phelma == 1){
        if (SDL_GetTicks() - d->temps_phelma > 2000) //2 secondes
            d->deja_phelma = 0; 
    }

    //Gestion d'une partie du jeu qui se fait automatiquement au bout d'un certain temps
    if (d->etat_actuel == ETAT_JEU){

        //gestion IA/Ordi
        if (d->joueurs[d->tour_actuel].est_humain == 0 && d->deja_gagne == 0 && d->tout_le_monde_mort == 0) { //Si personne n'a gagné, et qu'il reste ds joueurs et que c'est un ordi
            if (d->phase_ia == 0) {
                if (d->timer_ia == 0) //On lance le timer
                    d->timer_ia = SDL_GetTicks();  //Gestion des phases pour montrer la carte ou non
                if (SDL_GetTicks() - d->timer_ia > 1000) { //Il met une seconde a piocher/Jouer
                    d->carte = rand() % 4 + 1; 
                    d->phase_ia = 1; 
                    d->timer_ia = SDL_GetTicks(); //remet un timer
                }
            }
            else if (d->phase_ia == 1) {
                if (SDL_GetTicks() - d->timer_ia > 1500) { //Attente de 1,5s pour voir la carte
                    gestion_Tour_IA(d); //L'ia bouge
                    // On reset tout pour le prochain tour IA
                    d->phase_ia = 0; 
                    d->timer_ia = 0; 
                }
            }
        }
        else { //Si c'est à l'humain qui joue, on s'assure que tout est reset
            if (d->joueurs[d->tour_actuel].est_humain == 1){
                d->timer_ia = 0;
                d->phase_ia = 0;
            }
        }

        //Gestion victoire pour recommencer
        if (d->deja_gagne == 1){
            if (d->temps_victoire == 0)
                d->temps_victoire = SDL_GetTicks(); //On lance le chrono
            if (SDL_GetTicks() - d->temps_victoire > 6000){ //6 secondes
                d->etat_actuel = ETAT_FIN;
                d->temps_victoire = 0; //Reset pour la prochaine partue
                if (d->musique_choix != NULL)
                    Mix_PlayMusic(d->musique_choix, -1);
            }
        }

        

        //Gestion defaite pour recommencer
        if (d->tout_le_monde_mort == 1){
            if (d->temps_victoire == 0){
                d->temps_victoire = SDL_GetTicks(); //On lance le chrono
                Mix_HaltMusic(); 
                if (d->bruitages_actifs == 1){
                    int r = rand() % 2 + 1;
                    if (r == 1) 
                        Mix_PlayChannel(-1, d->son_defaite_mario, 0);
                    else 
                        Mix_PlayChannel(-1, d->son_defaite_among, 0);
                }
            }
            if (SDL_GetTicks() - d->temps_victoire > 6000){ //6 secondes
                d->etat_actuel = ETAT_FIN;
                d->temps_victoire = 0; //Reset pour la prochaine partue
                if (d->musique_choix != NULL)
                    Mix_PlayMusic(d->musique_choix, -1);
            }
        }

        //Gestion message apres mort
        for (int i = 0; i < 4; i++) {
                    
            if (d->joueurs[i].est_actif == 1 && estJoueurElimine(d, i) == 1 && d->est_deja_mort[i] == 0) {
                                        
                d->est_deja_mort[i] = 1; // On note qu'il est mort pour ne pas refaire ce if
                d->id_message_mort = i + 1; // On demande l'affichage du message pour ce joueur
                d->temps_message_mort = SDL_GetTicks(); // On lance le chrono (heure actuelle)
            }
        }
    }


    //Gestion evenement clavier/souris 
    SDL_Event event;
    while (SDL_PollEvent(&event)){
        if (event.type == SDL_QUIT) //On arrete le jeu quand on appuie sur la croix
            d->running = 0;

        //Gestion audio barre son dynamique
        //On le met ici pour qu'il soit détecté même si on ne clique pas
        if (d->etat_actuel == ETAT_SON) {
            SDL_Point p;
            if (event.type == SDL_MOUSEMOTION) { 
                p.x = event.motion.x; 
                p.y = event.motion.y; 
            } 
            else { 
                p.x = event.button.x; 
                p.y = event.button.y; }

            //Gestion du clic + maintient
            if ((event.type == SDL_MOUSEBUTTONDOWN && SDL_PointInRect(&p, &d->zone_clic_barre)) || (event.type == SDL_MOUSEMOTION && (event.motion.state & SDL_BUTTON_LMASK) && SDL_PointInRect(&p, &d->zone_clic_barre))) {
                int pos_relative = p.x - d->barre_son.x;
                if (pos_relative < 0) //On ne peut pas aller a gauche de la barre du son
                    pos_relative = 0;
                if (pos_relative > d->barre_son.w) //On ne peut pas aller a droite de la barre du son
                    pos_relative = d->barre_son.w;

                d->volume = (pos_relative * 128) / d->barre_son.w;
                Mix_VolumeMusic(d->volume); //On gere le volume de la musique en consequence
            }
        }

        //Si on clic
        if (event.type == SDL_MOUSEBUTTONDOWN){
            SDL_Point mouse = {event.button.x, event.button.y};

            //Presntation
            if (d->etat_actuel == ETAT_PRESENTATION){
                d->etat_actuel = ETAT_MENU;
                lancerMusique(d->musique_menu);
            }
            //Menu
            else if (d->etat_actuel == ETAT_MENU){
                if (SDL_PointInRect(&mouse, &d->bouton_jouer)) { //Bouton jouer
                    if (d->bruitages_actifs == 1) 
                        Mix_PlayChannel(-1, d->son_game, 0); 

                    d->etat_actuel = ETAT_CHOIX_NB_JOUEUR; 
                    lancerMusique(d->musique_choix);
                }
                if (SDL_PointInRect(&mouse, &d->bouton_parametre))  //Bouton parametre
                    d->etat_actuel = ETAT_PARAMETRE;
                if (SDL_PointInRect(&mouse, &d->bouton_credit))  //Bouton credits
                    d->etat_actuel = ETAT_CREDIT;
                if (SDL_PointInRect(&mouse, &d->bouton_fleche_retour)) { //Bouon retour
                    d->etat_actuel = ETAT_PRESENTATION;
                    if (d->bruitages_actifs == 1) 
                        Mix_PlayChannel(-1, d->son_leave, 0);
                    lancerMusique(d->musique_intro);
                }
                if (SDL_PointInRect(&mouse, &d->bouton_quitter))  //bouton quitter
                    d->running = 0;
            }
            //Parametre
            else if (d->etat_actuel == ETAT_PARAMETRE){
                if (SDL_PointInRect(&mouse, &d->bouton_fleche_retour)){ //Bouton retour en arriere
                    d->etat_actuel = ETAT_MENU;
                    if (d->bruitages_actifs == 1) 
                        Mix_PlayChannel(-1, d->son_leave, 0);
                }
                if (SDL_PointInRect(&mouse, &d->bouton_regle)) //Bouton regle
                    d->etat_actuel = ETAT_REGLE;
                if (SDL_PointInRect(&mouse, &d->bouton_AI)) //bouton AI
                    d->etat_actuel = ETAT_AI;
                if (SDL_PointInRect(&mouse, &d->bouton_affichage)) //Bouton affichage
                    d->etat_actuel = ETAT_AFFICHAGE;
                if (SDL_PointInRect(&mouse, &d->bouton_son)) //Bouton son
                    d->etat_actuel = ETAT_SON;
                if (SDL_PointInRect(&mouse, &d->bouton_langue)) //bouton langue
                    d->etat_actuel = ETAT_LANGUE;
                if (SDL_PointInRect(&mouse, &d->bouton_annexe)) //Bouton annexe
                    d->etat_actuel = ETAT_ANNEXE;
                

            }
            //Son
            else if (d->etat_actuel == ETAT_SON) {
                if (SDL_PointInRect(&mouse, &d->bouton_fleche_retour)){ //Bouton retour en arriere
                    d->etat_actuel = ETAT_PARAMETRE;
                    if (d->bruitages_actifs == 1) 
                        Mix_PlayChannel(-1, d->son_leave, 0);
                }
                if (SDL_PointInRect(&mouse, &d->bouton_bruitage)) { //Bouton pour la gestion du bruitage

                    d->bruitages_actifs = !d->bruitages_actifs; //bruitage_actif change d'etat
                    if (d->bruitages_actifs == 1) 
                        Mix_PlayChannel(-1, d->son_plouf, 0); 
                }
            }
            //Langue
            else if (d->etat_actuel == ETAT_LANGUE){
                if (SDL_PointInRect(&mouse, &d->bouton_fleche_retour)){ //Bouton retour en arriere
                    d->etat_actuel = ETAT_PARAMETRE;
                    if (d->bruitages_actifs == 1) 
                        Mix_PlayChannel(-1, d->son_leave, 0);
                }
                if (SDL_PointInRect(&mouse, &d->bouton_langue_fr)) //Bouton français
                    d->change_lang = 0;
                else if (SDL_PointInRect(&mouse, &d->bouton_langue_en)) //Bouton français
                    d->change_lang = 1;

            }
            //Annexe et Regle
            else if (d->etat_actuel == ETAT_REGLE || d->etat_actuel == ETAT_ANNEXE) { 
                if (SDL_PointInRect(&mouse, &d->bouton_fleche_retour)){ //Une seul option : le retour en arriere
                    d->etat_actuel = ETAT_PARAMETRE;
                    if (d->bruitages_actifs == 1) 
                        Mix_PlayChannel(-1, d->son_leave, 0);
                }
            }
            //Difficulté ordinateur A FINIR 
            else if (d->etat_actuel == ETAT_AI){ 
                if (SDL_PointInRect(&mouse, &d->bouton_fleche_retour)) {
                    d->etat_actuel = ETAT_PARAMETRE;
                    if (d->bruitages_actifs == 1) 
                        Mix_PlayChannel(-1, d->son_leave, 0);
                }
                if (SDL_PointInRect(&mouse, &d->bouton_ia_facile)) //Theme prairie 
                    d->difficulte_ia = 1;
                if (SDL_PointInRect(&mouse, &d->bouton_ia_intermediaire)) //theme galaxie
                    d->difficulte_ia = 2;
                if (SDL_PointInRect(&mouse, &d->bouton_ia_difficile)) //Theme aquatique
                    d->difficulte_ia = 3;
            }

            //Affichage
            else if (d->etat_actuel == ETAT_AFFICHAGE){ 
                if (SDL_PointInRect(&mouse, &d->bouton_fleche_retour)){ //Quittter
                    d->etat_actuel = ETAT_PARAMETRE;
                    if (d->bruitages_actifs == 1) 
                        Mix_PlayChannel(-1, d->son_leave, 0);
                } 
                    
                if (SDL_PointInRect(&mouse, &d->bouton_theme_prairie)) //Theme prairie 
                    d->choix_affichage = 1;
                if (SDL_PointInRect(&mouse, &d->bouton_theme_galaxie)) //theme galaxie
                    d->choix_affichage = 2;
                if (SDL_PointInRect(&mouse, &d->bouton_theme_aquatique)) //Theme aquatique
                    d->choix_affichage = 3;
                if (SDL_PointInRect(&mouse, &d->bouton_theme_amour)) //Theme amour
                    d->choix_affichage = 4;
                if (SDL_PointInRect(&mouse, &d->bouton_theme_apocalypse)) //Theme apocalypse
                    d->choix_affichage = 5;
                if (SDL_PointInRect(&mouse, &d->bouton_theme_phelma)){ //Theme phelma
                    d->choix_affichage = 6;  
                    d->deja_phelma = 1;
                    d->temps_phelma = SDL_GetTicks();
                    if (d->bruitages_actifs == 1) 
                        Mix_PlayChannel(-1, d->son_feu_arti, 0);  
                }
            }

            //Credit
            else if (d->etat_actuel == ETAT_CREDIT){
                if (SDL_PointInRect(&mouse, &d->bouton_fleche_retour)){  //Bouton felche retour
                    d->etat_actuel = ETAT_MENU;
                    if (d->bruitages_actifs == 1) 
                        Mix_PlayChannel(-1, d->son_leave, 0);
                }
            }

            //Choix joueur
            else if (d->etat_actuel == ETAT_CHOIX_NB_JOUEUR){
                if (SDL_PointInRect(&mouse, &d->bouton_fleche_retour)){//Fleche retour
                    d->etat_actuel = ETAT_MENU;
                    if (d->bruitages_actifs == 1) 
                        Mix_PlayChannel(-1, d->son_leave, 0);
                    lancerMusique(d->musique_menu);
                } 

                if (SDL_PointInRect(&mouse, &d->bouton_joueur_1)){ //Un joueur
                    d->nb_humains = 1;
                    d->etat_actuel = ETAT_CHOIX_NB_ORDI;
                }
                else if (SDL_PointInRect(&mouse, &d->bouton_joueur_2)){ //deux joueurs
                    d->nb_humains = 2;
                    d->etat_actuel = ETAT_CHOIX_NB_ORDI;
                }
                else if (SDL_PointInRect(&mouse, &d->bouton_joueur_3)){ //Trois joueurs
                    d->nb_humains = 3; 
                    d->etat_actuel = ETAT_CHOIX_NB_ORDI;
                }
                else if (SDL_PointInRect(&mouse, &d->bouton_joueur_4)){ //Quatre joueurs
                    d->nb_humains = 4;
                    d->nb_ia = 0; //Donc 0 ia
                    lancerLaPartie(d); //On commence directement la partie
                    lancerMusiqueChoix(d, d->choix_affichage);
                }

            }

            //Choix ordinateur
            else if (d->etat_actuel == ETAT_CHOIX_NB_ORDI){
                if (SDL_PointInRect(&mouse, &d->bouton_fleche_retour)){ //retour
                    d->etat_actuel = ETAT_CHOIX_NB_JOUEUR;
                    if (d->bruitages_actifs == 1) 
                        Mix_PlayChannel(-1, d->son_leave, 0);
                }

                if (d->nb_humains == 1){ //1 humains
                    //pas d'option 0 ia : croque carotte se joue entre 2 et 4 joueurs
                    if (SDL_PointInRect(&mouse, &d->bouton_ia_1)){ //1 ia
                        d->nb_ia = 1;
                        lancerLaPartie(d);
                        lancerMusiqueChoix(d, d->choix_affichage);
                    }
                    else if (SDL_PointInRect(&mouse, &d->bouton_ia_2)){ //2 ia
                        d->nb_ia = 2;
                        lancerLaPartie(d);
                        lancerMusiqueChoix(d, d->choix_affichage);
                    }
                    else if (SDL_PointInRect(&mouse, &d->bouton_ia_3)){ //3 ia
                        d->nb_ia = 3;
                        lancerLaPartie(d);
                        lancerMusiqueChoix(d, d->choix_affichage);
                    }
                }

                else if (d->nb_humains == 2){ //2 humains
                    if (SDL_PointInRect(&mouse, &d->bouton_ia_0)){ //0 ia
                        d->nb_ia = 0;
                        lancerLaPartie(d);
                        lancerMusiqueChoix(d, d->choix_affichage);
                        
                    }
                    if (SDL_PointInRect(&mouse, &d->bouton_ia_1)){ //1 ia
                        d->nb_ia = 1;
                        lancerLaPartie(d);
                        lancerMusiqueChoix(d, d->choix_affichage);
                        
                    }
                    else if (SDL_PointInRect(&mouse, &d->bouton_ia_2)){ //2 ia
                        d->nb_ia = 2;
                        lancerLaPartie(d);
                        lancerMusiqueChoix(d, d->choix_affichage);
                        
                    }
                }

                else if (d->nb_humains == 3){ //3 humains
                    if (SDL_PointInRect(&mouse, &d->bouton_ia_0)){ //0 ia
                        d->nb_ia = 0;
                        lancerLaPartie(d);
                        lancerMusiqueChoix(d, d->choix_affichage);
                        
                    }
                    if (SDL_PointInRect(&mouse, &d->bouton_ia_1)){ //1 ia
                        d->nb_ia = 1;
                        lancerLaPartie(d);
                        lancerMusiqueChoix(d, d->choix_affichage);
                        
                    }
                }
            }

            //Jeu
            else if (d->etat_actuel == ETAT_JEU){

                if (SDL_PointInRect(&mouse, &d->rec_icone)){ //Bouton pause/exit
                    d->etat_actuel = ETAT_PAUSE;
                    if (d->bruitages_actifs == 1) 
                        Mix_PlayChannel(-1, d->son_leave, 0);
                    Mix_HaltMusic(); //On coupe la musique, pas de musique dans pause
                    continue; //Le jeu est quand meme en arriere plan
                }
                if (d->joueurs[d->tour_actuel].est_humain == 0) {
                    continue; 
                }
 
                if (d->carte == 0 && SDL_PointInRect(&mouse, &d->pioche) && d->deja_gagne == 0 && d->tout_le_monde_mort == 0) { //Pioche 

                    d->carte = rand()%4 + 1; //On tire une carte entre 1 et 4, 4 etant la carotte

                    //On tire la carotte : affichage dans le terminal a enlever ??
                    if (d->carte == 4)
                        printf("Carotte!\n");
                    else 
                        printf("Carte %d\n", d->carte);
                }
                //carte carotte
                else if (d->carte == 4){
                    int w = 220; 
                    int h = 120;
                    SDL_Rect zone_carotte = {d->plateau[27].rec.x - w/2, d->plateau[27].rec.y - h/2, w, h}; //zone cliquable de la carotte

                    if (SDL_PointInRect(&mouse, &zone_carotte)){
                        //On touche la carotte
                        d->case_trou = d->pos_trou[d->parcours_trou % 9]; 
                        d->parcours_trou++;
                        if (d->bruitages_actifs == 1){
                            if (d->choix_affichage == 1) //Choix sound effect selon le theme
                                Mix_PlayChannel(-1, d->son_carotte_tour_1, 0);
                            if (d->choix_affichage == 2)
                                Mix_PlayChannel(-1, d->son_carotte_tour_2, 0); //Bruit switch
                            if (d->choix_affichage == 3)
                                Mix_PlayChannel(-1, d->son_carotte_tour_3, 0);
                            if (d->choix_affichage == 4)
                                Mix_PlayChannel(-1, d->son_carotte_tour_4, 0);
                            if (d->choix_affichage == 5)
                                Mix_PlayChannel(-1, d->son_carotte_tour_5, 0);
                            if (d->choix_affichage == 6)
                                Mix_PlayChannel(-1, d->son_carotte_tour_6, 0);
                        }
                
                        for (int i = 0; i < 4; i ++){ //On parcours chaque joueurs
                            if (d->joueurs[i].est_actif == 1){ //On verifie qu'on est que sur les joueurs en vie
                                for (int j = 0; j < 4; j ++){ //On parcours chaque lapin

                                    if (d->joueurs[i].lapins[j] == d->case_trou){
                                       
                                        Mix_HaltChannel(0); //On change de canal, a changer ou non ?
                                        if (d->bruitages_actifs == 1){ //Si l'option du bruitage actif est activé
                                            int r = rand()%3 + 1;
                                            if (r == 1) 
                                                Mix_PlayChannel(0, d->son_mario_falling, 0);
                                            else if (r == 2) 
                                                Mix_PlayChannel(0, d->son_cri, 0);
                                            else 
                                                Mix_PlayChannel(0, d->son_slipandfall, 0);
                                        }

                                        d->joueurs[i].lapins[j] = -1;
                                    }
                                }
                            }
                        }
                        d->carte = 0;
                        passerAuProchainJoueur(d);  
                    } 
                }
                    
                //Le cas pres avoir piocher une carte, si c'est une carte 1, 2 ou 3, les actions :
                else if (d->carte > 0 && d->carte < 4){
                    int tour = d->tour_actuel;

                    //Si humain
                    if (d->joueurs[tour].est_humain == 1){
                        for (int i = 0; i < 4; i ++){
                            int pos_actuelle = d->joueurs[tour].lapins[i];
                            if (pos_actuelle == -1){ 
                                continue;
                            }

                            int x_visuel = d->plateau[pos_actuelle].rec.x;
                            int y_visuel = d->plateau[pos_actuelle].rec.y;

                            //meme chose que dans u1
                            if (pos_actuelle == 0){

                                int index_global = (tour * 4) + i; 
                                int ecart = 22; 
                                int nb_cols = 4; 
                                int colonne = index_global % nb_cols; 
                                int ligne = index_global / nb_cols; 
                                int comp = (3 * ecart) / 2;

                                x_visuel = x_visuel + 50 - comp + (colonne * ecart);
                                y_visuel = y_visuel - comp + (ligne * ecart);
                            }
                            
                            else {
                                x_visuel += (i % 2) * 6 - 3;
                                y_visuel += (i / 2) * 6 - 3;
                                x_visuel += (tour % 2) * 4 - 2;
                            }

                            
                            SDL_Rect zone_lapin = {x_visuel - 20, y_visuel - 20, 60, 60};

                            if (SDL_PointInRect(&mouse, &zone_lapin)){

                                //deplacement
                                int destination = pos_actuelle;
                                int pas_restants = d-> carte;

                                //Si la case est occupé on avance apres cette case
                                while (pas_restants > 0){
                                    destination ++;

                                    if (destination >= CASES -1){
                                        destination = CASES - 1;
                                        
                                        pas_restants = 0;
                                        break;
                                    }

                                    if (estCaseOccupe(d, destination) == 0) {
                                        pas_restants--; //Interidit d'etre sur la meme case qu'un autre lapin
                                    }
                                }

                                //Victoire :
                                if (destination >= CASES - 1 && d->deja_gagne == 0){
                                    destination = CASES - 1;
                                    d -> deja_gagne = 1;

                                    d->temps_victoire = SDL_GetTicks(); //Delais pour la suite

                                    Mix_HaltMusic(); //On arrete la musique pour la victoire
                                    if (d->bruitages_actifs == 1){
                                        int r = rand()%3 + 1;
                                        if (r == 1) 
                                            Mix_PlayChannel(-1, d->son_victoire_kirby, 0);
                                        else if (r == 2) 
                                            Mix_PlayChannel(-1, d->son_victoire_FF, 0);
                                        else 
                                            Mix_PlayChannel(-1, d->son_victoire_mario, 0);
                                    }
                                }
                                //Si il y a un trou
                                if (destination == d->case_trou){
                                    printf("Le lapin est tombé\n");
                                    Mix_HaltChannel(0);
                                    if (d->bruitages_actifs == 1){ //Si l'option du bruitage actif est activé
                                        int r = rand()%3 + 1;
                                        if (r == 1) 
                                            Mix_PlayChannel(0, d->son_mario_falling, 0);
                                        else if (r == 2) 
                                            Mix_PlayChannel(0, d->son_cri, 0);
                                        else 
                                            Mix_PlayChannel(0, d->son_slipandfall, 0);
                                    }

                                    destination = -1; //lapin eliminé
                                }


                                //Pas de else : pas de son pour le saut des lapins, redondant sinon
                            
                                d->joueurs[tour].lapins[i] = destination;

                                //Fin tour :

                                d->carte = 0;
                                passerAuProchainJoueur(d);

                                break;
                            }
                        }
                    }

                }
            } 
            //Pause
            else if (d->etat_actuel == ETAT_PAUSE){
                if (SDL_PointInRect(&mouse, &d->bouton_reprendre_pause) || (SDL_PointInRect(&mouse, &d->rec_icone))){ //Si on touche le bouton icone ou reprendre
                    d->etat_actuel = ETAT_JEU;
                    if (d->bruitages_actifs == 1) 
                        Mix_PlayChannel(-1, d->son_leave, 0);
                    lancerMusiqueChoix(d, d->choix_affichage);
                }

                if (SDL_PointInRect(&mouse, &d->bouton_menu_pause)){ //Si on touche le bouton menu
                    d->etat_actuel = ETAT_MENU;
                    lancerMusique(d->musique_menu);
                    d->deja_gagne = 0;
                }
                /*
                //Option retiré, trop d'incompression, le joueur aura juste le choix de reprendre ou d'aller au menu, et dans le menu il ppurra quitter
                //Cf u2-dessin.cpp environ ligne 1200-1300
                if (SDL_PointInRect(&mouse, &d->bouton_quitter_pause)) //SI on toiche le bouton quitter
                    d->running = 0;
                */
            }
            //Fin
            else if (d->etat_actuel == ETAT_FIN){ 
                //Rejouer
                if (SDL_PointInRect(&mouse, &d->bouton_rejouer)) {
                    lancerLaPartie(d); 
                    lancerMusiqueChoix(d, d->choix_affichage);
                }
                //Menu
                else if (SDL_PointInRect(&mouse, &d->bouton_rev_menu)) {
                    d->etat_actuel = ETAT_MENU;
                    lancerMusique(d->musique_menu);
                }
                //Quitter
                else if (SDL_PointInRect(&mouse, &d->bouton_rev_quitter)) {
                    d->running = 0;
                }
            }
        }
    }
}