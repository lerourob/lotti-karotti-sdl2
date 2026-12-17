#include "u2-dessin.h"
#include "u1-interface.h"
#include "u3-callbacks.h"

//Emilien
//Remplir un cercle : 
void SDL_RenderFillCircle(SDL_Renderer* renderer, int x, int y, int radius) {
    for (int w = 0; w < radius * 2; w++) {
        for (int h = 0; h < radius * 2; h++) {
            int dx = radius - w; //Distance horizontale du centre
            int dy = radius - h; //Distance verticale du centre
            if ((dx*dx + dy*dy) <= (radius * radius)) {
                SDL_RenderDrawPoint(renderer, x + dx, y + dy);
            }
        }
    }
}

//Robin
//Charge un texte :
void afficherTexte(SDL_Renderer *renderer, TTF_Font *police, const char texte[], int x, int y, int r, int g, int b, int a) {
    if (police == NULL || texte == NULL) 
        return; 
    SDL_Color couleur = {(Uint8)r, (Uint8)g,(Uint8)b, (Uint8)a}; 

    //Créer la surface 
    SDL_Surface *surface = TTF_RenderText_Solid(police, texte, couleur);
    if (surface == NULL) {
        fprintf(stderr,"Erreur texte surface : %s\n", TTF_GetError());
        return;
    }

    //Créer la texture 
    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (texture == NULL) {
        SDL_FreeSurface(surface); 
        return;
    }

    //Rectangle de destination
    SDL_Rect dstRect = {x, y, surface->w, surface->h};
    SDL_RenderCopy(renderer, texture, NULL, &dstRect);

    SDL_DestroyTexture(texture);
    SDL_FreeSurface(surface);
}

//Robin
//Gere les ombres quand on touche le bouton action
void Ombre(SDL_Point mousePos, SDL_Renderer* renderer, SDL_Rect bouton_action){
    if (SDL_PointInRect(&mousePos, &bouton_action))
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 10); // Ombre
    else 
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 0); // Rien (transparent)

    SDL_RenderFillRect(renderer, &bouton_action);    
}

//Robin
//Omple plus foncé
void Ombre_Fonce(SDL_Point mousePos, SDL_Renderer* renderer, SDL_Rect bouton_action){
    if (SDL_PointInRect(&mousePos, &bouton_action))
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 70); // Ombre
    else 
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 0); // Rien (transparent)

    SDL_RenderFillRect(renderer, &bouton_action);    
}

//Emilien
//Gere tous les textes des annexes
//Francais
void afficherTexteAnnexe_Fr(SDL_Renderer *renderer, TTF_Font *maPolice_Regle){
    afficherTexte(renderer, maPolice_Regle, "Developpe en C avec SDL2", 40, 100, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Regle, "Musique Intro : Expert master nintendogs", 40, 140, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Regle, "Musique Menu : Zelda Fairy's fountain", 40, 160, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Regle, "Musique Jeu  : Elden Ring theme, careless whisper ", 40, 180, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Regle, "megalovania, underwater mario, big blue F-zero", 40, 200, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Regle, "Ressources utilisees : ", 40, 260, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Regle, "Sound Effects : myinstants.com", 60, 300, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Regle, "Police d'ecriture : fonts.google.com", 60, 320, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Regle, "Toutes les images utilisees se trouvent sur", 60, 340, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Regle, "internet ou sont dessine par anais rambaud", 60, 360, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Regle, "Utilisation de la SDL2 :", 60, 400, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Regle, "- Zestedesavoir la SDL", 60, 420, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Regle, "- lappweb in2p3 introduction c++ sommaire", 60, 440, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Regle, "- SDL2 wiki", 60, 460, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Regle, "- Wikilivres Programmation avec la SDl", 60, 480, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Regle, "- Openclassrooms SDL", 60, 500, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Regle, "- Youtube Formation Video C", 60, 520, 0, 0, 0, 255);
}

//Emilien
//Anglais
void afficherTexteAnnexe_En(SDL_Renderer *renderer, TTF_Font *maPolice_Regle){
    afficherTexte(renderer, maPolice_Regle, "Developed in C with SDL2", 40, 100, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Regle, "Intro Music : Expert master nintendogs", 40, 140, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Regle, "Menu Music : Zelda Fairy's fountain", 40, 160, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Regle, "In-Game Music : Elden Ring theme, careless whisper ", 40, 180, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Regle, "megalovania, underwater mario, big blue F-zero", 40, 200, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Regle, "Used resources: ", 40, 260, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Regle, "Sound Effects : myinstants.com", 60, 300, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Regle, "Font : fonts.google.com", 60, 320, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Regle, "All images used were found on", 60, 340, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Regle, "the internet or drawn by anais rambaud", 60, 360, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Regle, "Use of SDL2 :", 60, 400, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Regle, "- Zestedesavoir la SDL", 60, 420, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Regle, "- lappweb in2p3 introduction c++ sommaire", 60, 440, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Regle, "- SDL2 wiki", 60, 460, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Regle, "- Wikilivres Programmation avec la SDl", 60, 480, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Regle, "- Openclassrooms SDL", 60, 500, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Regle, "- Youtube Formation Video C", 60, 520, 0, 0, 0, 255);
}

//Emilien
//Texte credits
//Francais
void afficherTexteCredits_Fr(SDL_Renderer *renderer, TTF_Font *maPolice_Petite){
    afficherTexte(renderer, maPolice_Petite, "Ce travail a ete realise par : ", 20, 120, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Petite, "Le groupe 3 : Croque Malloc ", 100, 220, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Petite, "LE ROUX Robin", 100, 290, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Petite, "WIATR Leon", 100, 330, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Petite, "MALZAHN Emilien", 100, 370, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Petite, "classe : PMP 2", 100, 420, 0, 0, 0, 255);       
    afficherTexte(renderer, maPolice_Petite, "graphisme : Anais Rambaud", 100, 480, 0, 0, 0, 255);         
}

//Emilien
//Anglais 
void afficherTexteCredits_En(SDL_Renderer *renderer, TTF_Font *maPolice_Petite){
    afficherTexte(renderer, maPolice_Petite, "This work was done by : ", 20, 120, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Petite, "Group 3 : Croque Malloc ", 100, 220, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Petite, "LE ROUX Robin", 100, 290, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Petite, "WIATR Leon", 100, 330, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Petite, "MALZAHN Emilien", 100, 370, 0, 0, 0, 255);
    afficherTexte(renderer, maPolice_Petite, "class : PMP 2", 100, 420, 0, 0, 0, 255);       
    afficherTexte(renderer, maPolice_Petite, "graphics : Anais Rambaud", 100, 480, 0, 0, 0, 255);         
}

//Emilien
//LA FONCTION DE DESSIN PRINCIPALE
void dessinerTout(Donnees *d) {

    SDL_SetRenderDrawBlendMode(d->renderer, SDL_BLENDMODE_BLEND); //Gere la transparence

    SDL_SetRenderDrawColor(d->renderer, 0, 0, 0, 255); //couleur de fond noir
    SDL_RenderClear(d->renderer); //Essentiel pour dessiner chaque frame

    int mx, my; 
    SDL_GetMouseState(&mx, &my); 
    SDL_Point mousePos = {mx, my};

    //Présentation
    if (d->etat_actuel == ETAT_PRESENTATION) {
        

        if (d->change_lang == 0){
            SDL_RenderCopy(d->renderer, d->image_presentation, NULL, NULL); //fond
            afficherTexte(d->renderer, d->maPolice, "CROQUE", 350, 20, 255, 69, 0, 255); //Ecriture
            afficherTexte(d->renderer, d->maPolice, "CAROTTE", 400, 110, 255, 69, 0, 255);
            if ((SDL_GetTicks() / 500) % 2 == 0) //Gere le temps pour le clignotement
                afficherTexte(d->renderer, d->maPolice_Petite, "Cliquer pour continuer", 150, 530, 0, 0, 0, 255);       
        }
        else if (d->change_lang == 1){
            SDL_RenderCopy(d->renderer, d->image_presentation_2, NULL, NULL); //fond
            afficherTexte(d->renderer, d->maPolice, "FUNNY", 350, 20, 255, 69, 0, 255); //Ecriture
            afficherTexte(d->renderer, d->maPolice, "BUNNY", 400, 110, 255, 69, 0, 255);
            if ((SDL_GetTicks() / 500) % 2 == 0) //Gere le temps pour le clignotement
                afficherTexte(d->renderer, d->maPolice_Petite, "Click to continue", 220, 530, 0, 0, 0, 255); 
        }
    }

    //Menu
    else if (d->etat_actuel == ETAT_MENU) {

        //Change le curseur : main si on est sur le bouton, fleche sinon
        if (SDL_PointInRect(&mousePos, &d->bouton_jouer) || SDL_PointInRect(&mousePos, &d->bouton_parametre) || SDL_PointInRect(&mousePos, &d->bouton_credit) || SDL_PointInRect(&mousePos, &d->bouton_quitter) || SDL_PointInRect(&mousePos, &d->bouton_fleche_retour)) 
            SDL_SetCursor(d->curseur_main);
        else 
            SDL_SetCursor(d->curseur_fleche);


        SDL_RenderCopy(d->renderer, d->image_menu, NULL, NULL); //image menu
        SDL_RenderCopy(d->renderer, d->image_menu_fleche, NULL, &d->bouton_fleche_retour); //Image fleche en arriere
        SDL_RenderCopy(d->renderer, d->image_menu_bois, NULL, &d->menu_bois); //Image arriere plan bois
        afficherTexte(d->renderer, d->maPolice_Petite, "MENU", 355, 60, 0, 0, 0, 255);

        // Boutons
        //Français
        if (d->change_lang == 0){
            //Jouer
            Ombre(mousePos, d->renderer, d->bouton_jouer);
            afficherTexte(d->renderer, d->maPolice_Petite, "JOUER", d->bouton_jouer.x + 68, d->bouton_jouer.y + 30, 0, 0, 0, 255);
            //Parametre
            Ombre(mousePos, d->renderer, d->bouton_parametre);
            afficherTexte(d->renderer, d->maPolice_Petite_2, "PARAMETRES", d->bouton_parametre.x + 18, d->bouton_parametre.y + 30, 0, 0, 0, 255);
            //Credits
            Ombre(mousePos, d->renderer, d->bouton_credit);
            afficherTexte(d->renderer, d->maPolice_Petite, "CREDITS", d->bouton_credit.x + 50, d->bouton_credit.y + 30, 0, 0, 0, 255);
            //Quitter
            Ombre(mousePos, d->renderer, d->bouton_quitter);
            afficherTexte(d->renderer, d->maPolice_Petite, "QUITTER", d->bouton_quitter.x + 50, d->bouton_quitter.y + 30, 0, 0, 0, 255);
        }
        //Anglais
        else if (d->change_lang == 1){
            //Jouer
            Ombre(mousePos, d->renderer, d->bouton_jouer);
            afficherTexte(d->renderer, d->maPolice_Petite, "Play", d->bouton_jouer.x + 80, d->bouton_jouer.y + 30, 0, 0, 0, 255);
            //Parametre
            Ombre(mousePos, d->renderer, d->bouton_parametre);
            afficherTexte(d->renderer, d->maPolice_Petite_2, "Settings", d->bouton_parametre.x + 60, d->bouton_parametre.y + 30, 0, 0, 0, 255);
            //Credits
            Ombre(mousePos, d->renderer, d->bouton_credit);
            afficherTexte(d->renderer, d->maPolice_Petite, "CREDITS", d->bouton_credit.x + 50, d->bouton_credit.y + 30, 0, 0, 0, 255);
            //Quitter
            Ombre(mousePos, d->renderer, d->bouton_quitter);
            afficherTexte(d->renderer, d->maPolice_Petite, "Exit", d->bouton_quitter.x + 90, d->bouton_quitter.y + 30, 0, 0, 0, 255);
        }
    }
    //Parametre 
    else if (d->etat_actuel == ETAT_PARAMETRE){

        //Gestion des curseurs
        if (SDL_PointInRect(&mousePos, &d->bouton_regle) || SDL_PointInRect(&mousePos, &d->bouton_AI) || SDL_PointInRect(&mousePos, &d->bouton_affichage) || SDL_PointInRect(&mousePos, &d->bouton_son) || SDL_PointInRect(&mousePos, &d->bouton_fleche_retour) || SDL_PointInRect(&mousePos, &d->bouton_annexe)) 
            SDL_SetCursor(d->curseur_main);
        else 
            SDL_SetCursor(d->curseur_fleche);

        SDL_RenderCopy(d->renderer, d->image_cre_par, NULL, NULL); //fond 
        SDL_RenderCopy(d->renderer, d->image_menu_fleche, NULL, &d->bouton_fleche_retour); //Fleche retour 
        //Francais
        if (d->change_lang == 0){
            afficherTexte(d->renderer, d->maPolice, "Parametres", 200, 20, 0, 0, 0, 255);

            Ombre(mousePos, d->renderer, d->bouton_regle);
            afficherTexte(d->renderer, d->maPolice_Petite, "Regles", d->bouton_regle.x + 10, d->bouton_regle.y + 5, 0, 0, 0, 255);

            Ombre(mousePos, d->renderer, d->bouton_AI);
            afficherTexte(d->renderer, d->maPolice_Petite, "Difficultes ordinateur", d->bouton_AI.x + 10, d->bouton_AI.y + 5, 0, 0, 0, 255);

            Ombre(mousePos, d->renderer, d->bouton_affichage);
            afficherTexte(d->renderer, d->maPolice_Petite, "Affichage", d->bouton_affichage.x + 10, d->bouton_affichage.y + 5, 0, 0, 0, 255);

            Ombre(mousePos, d->renderer, d->bouton_son);
            afficherTexte(d->renderer, d->maPolice_Petite, "Son", d->bouton_son.x + 10, d->bouton_son.y + 5, 0, 0, 0, 255);

            Ombre(mousePos, d->renderer, d->bouton_langue);
            afficherTexte(d->renderer, d->maPolice_Petite, "Langue", d->bouton_langue.x + 10, d->bouton_langue.y + 5, 0, 0, 0, 255);

            Ombre(mousePos, d->renderer, d->bouton_annexe);
            afficherTexte(d->renderer, d->maPolice_Petite, "Annexes", d->bouton_annexe.x + 10, d->bouton_annexe.y + 5, 0, 0, 0, 255);
        }
        //Anglais
        else if (d->change_lang == 1){
            afficherTexte(d->renderer, d->maPolice, "Settings", 220, 20, 0, 0, 0, 255);

            Ombre(mousePos, d->renderer, d->bouton_regle);
            afficherTexte(d->renderer, d->maPolice_Petite, "Rules", d->bouton_regle.x + 10, d->bouton_regle.y + 5, 0, 0, 0, 255);

            Ombre(mousePos, d->renderer, d->bouton_AI);
            afficherTexte(d->renderer, d->maPolice_Petite, "Bot difficulty", d->bouton_AI.x + 10, d->bouton_AI.y + 5, 0, 0, 0, 255);

            Ombre(mousePos, d->renderer, d->bouton_affichage);
            afficherTexte(d->renderer, d->maPolice_Petite, "Display", d->bouton_affichage.x + 10, d->bouton_affichage.y + 5, 0, 0, 0, 255);

            Ombre(mousePos, d->renderer, d->bouton_son);
            afficherTexte(d->renderer, d->maPolice_Petite, "Sound", d->bouton_son.x + 10, d->bouton_son.y + 5, 0, 0, 0, 255);

            Ombre(mousePos, d->renderer, d->bouton_langue);
            afficherTexte(d->renderer, d->maPolice_Petite, "Language", d->bouton_langue.x + 10, d->bouton_langue.y + 5, 0, 0, 0, 255);

            Ombre(mousePos, d->renderer, d->bouton_annexe);
            afficherTexte(d->renderer, d->maPolice_Petite, "Extras", d->bouton_annexe.x + 10, d->bouton_annexe.y + 5, 0, 0, 0, 255);
        }
        
    }
    //Regle
    else if (d->etat_actuel == ETAT_REGLE){

        //Gestion des curseurs
        if (SDL_PointInRect(&mousePos, &d->bouton_fleche_retour)) 
            SDL_SetCursor(d->curseur_main);
        else 
            SDL_SetCursor(d->curseur_fleche);

        SDL_RenderCopy(d->renderer, d->image_cre_par, NULL, NULL); //Fond
        SDL_RenderCopy(d->renderer, d->image_menu_fleche, NULL, &d->bouton_fleche_retour); //Image fleche en arriere
        if (d->change_lang == 0){ //Francais 
            afficherTexte(d->renderer, d->maPolice, "Regles", 290, 20, 0, 0, 0, 255);
            afficherTexte(d->renderer, d->maPolice_Regle, "Une course de lapins completement folle pour 2 a 4 ", 20, 100, 0, 0, 0, 255);
            afficherTexte(d->renderer, d->maPolice_Regle, "joueurs de 5 a 99 ans ! Chaque joueur possede 4 lapins.", 20, 130, 0, 0, 0, 255);

            SDL_RenderCopy(d->renderer, d->image_carte_1, NULL, &d->icone_c1);
            SDL_RenderCopy(d->renderer, d->image_carte_2, NULL, &d->icone_c2);
            SDL_RenderCopy(d->renderer, d->image_carte_3, NULL, &d->icone_c3);
            afficherTexte(d->renderer,  d->maPolice_Regle, "Tire une carte pour avancer", 370, 220, 0, 0, 0, 255);

            SDL_RenderCopy(d->renderer, d->image_carte_4, NULL, &d->icone_c4);
            afficherTexte(d->renderer, d->maPolice_Regle, "Carte Carotte : Attention !", 150, 350, 0, 0, 0, 255);
            afficherTexte(d->renderer, d->maPolice_Regle, "Un trou s'ouvre aleatoirement.", 150, 390, 0, 0, 0, 255);

            SDL_RenderCopy(d->renderer, d->image_carotte_fin, NULL, &d->icone_c5);
            afficherTexte(d->renderer, d->maPolice_Regle, "Le premier au sommet gagne !", 150, 530, 0, 0, 0, 255);
        }
        else if (d->change_lang == 1){ //Anglais
            afficherTexte(d->renderer, d->maPolice, "Rules", 290, 20, 0, 0, 0, 255);
            afficherTexte(d->renderer, d->maPolice_Regle, "A totally crazy rabbit race for 2 to 4 players", 20, 100, 0, 0, 0, 255);
            afficherTexte(d->renderer, d->maPolice_Regle, "of 5 to 99 years old ! Each player has 4 rabbits.", 20, 130, 0, 0, 0, 255);

            SDL_RenderCopy(d->renderer, d->image_carte_1, NULL, &d->icone_c1);
            SDL_RenderCopy(d->renderer, d->image_carte_2, NULL, &d->icone_c2);
            SDL_RenderCopy(d->renderer, d->image_carte_3, NULL, &d->icone_c3);
            afficherTexte(d->renderer,  d->maPolice_Regle, "Draw a card to move", 370, 220, 0, 0, 0, 255);

            SDL_RenderCopy(d->renderer, d->image_carte_4, NULL, &d->icone_c4);
            afficherTexte(d->renderer, d->maPolice_Regle, "Carrot Card : Watch out", 150, 350, 0, 0, 0, 255);
            afficherTexte(d->renderer, d->maPolice_Regle, "A hole opens randomly.", 150, 390, 0, 0, 0, 255);

            SDL_RenderCopy(d->renderer, d->image_carotte_fin, NULL, &d->icone_c5);
            afficherTexte(d->renderer, d->maPolice_Regle, "the first to the top wins !", 150, 530, 0, 0, 0, 255);
        }
        
    }
    //Difficulté ordi
    else if (d->etat_actuel == ETAT_AI){

        //Gestion des curseurs
        if (SDL_PointInRect(&mousePos, &d->bouton_fleche_retour) || SDL_PointInRect(&mousePos, &d->bouton_ia_facile) || SDL_PointInRect(&mousePos, &d->bouton_ia_intermediaire) || SDL_PointInRect(&mousePos, &d->bouton_ia_difficile)) 
            SDL_SetCursor(d->curseur_main);
        else 
            SDL_SetCursor(d->curseur_fleche);

        SDL_RenderCopy(d->renderer, d->image_cre_par, NULL, NULL);
        SDL_RenderCopy(d->renderer, d->image_menu_fleche, NULL, &d->bouton_fleche_retour);
        if (d->change_lang == 0){ //Francais 
            afficherTexte(d->renderer, d->maPolice, "Difficultes ordi", 130, 20, 0, 0, 0, 255);

            //Affichage en direct des themes
            if (d->difficulte_ia == 1) 
                afficherTexte(d->renderer, d->maPolice_Regle, "Niveau actuel : Facile", 220, 120, 0, 0, 0, 255);
            if (d->difficulte_ia == 2)
                afficherTexte(d->renderer, d->maPolice_Regle, "Niveau actuel : Intermediaire", 220, 120, 0, 0, 0, 255);
            if (d->difficulte_ia == 3)
                afficherTexte(d->renderer, d->maPolice_Regle, "Niveau actuel : Expert", 220, 120, 0, 0, 0, 255);

            Ombre(mousePos, d->renderer, d->bouton_ia_facile);
            afficherTexte(d->renderer, d->maPolice_Petite, "facile", d->bouton_ia_facile.x + 10, d->bouton_ia_facile.y + 5, 0, 0, 0, 255);
            SDL_RenderCopy(d->renderer, d->image_lapin_robot_1, NULL, &d->rec_image_ia_1);

            Ombre(mousePos, d->renderer, d->bouton_ia_intermediaire);
            afficherTexte(d->renderer, d->maPolice_Petite, "intermediaire", d->bouton_ia_intermediaire.x + 10, d->bouton_ia_intermediaire.y + 5, 0, 0, 0, 255);
            SDL_RenderCopy(d->renderer, d->image_lapin_robot_2, NULL, &d->rec_image_ia_2);

            Ombre(mousePos, d->renderer, d->bouton_ia_difficile);
            afficherTexte(d->renderer, d->maPolice_Petite, "expert", d->bouton_ia_difficile.x + 10, d->bouton_ia_difficile.y + 5, 0, 0, 0, 255);
            SDL_RenderCopy(d->renderer, d->image_lapin_robot_3, NULL, &d->rec_image_ia_3);
        }
        if (d->change_lang == 1){ //Anglais
            afficherTexte(d->renderer, d->maPolice, "Bot difficulty", 130, 20, 0, 0, 0, 255);

            //Affichage en direct des themes
            if (d->difficulte_ia == 1) 
                afficherTexte(d->renderer, d->maPolice_Regle, "Current level : Easy", 220, 120, 0, 0, 0, 255);
            if (d->difficulte_ia == 2)
                afficherTexte(d->renderer, d->maPolice_Regle, "Current level : Medium", 220, 120, 0, 0, 0, 255);
            if (d->difficulte_ia == 3)
                afficherTexte(d->renderer, d->maPolice_Regle, "Current level : Hard", 220, 120, 0, 0, 0, 255);

            Ombre(mousePos, d->renderer, d->bouton_ia_facile);
            afficherTexte(d->renderer, d->maPolice_Petite, "easy", d->bouton_ia_facile.x + 10, d->bouton_ia_facile.y + 5, 0, 0, 0, 255);
            SDL_RenderCopy(d->renderer, d->image_lapin_robot_1, NULL, &d->rec_image_ia_1);

            Ombre(mousePos, d->renderer, d->bouton_ia_intermediaire);
            afficherTexte(d->renderer, d->maPolice_Petite, "medium", d->bouton_ia_intermediaire.x + 50, d->bouton_ia_intermediaire.y + 5, 0, 0, 0, 255);
            SDL_RenderCopy(d->renderer, d->image_lapin_robot_2, NULL, &d->rec_image_ia_2);

            Ombre(mousePos, d->renderer, d->bouton_ia_difficile);
            afficherTexte(d->renderer, d->maPolice_Petite, "hard", d->bouton_ia_difficile.x + 10, d->bouton_ia_difficile.y + 5, 0, 0, 0, 255);
            SDL_RenderCopy(d->renderer, d->image_lapin_robot_3, NULL, &d->rec_image_ia_3);
        }
       
        
    }
    //Affichage
    else if (d->etat_actuel == ETAT_AFFICHAGE){

        //Gestion des curseurs
        if (SDL_PointInRect(&mousePos, &d->bouton_fleche_retour) || SDL_PointInRect(&mousePos, &d->bouton_theme_prairie) || SDL_PointInRect(&mousePos, &d->bouton_theme_galaxie) || SDL_PointInRect(&mousePos, &d->bouton_theme_amour) || SDL_PointInRect(&mousePos, &d->bouton_theme_aquatique) || SDL_PointInRect(&mousePos, &d->bouton_theme_apocalypse)) 
            SDL_SetCursor(d->curseur_main);
        else 
            SDL_SetCursor(d->curseur_fleche);

        SDL_RenderCopy(d->renderer, d->image_cre_par, NULL, NULL);
        SDL_RenderCopy(d->renderer, d->image_menu_fleche, NULL, &d->bouton_fleche_retour);


        if (d->change_lang == 0){
            afficherTexte(d->renderer, d->maPolice, "Affichage", 240, 20, 0, 0, 0, 255); 
            //Affichage en direct des themes
            if (d->choix_affichage == 1) 
                afficherTexte(d->renderer, d->maPolice_Regle, "Theme actuel : Theme Prairie", 180, 120, 0, 0, 0, 255);
            if (d->choix_affichage == 2)
                afficherTexte(d->renderer, d->maPolice_Regle, "Theme actuel : Theme Galaxie", 180, 120, 0, 0, 0, 255);
            if (d->choix_affichage == 3)
                afficherTexte(d->renderer, d->maPolice_Regle, "Theme actuel : Theme Aquatique", 180, 120, 0, 0, 0, 255);
            if (d->choix_affichage == 4)
                afficherTexte(d->renderer, d->maPolice_Regle, "Theme actuel : Theme Amour", 180, 120, 0, 0, 0, 255);
            if (d->choix_affichage == 5)
                afficherTexte(d->renderer, d->maPolice_Regle, "Theme actuel : Theme Apocalypse", 180, 120, 0, 0, 0, 255);
            if (d->choix_affichage == 6)
                afficherTexte(d->renderer, d->maPolice_Regle, "Theme actuel : Theme Phelma", 180, 120, 0, 0, 0, 255);  
            
               

            //Gestion dessin bouton theme
            Ombre(mousePos, d->renderer, d->bouton_theme_prairie);
            afficherTexte(d->renderer, d->maPolice_Petite, "Prairie", d->bouton_theme_prairie.x + 10, d->bouton_theme_prairie.y + 5, 0, 0, 0, 255);

            Ombre(mousePos, d->renderer, d->bouton_theme_galaxie);
            afficherTexte(d->renderer, d->maPolice_Petite, "Galaxie", d->bouton_theme_galaxie.x + 10, d->bouton_theme_galaxie.y + 5, 0, 0, 0, 255);

            Ombre(mousePos, d->renderer, d->bouton_theme_aquatique);
            afficherTexte(d->renderer, d->maPolice_Petite, "Aquatique", d->bouton_theme_aquatique.x + 10, d->bouton_theme_aquatique.y + 5, 0, 0, 0, 255);

            Ombre(mousePos, d->renderer, d->bouton_theme_amour);
            afficherTexte(d->renderer, d->maPolice_Petite, "Amour", d->bouton_theme_amour.x + 10, d->bouton_theme_amour.y + 5, 0, 0, 0, 255);

            Ombre(mousePos, d->renderer, d->bouton_theme_apocalypse);
            afficherTexte(d->renderer, d->maPolice_Petite, "Apocalypse", d->bouton_theme_apocalypse.x + 10, d->bouton_theme_apocalypse.y + 5, 0, 0, 0, 255);
        }

        else if (d->change_lang == 1){
            afficherTexte(d->renderer, d->maPolice, "Display", 250, 20, 0, 0, 0, 255); 
            //Affichage en direct des themes
            if (d->choix_affichage == 1) 
                afficherTexte(d->renderer, d->maPolice_Regle, "Current Theme : Meadow", 220, 120, 0, 0, 0, 255);
            if (d->choix_affichage == 2)
                afficherTexte(d->renderer, d->maPolice_Regle, "Current Theme : Galaxy", 220, 120, 0, 0, 0, 255);
            if (d->choix_affichage == 3)
                afficherTexte(d->renderer, d->maPolice_Regle, "Current Theme : Aquatic", 220, 120, 0, 0, 0, 255);
            if (d->choix_affichage == 4)
                afficherTexte(d->renderer, d->maPolice_Regle, "Current Theme  : Love", 220, 120, 0, 0, 0, 255);
            if (d->choix_affichage == 5)
                afficherTexte(d->renderer, d->maPolice_Regle, "Current theme : Apocalypse", 220, 120, 0, 0, 0, 255);
            if (d->choix_affichage == 6)
                afficherTexte(d->renderer, d->maPolice_Regle, "Current theme : Phelma", 220, 120, 0, 0, 0, 255);


            //Gestion dessin bouton theme
            Ombre(mousePos, d->renderer, d->bouton_theme_prairie);
            afficherTexte(d->renderer, d->maPolice_Petite, "Meadow", d->bouton_theme_prairie.x + 10, d->bouton_theme_prairie.y + 5, 0, 0, 0, 255);

            Ombre(mousePos, d->renderer, d->bouton_theme_galaxie);
            afficherTexte(d->renderer, d->maPolice_Petite, "Galaxy", d->bouton_theme_galaxie.x + 15, d->bouton_theme_galaxie.y + 5, 0, 0, 0, 255);

            Ombre(mousePos, d->renderer, d->bouton_theme_aquatique);
            afficherTexte(d->renderer, d->maPolice_Petite, "Aquatic", d->bouton_theme_aquatique.x + 40, d->bouton_theme_aquatique.y + 5, 0, 0, 0, 255);

            Ombre(mousePos, d->renderer, d->bouton_theme_amour);
            afficherTexte(d->renderer, d->maPolice_Petite, "Love", d->bouton_theme_amour.x + 25, d->bouton_theme_amour.y + 5, 0, 0, 0, 255);

            Ombre(mousePos, d->renderer, d->bouton_theme_apocalypse);
            afficherTexte(d->renderer, d->maPolice_Petite, "Apocalypse", d->bouton_theme_apocalypse.x + 10, d->bouton_theme_apocalypse.y + 5, 0, 0, 0, 255);
        }

        if (d->deja_phelma == 1) {

            SDL_Rect rec_secret = {100, 105, 600, 55};
            SDL_SetRenderDrawColor(d->renderer, 0, 0, 0, 150); 
            SDL_RenderFillRect(d->renderer, &rec_secret);

            if (d->change_lang == 0)
                afficherTexte(d->renderer, d->maPolice_Petite, "Secret Phelma debloque !", 120, 110, 255, 215, 0, 255);
            else 
                afficherTexte(d->renderer, d->maPolice_Petite, "Secret Phelma unlocked !", 120, 110, 255, 215, 0, 255);
        }
        
    
    }
    //Gestion du son
    else if (d->etat_actuel == ETAT_SON){

        //Gestion curseur
        if (SDL_PointInRect(&mousePos, &d->bouton_fleche_retour) || SDL_PointInRect(&mousePos, &d->barre_son) || SDL_PointInRect(&mousePos, &d->curseur_son) || SDL_PointInRect(&mousePos, &d->bouton_bruitage)) 
            SDL_SetCursor(d->curseur_main);
        else 
            SDL_SetCursor(d->curseur_fleche);
        //Fond
        SDL_RenderCopy(d->renderer, d->image_cre_par, NULL, NULL);
        SDL_RenderCopy(d->renderer, d->image_menu_fleche, NULL, &d->bouton_fleche_retour);

        if (d->change_lang == 0)
            afficherTexte(d->renderer, d->maPolice, "Son", 330, 20, 0, 0, 0, 255);
        else if (d->change_lang == 1)
            afficherTexte(d->renderer, d->maPolice, "Sound", 290, 20, 0, 0, 0, 255);
        


        // Barre son
        SDL_SetRenderDrawColor(d->renderer, 200, 0, 0, 255); 
        SDL_RenderFillRect(d->renderer, &d->barre_son);

        int largeur_remplie = (d->volume * d->barre_son.w) / 128; //Conversion longueur pixel en son
        SDL_Rect barre_remplie = {d->barre_son.x, d->barre_son.y, largeur_remplie, d->barre_son.h};
        SDL_SetRenderDrawColor(d->renderer, 0, 100, 0, 255); 
        SDL_RenderFillRect(d->renderer, &barre_remplie);
        
        d->curseur_son.x = d->barre_son.x + largeur_remplie - (d->curseur_son.w / 2);
        d->curseur_son.y = d->barre_son.y - (d->curseur_son.h / 2) + (d->barre_son.h / 2);

        SDL_SetRenderDrawColor(d->renderer, 0, 0, 0, 255);
        SDL_RenderFillRect(d->renderer, &d->curseur_son);

        // Bouton Bruitages
        Ombre(mousePos, d->renderer, d->bouton_bruitage);

        if (d->change_lang == 0){
            if (d->bruitages_actifs == 1) 
                afficherTexte(d->renderer, d->maPolice_Petite, "Bruitages : OUI", d->bouton_bruitage.x + 20, d->bouton_bruitage.y + 10, 0, 100, 0, 255);
            else 
                afficherTexte(d->renderer, d->maPolice_Petite, "Bruitages : NON", d->bouton_bruitage.x + 20, d->bouton_bruitage.y + 10, 200, 0, 0, 255); 
        }
        else if (d->change_lang == 1){
            if (d->bruitages_actifs == 1) 
                afficherTexte(d->renderer, d->maPolice_Petite, "Sound effects : YES", d->bouton_bruitage.x + 20, d->bouton_bruitage.y + 10, 0, 100, 0, 255);
            else 
                afficherTexte(d->renderer, d->maPolice_Petite, "Sound effects : NO", d->bouton_bruitage.x + 20, d->bouton_bruitage.y + 10, 200, 0, 0, 255); 
        }

    }

    //Langue
    else if (d->etat_actuel == ETAT_LANGUE){
        //Gestion des curseurs
        if (SDL_PointInRect(&mousePos, &d->bouton_fleche_retour) || SDL_PointInRect(&mousePos, &d->bouton_langue_fr) || SDL_PointInRect(&mousePos, &d->bouton_langue_en)) 
            SDL_SetCursor(d->curseur_main);
        else 
            SDL_SetCursor(d->curseur_fleche);

        

        SDL_RenderCopy(d->renderer, d->image_cre_par, NULL, NULL); //image fond
        SDL_RenderCopy(d->renderer, d->image_menu_fleche, NULL, &d->bouton_fleche_retour); //Image fleche retour 

        Ombre(mousePos, d->renderer, d->bouton_langue_fr);
        Ombre(mousePos, d->renderer, d->bouton_langue_en);

        if (d->change_lang == 0){
            afficherTexte(d->renderer, d->maPolice, "Langue", 250, 20, 0, 0, 0, 255); //La police d'ecriture n'accepte pas le "ç"
            afficherTexte(d->renderer, d->maPolice_Regle, "Langue actuelle : Francais", 200, 100, 0, 0, 0, 255);
            afficherTexte(d->renderer, d->maPolice_Petite, "Francais", d->bouton_langue_fr.x + 10, d->bouton_langue_fr.y + 5, 0, 0, 0, 255);
            afficherTexte(d->renderer, d->maPolice_Petite, "Anglais", d->bouton_langue_en.x + 10, d->bouton_langue_en.y + 5, 0, 0, 0, 255);
        }
        else if (d->change_lang == 1){
            afficherTexte(d->renderer, d->maPolice, "Language", 210, 20, 0, 0, 0, 255);
            afficherTexte(d->renderer, d->maPolice_Regle, "Current language : English", 200, 100, 0, 0, 0, 255);
            afficherTexte(d->renderer, d->maPolice_Petite, "French", d->bouton_langue_fr.x + 30, d->bouton_langue_fr.y + 5, 0, 0, 0, 255);
            afficherTexte(d->renderer, d->maPolice_Petite, "English", d->bouton_langue_en.x + 20, d->bouton_langue_en.y + 5, 0, 0, 0, 255);
        }
    }

    //Annexe
    else if (d->etat_actuel == ETAT_ANNEXE){

        //Gestion des curseurs
        if (SDL_PointInRect(&mousePos, &d->bouton_fleche_retour)) 
            SDL_SetCursor(d->curseur_main);
        else 
            SDL_SetCursor(d->curseur_fleche);

        SDL_RenderCopy(d->renderer, d->image_cre_par, NULL, NULL); //image fond
        SDL_RenderCopy(d->renderer, d->image_menu_fleche, NULL, &d->bouton_fleche_retour); //Image fleche retour 
        if (d->change_lang == 0){
            afficherTexte(d->renderer, d->maPolice, "Annexes", 250, 20, 0, 0, 0, 255);
            afficherTexteAnnexe_Fr(d->renderer, d->maPolice_Regle); //tous les textes des annexes
        }
        else if (d->change_lang == 1){
            afficherTexte(d->renderer, d->maPolice, "Extras", 250, 20, 0, 0, 0, 255);
            afficherTexteAnnexe_En(d->renderer, d->maPolice_Regle); //tous les textes des annexes
        }
        
    }
    //Credits
    else if (d->etat_actuel == ETAT_CREDIT){

        //Gestion des curseurs
        if (SDL_PointInRect(&mousePos, &d->bouton_fleche_retour)) 
            SDL_SetCursor(d->curseur_main);
        else 
            SDL_SetCursor(d->curseur_fleche);

        SDL_RenderCopy(d->renderer, d->image_cre_par, NULL, NULL);
        SDL_RenderCopy(d->renderer, d->image_menu_fleche, NULL, &d->bouton_fleche_retour);
        
        if (d->change_lang == 0){
            afficherTexte(d->renderer, d->maPolice, "Credits", 270, 20, 0, 0, 0, 255);
            afficherTexteCredits_Fr(d->renderer, d->maPolice_Petite);
        }
        else if (d->change_lang == 1){
            afficherTexte(d->renderer, d->maPolice, "Credits", 270, 20, 0, 0, 0, 255);
            afficherTexteCredits_En(d->renderer, d->maPolice_Petite);
        }
        
    }
    //Choix joueur
    else if(d->etat_actuel == ETAT_CHOIX_NB_JOUEUR){

        //Gestion des curseurs
        if (SDL_PointInRect(&mousePos, &d->bouton_fleche_retour) || SDL_PointInRect(&mousePos, &d->bouton_joueur_1) ||SDL_PointInRect(&mousePos, &d->bouton_joueur_2) ||SDL_PointInRect(&mousePos, &d->bouton_joueur_3) ||SDL_PointInRect(&mousePos, &d->bouton_joueur_4)) 
            SDL_SetCursor(d->curseur_main);
        else 
            SDL_SetCursor(d->curseur_fleche);
        //Affichage different selon le theme choisi
        if (d->choix_affichage == 1)
            SDL_RenderCopy(d->renderer, d->image_fond_choix_1, NULL, NULL);
        if (d->choix_affichage == 2)
           SDL_RenderCopy(d->renderer, d->image_fond_choix_2, NULL, NULL);
        if (d->choix_affichage == 3)
            SDL_RenderCopy(d->renderer, d->image_fond_choix_3, NULL, NULL);
        if (d->choix_affichage == 4)
            SDL_RenderCopy(d->renderer, d->image_fond_choix_4, NULL, NULL);
        if (d->choix_affichage == 5)
            SDL_RenderCopy(d->renderer, d->image_fond_choix_5, NULL, NULL);
        if (d->choix_affichage == 6)
            SDL_RenderCopy(d->renderer, d->image_fond_choix_6, NULL, NULL);
        //Fleche retour
        SDL_RenderCopy(d->renderer, d->image_menu_fleche, NULL, &d->bouton_fleche_retour);

        if (d->change_lang == 0){
            afficherTexte(d->renderer, d->maPolice, "Participants", 180, 20, 0, 0, 0, 255);
            afficherTexte(d->renderer, d->maPolice_Petite, "Combien de vraies personnes ?", 100, 100, 0, 0, 0, 255);
            afficherTexte(d->renderer, d->maPolice_Petite, "1 joueur", d->bouton_joueur_1.x + 10, d->bouton_joueur_1.y + 5, 0, 0, 0, 255);
            afficherTexte(d->renderer, d->maPolice_Petite, "2 joueurs", d->bouton_joueur_2.x + 10, d->bouton_joueur_2.y + 5, 0, 0, 0, 255);
            afficherTexte(d->renderer, d->maPolice_Petite, "3 joueurs", d->bouton_joueur_3.x + 10, d->bouton_joueur_3.y + 5, 0, 0, 0, 255);
            afficherTexte(d->renderer, d->maPolice_Petite, "4 joueurs", d->bouton_joueur_4.x + 10, d->bouton_joueur_4.y + 5, 0, 0, 0, 255);
        }

        else if (d->change_lang == 1){
            afficherTexte(d->renderer, d->maPolice, "Players", 250, 20, 0, 0, 0, 255);
            afficherTexte(d->renderer, d->maPolice_Petite, "How many human players ?", 100, 100, 0, 0, 0, 255);
            afficherTexte(d->renderer, d->maPolice_Petite, "1 player", d->bouton_joueur_1.x + 10, d->bouton_joueur_1.y + 5, 0, 0, 0, 255);
            afficherTexte(d->renderer, d->maPolice_Petite, "2 players", d->bouton_joueur_2.x + 10, d->bouton_joueur_2.y + 5, 0, 0, 0, 255);
            afficherTexte(d->renderer, d->maPolice_Petite, "3 players", d->bouton_joueur_3.x + 10, d->bouton_joueur_3.y + 5, 0, 0, 0, 255);
            afficherTexte(d->renderer, d->maPolice_Petite, "4 players", d->bouton_joueur_4.x + 10, d->bouton_joueur_4.y + 5, 0, 0, 0, 255);
        }
        
        //1 joueur
        Ombre(mousePos, d->renderer, d->bouton_joueur_1);
        
        SDL_RenderCopy(d->renderer, d->image_lapin_ind_1, NULL, &d->rec_lapin_1_1);
        //2 joeuurs
        Ombre(mousePos, d->renderer, d->bouton_joueur_2);
        
        SDL_RenderCopy(d->renderer, d->image_lapin_ind_1, NULL, &d->rec_lapin_2_1);
        SDL_RenderCopy(d->renderer, d->image_lapin_ind_2, NULL, &d->rec_lapin_2_2);
        //3 joueurs
        Ombre(mousePos, d->renderer, d->bouton_joueur_3);
        
        SDL_RenderCopy(d->renderer, d->image_lapin_ind_1, NULL, &d->rec_lapin_3_1);
        SDL_RenderCopy(d->renderer, d->image_lapin_ind_2, NULL, &d->rec_lapin_3_2);
        SDL_RenderCopy(d->renderer, d->image_lapin_ind_3, NULL, &d->rec_lapin_3_3);
        //4 joueurs
        Ombre(mousePos, d->renderer, d->bouton_joueur_4);
        
        SDL_RenderCopy(d->renderer, d->image_lapin_ind_1, NULL, &d->rec_lapin_4_1);
        SDL_RenderCopy(d->renderer, d->image_lapin_ind_2, NULL, &d->rec_lapin_4_2);
        SDL_RenderCopy(d->renderer, d->image_lapin_ind_3, NULL, &d->rec_lapin_4_3);
        SDL_RenderCopy(d->renderer, d->image_lapin_ind_4, NULL, &d->rec_lapin_4_4);
    }
    //Choix nombre d'IA
    else if(d->etat_actuel == ETAT_CHOIX_NB_ORDI){
        //Gestion des curseurs
        if (SDL_PointInRect(&mousePos, &d->bouton_fleche_retour) || SDL_PointInRect(&mousePos, &d->bouton_ia_1) ||SDL_PointInRect(&mousePos, &d->bouton_ia_2) ||SDL_PointInRect(&mousePos, &d->bouton_ia_3) ||SDL_PointInRect(&mousePos, &d->bouton_ia_0)) 
            SDL_SetCursor(d->curseur_main);
        else 
            SDL_SetCursor(d->curseur_fleche);

        if (d->choix_affichage == 1)
            SDL_RenderCopy(d->renderer, d->image_fond_choix_1, NULL, NULL);
        if (d->choix_affichage == 2)
           SDL_RenderCopy(d->renderer, d->image_fond_choix_2, NULL, NULL);
        if (d->choix_affichage == 3)
            SDL_RenderCopy(d->renderer, d->image_fond_choix_3, NULL, NULL);
        if (d->choix_affichage == 4)
            SDL_RenderCopy(d->renderer, d->image_fond_choix_4, NULL, NULL);
        if (d->choix_affichage == 5)
            SDL_RenderCopy(d->renderer, d->image_fond_choix_5, NULL, NULL);
        if (d->choix_affichage == 6)
            SDL_RenderCopy(d->renderer, d->image_fond_choix_6, NULL, NULL);
        //Fond
        SDL_RenderCopy(d->renderer, d->image_menu_fleche, NULL, &d->bouton_fleche_retour);
        if (d->change_lang == 0){
            afficherTexte(d->renderer, d->maPolice, "ADVERSAIRES", 180, 20, 0, 0, 0, 255);
            afficherTexte(d->renderer, d->maPolice_Petite, "Contre combien d'ordinateurs ?", 80, 100, 0, 0, 0, 255);
        }
        else if (d->change_lang == 1){
            afficherTexte(d->renderer, d->maPolice, "OPPONENTS", 220, 20, 0, 0, 0, 255);
            afficherTexte(d->renderer, d->maPolice_Petite, "Against how many bots ?", 140, 100, 0, 0, 0, 255);
        }
        //Gestion de tous les cas entre "vrai" joueur et ordi
        if (d->nb_humains == 1){
            if (d->change_lang == 0){
                afficherTexte(d->renderer, d->maPolice_Petite, "1 ordi", d->bouton_ia_1.x + 10, d->bouton_ia_1.y + 5, 0, 0, 0, 255);
                afficherTexte(d->renderer, d->maPolice_Petite, "2 ordis", d->bouton_ia_2.x + 10, d->bouton_ia_2.y + 5, 0, 0, 0, 255);
                afficherTexte(d->renderer, d->maPolice_Petite, "3 ordis", d->bouton_ia_3.x + 10, d->bouton_ia_3.y + 5, 0, 0, 0, 255);
            }
            else if (d->change_lang == 1){
                afficherTexte(d->renderer, d->maPolice_Petite, "1 bot", d->bouton_ia_1.x + 10, d->bouton_ia_1.y + 5, 0, 0, 0, 255);
                afficherTexte(d->renderer, d->maPolice_Petite, "2 bots", d->bouton_ia_2.x + 10, d->bouton_ia_2.y + 5, 0, 0, 0, 255);
                afficherTexte(d->renderer, d->maPolice_Petite, "3 bots", d->bouton_ia_3.x + 10, d->bouton_ia_3.y + 5, 0, 0, 0, 255);
            }
            
            Ombre(mousePos, d->renderer, d->bouton_ia_1);
            
            if (d->difficulte_ia == 1)
                SDL_RenderCopy(d->renderer, d->image_lapin_robot_1, NULL, &d->rec_lapin_2_1);
            else if (d->difficulte_ia == 2)
                SDL_RenderCopy(d->renderer, d->image_lapin_robot_2, NULL, &d->rec_lapin_2_1);
            else if (d->difficulte_ia == 3)
                SDL_RenderCopy(d->renderer, d->image_lapin_robot_3, NULL, &d->rec_lapin_2_1);
           
            Ombre(mousePos, d->renderer, d->bouton_ia_2);

            if (d->difficulte_ia == 1){
                SDL_RenderCopy(d->renderer, d->image_lapin_robot_1, NULL, &d->rec_lapin_3_1);
                SDL_RenderCopy(d->renderer, d->image_lapin_robot_1, NULL, &d->rec_lapin_3_2);
            }
            else if (d->difficulte_ia == 2){
                SDL_RenderCopy(d->renderer, d->image_lapin_robot_2, NULL, &d->rec_lapin_3_1);
                SDL_RenderCopy(d->renderer, d->image_lapin_robot_2, NULL, &d->rec_lapin_3_2);
            }
            else if (d->difficulte_ia == 3){
                SDL_RenderCopy(d->renderer, d->image_lapin_robot_3, NULL, &d->rec_lapin_3_1);
                SDL_RenderCopy(d->renderer, d->image_lapin_robot_3, NULL, &d->rec_lapin_3_2);
            }

            Ombre(mousePos, d->renderer, d->bouton_ia_3);
            
            if (d->difficulte_ia == 1){
            SDL_RenderCopy(d->renderer, d->image_lapin_robot_1, NULL, &d->rec_lapin_4_1);
            SDL_RenderCopy(d->renderer, d->image_lapin_robot_1, NULL, &d->rec_lapin_4_2);
            SDL_RenderCopy(d->renderer, d->image_lapin_robot_1, NULL, &d->rec_lapin_4_3);
            }
            else if (d->difficulte_ia == 2){
                SDL_RenderCopy(d->renderer, d->image_lapin_robot_2, NULL, &d->rec_lapin_4_1);
                SDL_RenderCopy(d->renderer, d->image_lapin_robot_2, NULL, &d->rec_lapin_4_2);
                SDL_RenderCopy(d->renderer, d->image_lapin_robot_2, NULL, &d->rec_lapin_4_3);
            }
            else if (d->difficulte_ia == 3){
                SDL_RenderCopy(d->renderer, d->image_lapin_robot_3, NULL, &d->rec_lapin_4_1);
                SDL_RenderCopy(d->renderer, d->image_lapin_robot_3, NULL, &d->rec_lapin_4_2);
                SDL_RenderCopy(d->renderer, d->image_lapin_robot_3, NULL, &d->rec_lapin_4_3);
            }
        }

        else if (d->nb_humains == 2){
            
            if (d->change_lang == 0){
                afficherTexte(d->renderer, d->maPolice_Petite, "0 ordi", d->bouton_ia_0.x + 10, d->bouton_ia_0.y + 5, 0, 0, 0, 255);
                afficherTexte(d->renderer, d->maPolice_Petite, "1 ordi", d->bouton_ia_1.x + 10, d->bouton_ia_1.y + 5, 0, 0, 0, 255);
                afficherTexte(d->renderer, d->maPolice_Petite, "2 ordis", d->bouton_ia_2.x + 10, d->bouton_ia_2.y + 5, 0, 0, 0, 255);
            }
            else if (d->change_lang == 1){
                afficherTexte(d->renderer, d->maPolice_Petite, "0 bot", d->bouton_ia_0.x + 10, d->bouton_ia_0.y + 5, 0, 0, 0, 255);
                afficherTexte(d->renderer, d->maPolice_Petite, "1 bot", d->bouton_ia_1.x + 10, d->bouton_ia_1.y + 5, 0, 0, 0, 255);
                afficherTexte(d->renderer, d->maPolice_Petite, "2 bots", d->bouton_ia_2.x + 10, d->bouton_ia_2.y + 5, 0, 0, 0, 255);
            }

            Ombre(mousePos, d->renderer, d->bouton_ia_0);

            Ombre(mousePos, d->renderer, d->bouton_ia_1);
            
            if (d->difficulte_ia == 1)
                SDL_RenderCopy(d->renderer, d->image_lapin_robot_1, NULL, &d->rec_lapin_2_1);
            else if (d->difficulte_ia == 2)
                SDL_RenderCopy(d->renderer, d->image_lapin_robot_2, NULL, &d->rec_lapin_2_1);
            else if (d->difficulte_ia == 3)
                SDL_RenderCopy(d->renderer, d->image_lapin_robot_3, NULL, &d->rec_lapin_2_1);
            
            Ombre(mousePos, d->renderer, d->bouton_ia_2);
            
            if (d->difficulte_ia == 1){
                SDL_RenderCopy(d->renderer, d->image_lapin_robot_1, NULL, &d->rec_lapin_3_1);
                SDL_RenderCopy(d->renderer, d->image_lapin_robot_1, NULL, &d->rec_lapin_3_2);
            }
            else if (d->difficulte_ia == 2){
                SDL_RenderCopy(d->renderer, d->image_lapin_robot_2, NULL, &d->rec_lapin_3_1);
                SDL_RenderCopy(d->renderer, d->image_lapin_robot_2, NULL, &d->rec_lapin_3_2);
            }
            else if (d->difficulte_ia == 3){
                SDL_RenderCopy(d->renderer, d->image_lapin_robot_3, NULL, &d->rec_lapin_3_1);
                SDL_RenderCopy(d->renderer, d->image_lapin_robot_3, NULL, &d->rec_lapin_3_2);
            }
        }

        else {
            if (d->change_lang == 0){
                afficherTexte(d->renderer, d->maPolice_Petite, "0 ordi", d->bouton_ia_0.x + 10, d->bouton_ia_0.y + 5, 0, 0, 0, 255);
                afficherTexte(d->renderer, d->maPolice_Petite, "1 ordi", d->bouton_ia_1.x + 10, d->bouton_ia_1.y + 5, 0, 0, 0, 255);
            }
            else if (d->change_lang == 1){
                afficherTexte(d->renderer, d->maPolice_Petite, "0 bot", d->bouton_ia_0.x + 10, d->bouton_ia_0.y + 5, 0, 0, 0, 255);
                afficherTexte(d->renderer, d->maPolice_Petite, "1 bot", d->bouton_ia_1.x + 10, d->bouton_ia_1.y + 5, 0, 0, 0, 255);
            }

            Ombre(mousePos, d->renderer, d->bouton_ia_0);
           
            Ombre(mousePos, d->renderer, d->bouton_ia_1);
            
            if (d->difficulte_ia == 1)
                SDL_RenderCopy(d->renderer, d->image_lapin_robot_1, NULL, &d->rec_lapin_2_1);
            else if (d->difficulte_ia == 2)
                SDL_RenderCopy(d->renderer, d->image_lapin_robot_2, NULL, &d->rec_lapin_2_1);
            else if (d->difficulte_ia == 3)
                SDL_RenderCopy(d->renderer, d->image_lapin_robot_3, NULL, &d->rec_lapin_2_1);
           
        }
    }

    
    //Etat jeu
    else if (d->etat_actuel == ETAT_JEU || d->etat_actuel == ETAT_PAUSE) {

        if (d->curseur_carotte != NULL)  //le curseur est une carotte
            SDL_SetCursor(d->curseur_carotte); 
    
        // Rendu jeu choix
        if (d->choix_affichage == 1)
            SDL_RenderCopy(d->renderer, d->image_fond_1, NULL, NULL);
        if (d->choix_affichage == 2)
            SDL_RenderCopy(d->renderer, d->image_fond_2, NULL, NULL); //fond
        if (d->choix_affichage == 3)
            SDL_RenderCopy(d->renderer, d->image_fond_3, NULL, NULL);
        if (d->choix_affichage == 4)
            SDL_RenderCopy(d->renderer, d->image_fond_4, NULL, NULL);
        if (d->choix_affichage == 5)
            SDL_RenderCopy(d->renderer, d->image_fond_5, NULL, NULL);
        if (d->choix_affichage == 6)
            SDL_RenderCopy(d->renderer, d->image_fond_6, NULL, NULL);

        //dessin pioche 
        if (d->change_lang == 0)
            SDL_RenderCopy(d->renderer, d->image_dos_carte, NULL, &d->pioche); //dos carte
        else if (d->change_lang == 1)
            SDL_RenderCopy(d->renderer, d->image_dos_carte_2, NULL, &d->pioche); //dos carte

        //dessin carte
        if (d->carte == 1) 
            SDL_RenderCopy(d->renderer, d->image_carte_1, NULL, &d->pioche_carte); //carte 1
        else if (d->carte == 2) 
            SDL_RenderCopy(d->renderer, d->image_carte_2, NULL, &d->pioche_carte); //carte 2
        else if (d->carte == 3) 
            SDL_RenderCopy(d->renderer, d->image_carte_3, NULL, &d->pioche_carte); //carte 3
        else if (d->carte == 4) 
            SDL_RenderCopy(d->renderer, d->image_carte_4, NULL, &d->pioche_carte); //carte 4 : lapin

        //Dessin boussole 
        if (d->choix_affichage == 1)
            SDL_RenderCopy(d->renderer, d->image_boussole_1, NULL, &d->boussole); //Normal noir et blanc
        if (d->choix_affichage == 2)
            SDL_RenderCopy(d->renderer, d->image_boussole_2, NULL, &d->boussole); //Pixel bleu
        if (d->choix_affichage == 3)
            SDL_RenderCopy(d->renderer, d->image_boussole_3, NULL, &d->boussole); //bleu aquatique
        if (d->choix_affichage == 4)
            SDL_RenderCopy(d->renderer, d->image_boussole_4, NULL, &d->boussole); //une rose
        if (d->choix_affichage == 5)
            SDL_RenderCopy(d->renderer, d->image_boussole_5, NULL, &d->boussole); //moche comme apocalypse
        if (d->choix_affichage == 6)
            SDL_RenderCopy(d->renderer, d->image_boussole_6, NULL, &d->boussole); //phelma


        //Couleur bouton exit/pause
        if (d->choix_affichage == 1){ //Gris
            if (SDL_PointInRect(&mousePos, &d->rec_icone))
                SDL_SetRenderDrawColor(d->renderer, 128, 128, 128, 255);  // Ombre  
            else 
                SDL_SetRenderDrawColor(d->renderer, 128, 128, 128, 100);  // Rien (transparent)
            SDL_RenderFillCircle(d->renderer, 38, 33, 26);
            SDL_RenderCopy(d->renderer, d->image_bouton_icone, NULL, &d->rec_icone);
        }
        if (d->choix_affichage == 2){ //Bleu turquoise
            if (SDL_PointInRect(&mousePos, &d->rec_icone))
                SDL_SetRenderDrawColor(d->renderer, 61, 225, 186, 255);  // Ombre  
            else 
                SDL_SetRenderDrawColor(d->renderer, 61, 225, 186, 100);  // Rien (transparent)
            SDL_RenderFillCircle(d->renderer, 38, 33, 26);
            SDL_RenderCopy(d->renderer, d->image_bouton_icone, NULL, &d->rec_icone);
        }
        if (d->choix_affichage == 3){ //Corail
            if (SDL_PointInRect(&mousePos, &d->rec_icone))
                SDL_SetRenderDrawColor(d->renderer, 222, 83, 98, 255);  // Ombre  
            else 
                SDL_SetRenderDrawColor(d->renderer, 223, 83, 98, 100);  // Rien (transparent)
            SDL_RenderFillCircle(d->renderer, 38, 33, 26);
            SDL_RenderCopy(d->renderer, d->image_bouton_icone, NULL, &d->rec_icone);
        }
        if (d->choix_affichage == 4){ //Orange coral
            if (SDL_PointInRect(&mousePos, &d->rec_icone))
                SDL_SetRenderDrawColor(d->renderer, 255, 127, 80, 255);  // Ombre  
            else 
                SDL_SetRenderDrawColor(d->renderer, 255, 127, 80, 100);  // Rien (transparent)
            SDL_RenderFillCircle(d->renderer, 38, 33, 26);
            SDL_RenderCopy(d->renderer, d->image_bouton_icone, NULL, &d->rec_icone);
        }
        if (d->choix_affichage == 5){ //jaune vert
            if (SDL_PointInRect(&mousePos, &d->rec_icone))
                SDL_SetRenderDrawColor(d->renderer, 76, 84, 25, 255);  // Ombre  
            else 
                SDL_SetRenderDrawColor(d->renderer, 76, 84, 25, 100);  // Rien (transparent)
            SDL_RenderFillCircle(d->renderer, 38, 33, 26);
            SDL_RenderCopy(d->renderer, d->image_bouton_icone, NULL, &d->rec_icone);
        }
        if (d->choix_affichage == 6){ //gris
            if (SDL_PointInRect(&mousePos, &d->rec_icone))
                SDL_SetRenderDrawColor(d->renderer, 128, 128, 128, 255);  // Ombre  
            else 
                SDL_SetRenderDrawColor(d->renderer, 128, 128, 128, 100);  // Rien (transparent)
            SDL_RenderFillCircle(d->renderer, 38, 33, 26);
            SDL_RenderCopy(d->renderer, d->image_bouton_icone, NULL, &d->rec_icone);
        }


        // Lignes entre cases (couleurs differentes pour chaque theme)
        if (d->choix_affichage == 1)
            SDL_SetRenderDrawColor(d->renderer, 0, 0, 0, 100);  //noir
        if (d->choix_affichage == 2)
            SDL_SetRenderDrawColor(d->renderer, 200, 200, 200, 100);  //gris
        if (d->choix_affichage == 3)
            SDL_SetRenderDrawColor(d->renderer, 223, 83, 98, 255);  //corail
        if (d->choix_affichage == 4)
            SDL_SetRenderDrawColor(d->renderer, 194, 30, 118, 100);  //rose
        if (d->choix_affichage == 5)
            SDL_SetRenderDrawColor(d->renderer, 193, 215, 57, 255);  //jaune/vert
        if (d->choix_affichage == 6)
            SDL_SetRenderDrawColor(d->renderer, 0, 0, 0, 200);  //noir

        for (int i = 0; i < CASES - 1; i ++) {
            SDL_RenderDrawLine(d->renderer, d->plateau[i].rec.x, d->plateau[i].rec.y, d->plateau[i+1].rec.x, d->plateau[i+1].rec.y);
        }

        //On definit les cases
        for (int i = 0; i < CASES; i ++){
            //Case depart 
            if (i == 0){ 
                int w = 200; 
                int h = (w * 776) / 748;
                SDL_Rect r = {d->plateau[i].rec.x - w/2 + 50, d->plateau[i].rec.y - h/2, w, h};
                if (d->choix_affichage == 1)
                    SDL_RenderCopy(d->renderer, d->image_case_depart_1, NULL, &r);
                if (d->choix_affichage == 2)
                    SDL_RenderCopy(d->renderer, d->image_case_depart_2, NULL, &r);
                if (d->choix_affichage == 3)
                    SDL_RenderCopy(d->renderer, d->image_case_depart_3, NULL, &r);
                if (d->choix_affichage == 4)
                    SDL_RenderCopy(d->renderer, d->image_case_depart_4, NULL, &r);
                if (d->choix_affichage == 5)
                    SDL_RenderCopy(d->renderer, d->image_case_depart_5, NULL, &r);  
                if (d->choix_affichage == 6)
                    SDL_RenderCopy(d->renderer, d->image_case_depart_6, NULL, &r);  
            }
            //Les trous
            if (i == d->case_trou) {  
                int w = 60; 
                int h = (w * 722) / 704;
                SDL_Rect r = {d->plateau[i].rec.x - w/2, d->plateau[i].rec.y - h/2, w, h};
                if (d->choix_affichage == 1)
                    SDL_RenderCopy(d->renderer, d->image_case_trou_1, NULL, &r);
                if (d->choix_affichage == 2)
                    SDL_RenderCopy(d->renderer, d->image_case_trou_2, NULL, &r);
                if (d->choix_affichage == 3)
                    SDL_RenderCopy(d->renderer, d->image_case_trou_3, NULL, &r);
                if (d->choix_affichage == 4)
                    SDL_RenderCopy(d->renderer, d->image_case_trou_4, NULL, &r);
                if (d->choix_affichage == 5)
                    SDL_RenderCopy(d->renderer, d->image_case_trou_5, NULL, &r);
                if (d->choix_affichage == 6)
                    SDL_RenderCopy(d->renderer, d->image_case_trou_6, NULL, &r);  
            } 

            //cases de fin
            if (i == 27){
                int w = 220; 
                int h = 120;
                SDL_Rect r = {d->plateau[i].rec.x - w/2, d->plateau[i].rec.y - h/2, w, h};
                SDL_RenderCopy(d->renderer, d->image_carotte_fin, NULL, &r);
            
            }
            //Les autres cases
            if (i != 0 && i != d->case_trou && i != 27) { 
                int w = 60; 
                int h = (w * 712) / 708;
                SDL_Rect r = {d->plateau[i].rec.x - w/2, d->plateau[i].rec.y - h/2, w, h};
                if (d->choix_affichage == 1)
                    SDL_RenderCopy(d->renderer, d->image_pave_lapin_1, NULL, &r);
                if (d->choix_affichage == 2)
                    SDL_RenderCopy(d->renderer, d->image_pave_lapin_2, NULL, &r);
                if (d->choix_affichage == 3)
                    SDL_RenderCopy(d->renderer, d->image_pave_lapin_3, NULL, &r);
                if (d->choix_affichage == 4)
                    SDL_RenderCopy(d->renderer, d->image_pave_lapin_4, NULL, &r);
                if (d->choix_affichage == 5)
                    SDL_RenderCopy(d->renderer, d->image_pave_lapin_5, NULL, &r);
                if (d->choix_affichage == 6)
                    SDL_RenderCopy(d->renderer, d->image_pave_lapin_6, NULL, &r);
                
            }
        }

        // On dessine les lapins visuellement 
        for (int i = 0; i < 4; i++) {
            if (d->joueurs[i].est_actif == 1) {
                for (int j = 0; j < 4; j++) {
                    
                    int case_log = d->joueurs[i].lapins[j];
                    
                    if (case_log == -1) 
                        continue; //On ne dessine pas le lapin mort

                    double dest_x = d->plateau[case_log].rec.x;
                    double dest_y = d->plateau[case_log].rec.y;

                    if (case_log == 0) { //Si c'est sur la case 0
                        int index = (i * 4) + j;
                        int ecart = 22; //On ecarte les lapins
                        int colonne = index % 4;
                        int ligne = index / 4;
                        int comp = (3 * ecart) / 2;
                        
                        dest_x = dest_x + 50 - comp + (colonne * ecart);
                        dest_y = dest_y - comp + (ligne * ecart);
                    } 
                        
                    //Visuelle de deplacement
                    d->joueurs[i].x_visu[j] += (dest_x - d->joueurs[i].x_visu[j]) * 0.1; //vitesse
                    d->joueurs[i].y_visu[j] += (dest_y - d->joueurs[i].y_visu[j]) * 0.1; //vitess

                    //si tres proche, on est sur la case
                    if (fabs(dest_x - d->joueurs[i].x_visu[j]) < 1.0) 
                        d->joueurs[i].x_visu[j] = dest_x;
                    if (fabs(dest_y - d->joueurs[i].y_visu[j]) < 1.0) 
                        d->joueurs[i].y_visu[j] = dest_y;

                    //Positon finale
                    int x_final = (int)d->joueurs[i].x_visu[j];
                    int y_final = (int)d->joueurs[i].y_visu[j];

                    //On redessine tout
                    SDL_SetRenderDrawColor(d->renderer, d->joueurs[i].couleur.r, d->joueurs[i].couleur.g, d->joueurs[i].couleur.b, 255);
                    SDL_RenderFillCircle(d->renderer, x_final, y_final, 15);

                    //Affichage numero sur pion joueur
                    const char *numero = NULL; 
                    if (i == 0) 
                        numero = "1"; 
                    else if (i==1) 
                        numero = "2"; 
                    else if (i==2) 
                        numero = "3"; 
                    else 
                        numero = "4";
                    afficherTexte(d->renderer, d->maPolice_Regle, numero, x_final - 5, y_final - 12, 0, 0, 0, 255);
                }
            }
        }

        //Dessiner les messages de mort
        if (d->id_message_mort > 0) {
                
            SDL_Rect rec_fond_msg = {200, 250, 400, 100};
            SDL_SetRenderDrawColor(d->renderer, 0, 0, 0, 0); // Noir transparent
            SDL_RenderFillRect(d->renderer, &rec_fond_msg);

            if (d->change_lang == 0){ //Français
                if (d->id_message_mort == 1)
                    afficherTexte(d->renderer, d->maPolice, "Joueur 1 : Elimine", 100, 270, 255, 50, 50, 255); //rouge
                if (d->id_message_mort == 2)
                    afficherTexte(d->renderer, d->maPolice, "Joueur 2 : Elimine", 100, 270, 255, 50, 50, 255); //rouge
                if (d->id_message_mort == 3)
                    afficherTexte(d->renderer, d->maPolice, "Joueur 3 : Elimine", 100, 270, 255, 50, 50, 255); //rouge
                if (d->id_message_mort == 4)
                    afficherTexte(d->renderer, d->maPolice, "Joueur 4 : Elimine", 100, 270, 255, 50, 50, 255); //rouge
            }
            else if (d->change_lang == 1){ //Anglais
                if (d->id_message_mort == 1)
                    afficherTexte(d->renderer, d->maPolice, "Player 1 : Eliminated", 20, 270, 255, 50, 50, 255); //rouge
                if (d->id_message_mort == 2)
                    afficherTexte(d->renderer, d->maPolice, "Player 2 : Eliminated", 20, 270, 255, 50, 50, 255); //rouge
                if (d->id_message_mort == 3)
                    afficherTexte(d->renderer, d->maPolice, "Player 3 : Eliminated", 20, 270, 255, 50, 50, 255); //rouge
                if (d->id_message_mort == 4)
                    afficherTexte(d->renderer, d->maPolice, "Player 4 : Eliminated", 20, 270, 255, 50, 50, 255); //rouge
            }

            if (SDL_GetTicks() - d->temps_message_mort > 2500) //Chronometre pour que le message ne dure que 2,5s
                d->id_message_mort = 0; 
            
        }
       
        // Afficher qui doit jouer
        if (d->tour_actuel == 0){ //Joueur 1
            if (d->change_lang == 0){ //Français
                if (d->choix_affichage == 1)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Tour du Joueur 1 : ", 100, 20, 0, 0, 0, 255); //Noir
                if (d->choix_affichage == 2)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Tour du Joueur 1 : ", 100, 20, 61, 225, 186, 255); //Bleu turquoise
                if (d->choix_affichage == 3)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Tour du Joueur 1 : ", 100, 20, 223, 83, 98, 255); //Corail
                if (d->choix_affichage == 4)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Tour du Joueur 1 : ", 100, 20, 194, 30, 118, 255); //Rose
                if (d->choix_affichage == 5)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Tour du Joueur 1 : ", 100, 20, 193, 215, 57, 255); //jaune/vert
                if (d->choix_affichage == 6)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Tour du Joueur 1 : ", 100, 20, 252, 248, 233, 255); //blanc/jaune
            }
            else if (d->change_lang == 1){ //Anglais
                if (d->choix_affichage == 1)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Player 1's turn : ", 100, 20, 0, 0, 0, 255); //Noir
                if (d->choix_affichage == 2)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Player 1's turn : ", 100, 20, 61, 225, 186, 255); //Bleu turquoise
                if (d->choix_affichage == 3)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Player 1's turn : ", 100, 20, 223, 83, 98, 255); //Corail
                if (d->choix_affichage == 4)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Player 1's turn : ", 100, 20, 194, 30, 118, 255); //Rose
                if (d->choix_affichage == 5)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Player 1's turn : ", 100, 20, 193, 215, 57, 255); //jaune/vert
                if (d->choix_affichage == 6)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Player 1's turn : ", 100, 20, 252, 248, 233, 255); //blanc/jaune
            }

            SDL_SetRenderDrawColor(d->renderer, 222, 63, 156, 255); //rose
            SDL_RenderFillCircle(d->renderer, 370, 35, 15);
        }

        else if (d->tour_actuel == 1){ //Joueur 2

            if (d->change_lang == 0){ //Français
                if (d->choix_affichage == 1)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Tour du Joueur 2 : ", 100, 20, 0, 0, 0, 255); //Noir
                if (d->choix_affichage == 2)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Tour du Joueur 2 : ", 100, 20, 61, 225, 186, 255); //Bleu turquoise
                if (d->choix_affichage == 3)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Tour du Joueur 2 : ", 100, 20, 223, 83, 98, 255); //Corail
                if (d->choix_affichage == 4)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Tour du Joueur 2 : ", 100, 20, 194, 30, 118, 255); //Rose
                if (d->choix_affichage == 5)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Tour du Joueur 2 : ", 100, 20, 193, 215, 57, 255); //jaune/vert
                if (d->choix_affichage == 6)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Tour du Joueur 2 : ", 100, 20, 252, 248, 233, 255); //blanc/jaune
            }

            else if (d->change_lang == 1){ //Anglais
                if (d->choix_affichage == 1)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Player 2's turn : ", 100, 20, 0, 0, 0, 255); //Noir
                if (d->choix_affichage == 2)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Player 2's turn : ", 100, 20, 61, 225, 186, 255); //Bleu turquoise
                if (d->choix_affichage == 3)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Player 2's turn : ", 100, 20, 223, 83, 98, 255); //Corail
                if (d->choix_affichage == 4)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Player 2's turn : ", 100, 20, 194, 30, 118, 255); //Rose
                if (d->choix_affichage == 5)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Player 2's turn : ", 100, 20, 193, 215, 57, 255); //jaune/vert
                if (d->choix_affichage == 6)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Player 2's turn : ", 100, 20, 252, 248, 233, 255); //blanc/jaune
            }
            SDL_SetRenderDrawColor(d->renderer, 59, 190, 227, 255); //bleu clair
            SDL_RenderFillCircle(d->renderer, 370, 35, 15);
        }
        else if (d->tour_actuel == 2){//Joueur 3
            if (d->change_lang == 0){ //Français
                if (d->choix_affichage == 1)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Tour du Joueur 3 : ", 100, 20, 0, 0, 0, 255); //Noir
                if (d->choix_affichage == 2)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Tour du Joueur 3 : ", 100, 20, 61, 225, 186, 255); //Bleu turquoise
                if (d->choix_affichage == 3)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Tour du Joueur 3 : ", 100, 20, 223, 83, 98, 255); //Corail
                if (d->choix_affichage == 4)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Tour du Joueur 3 : ", 100, 20, 194, 30, 118, 255); //Rose
                if (d->choix_affichage == 5)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Tour du Joueur 3 : ", 100, 20, 193, 215, 57, 255); //jaune/vert
                if (d->choix_affichage == 6)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Tour du Joueur 3 : ", 100, 20, 252, 248, 233, 255); //blanc/jaune
            }
            else if (d->change_lang == 1){ //Anglais
                if (d->choix_affichage == 1)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Player 3's turn : ", 100, 20, 0, 0, 0, 255); //Noir
                if (d->choix_affichage == 2)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Player 3's turn : ", 100, 20, 61, 225, 186, 255); //Bleu turquoise
                if (d->choix_affichage == 3)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Player 3's turn : ", 100, 20, 223, 83, 98, 255); //Corail
                if (d->choix_affichage == 4)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Player 3's turn : ", 100, 20, 194, 30, 118, 255); //Rose
                if (d->choix_affichage == 5)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Player 3's turn : ", 100, 20, 193, 215, 57, 255); //jaune/vert
                if (d->choix_affichage == 6)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Player 3's turn : ", 100, 20, 252, 248, 233, 255); //blanc/jaune
            }
            SDL_SetRenderDrawColor(d->renderer, 160, 42, 244, 255); //violet
            SDL_RenderFillCircle(d->renderer, 370, 35, 15);
        }

        else { //Joueur 4

            if (d->change_lang == 0){
                if (d->choix_affichage == 1)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Tour du Joueur 4 : ", 100, 20, 0, 0, 0, 255); //Noir
                if (d->choix_affichage == 2)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Tour du Joueur 4 : ", 100, 20, 61, 225, 186, 255); //Bleu turquoise
                if (d->choix_affichage == 3)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Tour du Joueur 4 : ", 100, 20, 223, 83, 98, 255); //Corail
                if (d->choix_affichage == 4)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Tour du Joueur 4 : ", 100, 20, 194, 30, 118, 255); //Rose
                if (d->choix_affichage == 5)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Tour du Joueur 4 : ", 100, 20, 193, 215, 57, 255); //jaune/vert
                if (d->choix_affichage == 6)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Tour du Joueur 4 : ", 100, 20, 252, 248, 233, 255); //blanc/jaune
            }
            else if (d->change_lang == 1){
                if (d->choix_affichage == 1)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Player 4's turn : ", 100, 20, 0, 0, 0, 255); //Noir
                if (d->choix_affichage == 2)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Player 4's turn : ", 100, 20, 61, 225, 186, 255); //Bleu turquoise
                if (d->choix_affichage == 3)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Player 4's turn : ", 100, 20, 223, 83, 98, 255); //Corail
                if (d->choix_affichage == 4)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Player 4's turn : ", 100, 20, 194, 30, 118, 255); //Rose
                if (d->choix_affichage == 5)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Player 4's turn : ", 100, 20, 193, 215, 57, 255); //jaune/vert
                if (d->choix_affichage == 6)
                    afficherTexte(d->renderer, d->maPolice_Regle, "Player 4's turn : ", 100, 20, 252, 248, 233, 255); //blanc/jaune
            }
            
            SDL_SetRenderDrawColor(d->renderer, 223, 235, 51, 255); //Jaune
            SDL_RenderFillCircle(d->renderer, 370, 35, 15);
        }

        //Victoire
        if (d->change_lang == 0){ //français
            if (d->deja_gagne == 1 && (d->joueurs[0].lapins[0] == 27 || d->joueurs[0].lapins[1] == 27 || d->joueurs[0].lapins[2] == 27 || d->joueurs[0].lapins[3] == 27)) 
                afficherTexte(d->renderer, d->maPolice_Victoire, "VICTOIRE : J1", 40, 250, 255, 215, 0, 255); //Victoire
            else if (d->deja_gagne == 1 && (d->joueurs[1].lapins[0] == 27 || d->joueurs[1].lapins[1] == 27 || d->joueurs[1].lapins[2] == 27 || d->joueurs[1].lapins[3] == 27)) 
                afficherTexte(d->renderer, d->maPolice_Victoire, "VICTOIRE : J2", 40, 250, 255, 215, 0, 255); //Victoire
            else if (d->deja_gagne == 1 && (d->joueurs[2].lapins[0] == 27 || d->joueurs[2].lapins[1] == 27 || d->joueurs[2].lapins[2] == 27 || d->joueurs[2].lapins[3] == 27)) 
                afficherTexte(d->renderer, d->maPolice_Victoire, "VICTOIRE : J3", 40, 250, 255, 215, 0, 255); //Victoire
            else if (d->deja_gagne == 1 && (d->joueurs[3].lapins[0] == 27 || d->joueurs[3].lapins[1] == 27 || d->joueurs[3].lapins[2] == 27 || d->joueurs[3].lapins[3] == 27)) 
                afficherTexte(d->renderer, d->maPolice_Victoire, "VICTOIRE : J4", 40, 250, 255, 215, 0, 255); //Victoire
        }
        else if (d->change_lang == 1){ //Anglais
            if (d->deja_gagne == 1 && (d->joueurs[0].lapins[0] == 27 || d->joueurs[0].lapins[1] == 27 || d->joueurs[0].lapins[2] == 27 || d->joueurs[0].lapins[3] == 27)) 
                afficherTexte(d->renderer, d->maPolice_Victoire, " VICTORY : P1", 40, 250, 255, 215, 0, 255); //Victoire
            else if (d->deja_gagne == 1 && (d->joueurs[1].lapins[0] == 27 || d->joueurs[1].lapins[1] == 27 || d->joueurs[1].lapins[2] == 27 || d->joueurs[1].lapins[3] == 27)) 
                afficherTexte(d->renderer, d->maPolice_Victoire, " VICTORY : P2", 40, 250, 255, 215, 0, 255); //Victoire
            else if (d->deja_gagne == 1 && (d->joueurs[2].lapins[0] == 27 || d->joueurs[2].lapins[1] == 27 || d->joueurs[2].lapins[2] == 27 || d->joueurs[2].lapins[3] == 27)) 
                afficherTexte(d->renderer, d->maPolice_Victoire, " VICTORY : P3", 40, 250, 255, 215, 0, 255); //Victoire
            else if (d->deja_gagne == 1 && (d->joueurs[3].lapins[0] == 27 || d->joueurs[3].lapins[1] == 27 || d->joueurs[3].lapins[2] == 27 || d->joueurs[3].lapins[3] == 27)) 
                afficherTexte(d->renderer, d->maPolice_Victoire, " VICTORY : P4", 40, 250, 255, 215, 0, 255); //Victoire
        }

        //Defaite (de tous les jours)
        if (d->tout_le_monde_mort == 1){ //meme phrase en français et anglais
            afficherTexte(d->renderer, d->maPolice_Victoire, "GAME OVER", 100, 100, 255, 0, 0, 255); //Défaite
        } 

        //Pause
        if (d->etat_actuel == ETAT_PAUSE){
            SDL_SetRenderDrawColor(d->renderer, 232, 234, 232, 210); // Noir transparent
            SDL_Rect ecran = {180, 60, WINDOW_W - 360, WINDOW_H - 120};
            SDL_RenderFillRect(d->renderer, &ecran);

            // Contour noir
            //SDL_SetRenderDrawColor(d->renderer, 0, 0, 0, 255); 
            //SDL_RenderDrawRect(d->renderer, &ecran);

            if (d->change_lang == 0){
                afficherTexte(d->renderer, d->maPolice, "PAUSE", ecran.x + 120, ecran.y + 20, 0, 0, 0, 255);

                Ombre(mousePos, d->renderer, d->bouton_reprendre_pause);
                afficherTexte(d->renderer, d->maPolice_Petite, "Reprendre", d->bouton_reprendre_pause.x + 10, d->bouton_reprendre_pause.y + 5, 0, 0, 0, 255);

                Ombre(mousePos, d->renderer, d->bouton_menu_pause);
                afficherTexte(d->renderer, d->maPolice_Petite, "Menu", d->bouton_menu_pause.x + 10, d->bouton_menu_pause.y + 5, 0, 0, 0, 255);

                /*
                Ombre(mousePos, d->renderer, d->bouton_quitter_pause);
                afficherTexte(d->renderer, d->maPolice_Petite, "Quitter", d->bouton_quitter_pause.x + 10, d->bouton_quitter_pause.y + 5, 0, 0, 0, 255);
                */
            }
            else if (d->change_lang == 1){
                afficherTexte(d->renderer, d->maPolice, "PAUSE", ecran.x + 120, ecran.y + 20, 0, 0, 0, 255);

                Ombre(mousePos, d->renderer, d->bouton_reprendre_pause);
                afficherTexte(d->renderer, d->maPolice_Petite, "Resume", d->bouton_reprendre_pause.x + 10, d->bouton_reprendre_pause.y + 5, 0, 0, 0, 255);

                Ombre(mousePos, d->renderer, d->bouton_menu_pause);
                afficherTexte(d->renderer, d->maPolice_Petite, "Menu", d->bouton_menu_pause.x + 10, d->bouton_menu_pause.y + 5, 0, 0, 0, 255);

                /*
                Ombre(mousePos, d->renderer, d->bouton_quitter_pause);
                afficherTexte(d->renderer, d->maPolice_Petite, "Exit", d->bouton_quitter_pause.x + 10, d->bouton_quitter_pause.y + 5, 0, 0, 0, 255);
                */
            }
        }
    }
    //La fin
    else if (d->etat_actuel == ETAT_FIN){
         //Gerer dessin

        if (d->change_lang == 0){ //Français
            if (d->choix_affichage == 1){ //Noir
                SDL_RenderCopy(d->renderer, d->image_fin_1, NULL, NULL);
                afficherTexte(d->renderer, d->maPolice, "Fin de la partie", 150, 30, 0, 0, 0, 255);
                Ombre_Fonce(mousePos, d->renderer,  d->bouton_rejouer);
                afficherTexte(d->renderer, d->maPolice_Petite, "Rejouer", d->bouton_rejouer.x + 10, d->bouton_rejouer.y + 10, 0, 0, 0, 255);
                Ombre_Fonce(mousePos, d->renderer, d->bouton_rev_menu);
                afficherTexte(d->renderer, d->maPolice_Petite, "Menu", d->bouton_rev_menu.x + 10, d->bouton_rev_menu.y + 10, 0, 0, 0, 255);
                Ombre_Fonce(mousePos, d->renderer, d->bouton_rev_quitter);
                afficherTexte(d->renderer, d->maPolice_Petite, "Quitter", d->bouton_rev_quitter.x + 10, d->bouton_rev_quitter.y + 10, 0, 0, 0, 255); 
            }
            if (d->choix_affichage == 2){ //Bleu turquoise
                SDL_RenderCopy(d->renderer, d->image_fin_2, NULL, NULL);
                afficherTexte(d->renderer, d->maPolice, "Fin de la partie", 150, 30, 61, 225, 186, 255);
                Ombre_Fonce(mousePos, d->renderer,  d->bouton_rejouer);
                afficherTexte(d->renderer, d->maPolice_Petite, "Rejouer", d->bouton_rejouer.x + 10, d->bouton_rejouer.y + 10, 61, 225, 186, 255);
                Ombre_Fonce(mousePos, d->renderer, d->bouton_rev_menu);
                afficherTexte(d->renderer, d->maPolice_Petite, "Menu", d->bouton_rev_menu.x + 10, d->bouton_rev_menu.y + 10, 61, 225, 186, 255);
                Ombre_Fonce(mousePos, d->renderer, d->bouton_rev_quitter);
                afficherTexte(d->renderer, d->maPolice_Petite, "Quitter", d->bouton_rev_quitter.x + 10, d->bouton_rev_quitter.y + 10, 61, 225, 186, 255); 
            }

            if (d->choix_affichage == 3){
                SDL_RenderCopy(d->renderer, d->image_fin_3, NULL, NULL);
                afficherTexte(d->renderer, d->maPolice, "Fin de la partie", 150, 30, 223, 83, 98, 255);
                Ombre_Fonce(mousePos, d->renderer,  d->bouton_rejouer);
                afficherTexte(d->renderer, d->maPolice_Petite, "Rejouer", d->bouton_rejouer.x + 10, d->bouton_rejouer.y + 10, 223, 83, 98, 255);
                Ombre_Fonce(mousePos, d->renderer, d->bouton_rev_menu);
                afficherTexte(d->renderer, d->maPolice_Petite, "Menu", d->bouton_rev_menu.x + 10, d->bouton_rev_menu.y + 10, 223, 83, 98, 255);
                Ombre_Fonce(mousePos, d->renderer, d->bouton_rev_quitter);
                afficherTexte(d->renderer, d->maPolice_Petite, "Quitter", d->bouton_rev_quitter.x + 10, d->bouton_rev_quitter.y + 10, 223, 83, 98, 255);
            }

            if (d->choix_affichage == 4){
                SDL_RenderCopy(d->renderer, d->image_fin_4, NULL, NULL);
                afficherTexte(d->renderer, d->maPolice, "Fin de la partie", 150, 30, 194, 30, 118, 255);
                Ombre_Fonce(mousePos, d->renderer,  d->bouton_rejouer);
                afficherTexte(d->renderer, d->maPolice_Petite, "Rejouer", d->bouton_rejouer.x + 10, d->bouton_rejouer.y + 10, 194, 30, 118, 255);
                Ombre_Fonce(mousePos, d->renderer, d->bouton_rev_menu);
                afficherTexte(d->renderer, d->maPolice_Petite, "Menu", d->bouton_rev_menu.x + 10, d->bouton_rev_menu.y + 10, 194, 30, 118, 255);
                Ombre_Fonce(mousePos, d->renderer, d->bouton_rev_quitter);
                afficherTexte(d->renderer, d->maPolice_Petite, "Quitter", d->bouton_rev_quitter.x + 10, d->bouton_rev_quitter.y + 10, 194, 30, 118, 255);
            }
            if (d->choix_affichage == 5){
                SDL_RenderCopy(d->renderer, d->image_fin_5, NULL, NULL);
                afficherTexte(d->renderer, d->maPolice, "Fin de la partie", 150, 30, 193, 215, 57, 255);
                Ombre_Fonce(mousePos, d->renderer,  d->bouton_rejouer);
                afficherTexte(d->renderer, d->maPolice_Petite, "Rejouer", d->bouton_rejouer.x + 10, d->bouton_rejouer.y + 10, 193, 215, 57, 255);
                Ombre_Fonce(mousePos, d->renderer, d->bouton_rev_menu);
                afficherTexte(d->renderer, d->maPolice_Petite, "Menu", d->bouton_rev_menu.x + 10, d->bouton_rev_menu.y + 10, 193, 215, 57, 255);
                Ombre_Fonce(mousePos, d->renderer, d->bouton_rev_quitter);
                afficherTexte(d->renderer, d->maPolice_Petite, "Quitter", d->bouton_rev_quitter.x + 10, d->bouton_rev_quitter.y + 10, 193, 215, 57, 255);
            }  
            if (d->choix_affichage == 6){
                SDL_RenderCopy(d->renderer, d->image_fin_6, NULL, NULL);
                afficherTexte(d->renderer, d->maPolice, "Fin de la partie", 150, 30,  0, 0, 0, 255);
                Ombre_Fonce(mousePos, d->renderer,  d->bouton_rejouer);
                afficherTexte(d->renderer, d->maPolice_Petite, "Rejouer", d->bouton_rejouer.x + 10, d->bouton_rejouer.y + 10, 0, 0, 0, 255);
                Ombre_Fonce(mousePos, d->renderer, d->bouton_rev_menu);
                afficherTexte(d->renderer, d->maPolice_Petite, "Menu", d->bouton_rev_menu.x + 10, d->bouton_rev_menu.y + 10, 0, 0, 0, 255);
                Ombre_Fonce(mousePos, d->renderer, d->bouton_rev_quitter);
                afficherTexte(d->renderer, d->maPolice_Petite, "Quitter", d->bouton_rev_quitter.x + 10, d->bouton_rev_quitter.y + 10, 0, 0, 0, 255);
            }  
        }  
        else if (d->change_lang == 1){ //Anglais
            if (d->choix_affichage == 1){ //Noir
                SDL_RenderCopy(d->renderer, d->image_fin_1, NULL, NULL);
                afficherTexte(d->renderer, d->maPolice, "End of Game", 150, 30, 0, 0, 0, 255);
                Ombre_Fonce(mousePos, d->renderer,  d->bouton_rejouer);
                afficherTexte(d->renderer, d->maPolice_Petite, "Restart", d->bouton_rejouer.x + 10, d->bouton_rejouer.y + 10, 0, 0, 0, 255);
                Ombre_Fonce(mousePos, d->renderer, d->bouton_rev_menu);
                afficherTexte(d->renderer, d->maPolice_Petite, "Menu", d->bouton_rev_menu.x + 10, d->bouton_rev_menu.y + 10, 0, 0, 0, 255);
                Ombre_Fonce(mousePos, d->renderer, d->bouton_rev_quitter);
                afficherTexte(d->renderer, d->maPolice_Petite, "Exit", d->bouton_rev_quitter.x + 10, d->bouton_rev_quitter.y + 10, 0, 0, 0, 255); 
            }
            if (d->choix_affichage == 2){ //Bleu turquoise
                SDL_RenderCopy(d->renderer, d->image_fin_2, NULL, NULL);
                afficherTexte(d->renderer, d->maPolice, "End of Game", 150, 30, 61, 225, 186, 255);
                Ombre_Fonce(mousePos, d->renderer,  d->bouton_rejouer);
                afficherTexte(d->renderer, d->maPolice_Petite, "Restart", d->bouton_rejouer.x + 10, d->bouton_rejouer.y + 10, 61, 225, 186, 255);
                Ombre_Fonce(mousePos, d->renderer, d->bouton_rev_menu);
                afficherTexte(d->renderer, d->maPolice_Petite, "Menu", d->bouton_rev_menu.x + 10, d->bouton_rev_menu.y + 10, 61, 225, 186, 255);
                Ombre_Fonce(mousePos, d->renderer, d->bouton_rev_quitter);
                afficherTexte(d->renderer, d->maPolice_Petite, "Exit", d->bouton_rev_quitter.x + 10, d->bouton_rev_quitter.y + 10, 61, 225, 186, 255); 
            }

            if (d->choix_affichage == 3){
                SDL_RenderCopy(d->renderer, d->image_fin_3, NULL, NULL);
                afficherTexte(d->renderer, d->maPolice, "End of Game", 150, 30, 223, 83, 98, 255);
                Ombre_Fonce(mousePos, d->renderer,  d->bouton_rejouer);
                afficherTexte(d->renderer, d->maPolice_Petite, "Restart", d->bouton_rejouer.x + 10, d->bouton_rejouer.y + 10, 223, 83, 98, 255);
                Ombre_Fonce(mousePos, d->renderer, d->bouton_rev_menu);
                afficherTexte(d->renderer, d->maPolice_Petite, "Menu", d->bouton_rev_menu.x + 10, d->bouton_rev_menu.y + 10, 223, 83, 98, 255);
                Ombre_Fonce(mousePos, d->renderer, d->bouton_rev_quitter);
                afficherTexte(d->renderer, d->maPolice_Petite, "Exit", d->bouton_rev_quitter.x + 10, d->bouton_rev_quitter.y + 10, 223, 83, 98, 255);
            }

            if (d->choix_affichage == 4){
                SDL_RenderCopy(d->renderer, d->image_fin_4, NULL, NULL);
                afficherTexte(d->renderer, d->maPolice, "End of Game", 150, 30, 194, 30, 118, 255);
                Ombre_Fonce(mousePos, d->renderer,  d->bouton_rejouer);
                afficherTexte(d->renderer, d->maPolice_Petite, "Restart", d->bouton_rejouer.x + 10, d->bouton_rejouer.y + 10, 194, 30, 118, 255);
                Ombre_Fonce(mousePos, d->renderer, d->bouton_rev_menu);
                afficherTexte(d->renderer, d->maPolice_Petite, "Menu", d->bouton_rev_menu.x + 10, d->bouton_rev_menu.y + 10, 194, 30, 118, 255);
                Ombre_Fonce(mousePos, d->renderer, d->bouton_rev_quitter);
                afficherTexte(d->renderer, d->maPolice_Petite, "Exit", d->bouton_rev_quitter.x + 10, d->bouton_rev_quitter.y + 10, 194, 30, 118, 255);
            }
            if (d->choix_affichage == 5){
                SDL_RenderCopy(d->renderer, d->image_fin_5, NULL, NULL);
                afficherTexte(d->renderer, d->maPolice, "End of Game", 150, 30, 193, 215, 57, 255);
                Ombre_Fonce(mousePos, d->renderer,  d->bouton_rejouer);
                afficherTexte(d->renderer, d->maPolice_Petite, "Restart", d->bouton_rejouer.x + 10, d->bouton_rejouer.y + 10, 193, 215, 57, 255);
                Ombre_Fonce(mousePos, d->renderer, d->bouton_rev_menu);
                afficherTexte(d->renderer, d->maPolice_Petite, "Menu", d->bouton_rev_menu.x + 10, d->bouton_rev_menu.y + 10, 193, 215, 57, 255);
                Ombre_Fonce(mousePos, d->renderer, d->bouton_rev_quitter);
                afficherTexte(d->renderer, d->maPolice_Petite, "Exit", d->bouton_rev_quitter.x + 10, d->bouton_rev_quitter.y + 10, 193, 215, 57, 255);
            }  
            if (d->choix_affichage == 6){
                SDL_RenderCopy(d->renderer, d->image_fin_6, NULL, NULL);
                afficherTexte(d->renderer, d->maPolice, "End of Game", 150, 30, 0, 0, 0, 255);
                Ombre_Fonce(mousePos, d->renderer,  d->bouton_rejouer);
                afficherTexte(d->renderer, d->maPolice_Petite, "Restart", d->bouton_rejouer.x + 10, d->bouton_rejouer.y + 10, 0, 0, 0, 255);
                Ombre_Fonce(mousePos, d->renderer, d->bouton_rev_menu);
                afficherTexte(d->renderer, d->maPolice_Petite, "Menu", d->bouton_rev_menu.x + 10, d->bouton_rev_menu.y + 10, 0, 0, 0, 255);
                Ombre_Fonce(mousePos, d->renderer, d->bouton_rev_quitter);
                afficherTexte(d->renderer, d->maPolice_Petite, "Exit", d->bouton_rev_quitter.x + 10, d->bouton_rev_quitter.y + 10, 0, 0, 0, 255);
            }  
        }          
    }

    SDL_RenderPresent(d->renderer);
}