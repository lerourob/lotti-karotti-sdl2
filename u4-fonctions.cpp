#include "u4-fonctions.h"
#include "u3-callbacks.h"
#include "u2-dessin.h"

//Robin
//Initialise SDL
int init_SDL(Donnees *d) {

    //Initialise SDL_video
    if(0 != SDL_Init(SDL_INIT_VIDEO)) {
        fprintf(stderr, "Erreur SDL_Init : %s", SDL_GetError());
        return -1;
    }
    //Cree la fenetre et le renderer
    if(0 != SDL_CreateWindowAndRenderer(WINDOW_W, WINDOW_H, SDL_WINDOW_SHOWN, &d->window, &d->renderer)) {
        fprintf(stderr, "Erreur Window/Renderer : %s", SDL_GetError());
        return -1;
    }

    //Audio MP3 et WAV
    int mixFlags = MIX_INIT_MP3;
    if ((Mix_Init(mixFlags) & mixFlags) != mixFlags) {
        fprintf(stderr, "Erreur Mix_Init MP3: %s\n", Mix_GetError());
    }
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) != 0) {
        fprintf(stderr, "Erreur Mix_OpenAudio: %s\n", Mix_GetError());
    }

    //Image en PNG et JPG, BMP natif en C (PNG moins lourd que BMP)
    int imgFlags = IMG_INIT_PNG | IMG_INIT_JPG;
    if (!(IMG_Init(imgFlags) & imgFlags)) {
        fprintf(stderr, "Erreur IMG_Init : %s\n", IMG_GetError());
        return -1;
    }

    //Texte 
    if (TTF_Init() == -1) {
        fprintf(stderr, "Erreur TTF_Init : %s\n", TTF_GetError());
        return -1;
    }

    return 0;
}

//Robin
//Charge un texture
SDL_Texture *loadImage(const char path[], SDL_Renderer *renderer) {
    SDL_Texture *texture = IMG_LoadTexture(renderer, path); 
    if(NULL == texture) {
        fprintf(stderr, "Erreur IMG_LoadTexture %s : %s\n", path, IMG_GetError());
        return NULL;
    }
    return texture;
}

//Léon
//Verifie si la case est occupé : 1 la case est occupé, 0 pas occupé
int estCaseOccupe(Donnees *d, int numero_case){
    if (numero_case == 0 || numero_case >=CASES -1) //A part sur la case départ ou d'arrivé
        return 0;

    for (int i = 0; i < 4; i ++){
        if (d->joueurs[i].est_actif == 1){ //uniquement pour les joeurs encore actif
            for (int j = 0; j < 4; j ++){
                if (d->joueurs[i].lapins[j] == numero_case)
                    return 1; //la case est occupé
            }
        }
    }
    return 0; //La case est libre
}

//Léon
//Verifie si le joueur est eliminé
int estJoueurElimine(Donnees *d, int id_joueur){
    for (int i = 0; i < 4; i ++){
        if (d->joueurs[id_joueur].lapins[i] != -1)

            return 0;
    }
    return 1;
}

//Léon
//Verifie si le joueur suivant est vivant
void passerAuProchainJoueur(Donnees *d){
    int joueurs_vivants = 0; //On part du principe que tout le mond eest mort

    for (int i = 0; i < d->nb_total; i ++){
        if (estJoueurElimine(d, i) == 0){ //Si un joueur n'est pas eliminé
            joueurs_vivants ++; 
        }
    }

    if (joueurs_vivants == 0){ //Si tout le mond eest mort
        printf("MORT\n");
        d->tout_le_monde_mort = 1;

        //Jouer musique
        return;
    }

    int boucler_la_boucle = 0;
    do {
        d->tour_actuel = (d->tour_actuel + 1) % d->nb_total;
        boucler_la_boucle ++;

        if (boucler_la_boucle > 10) //Gestion d'erreur pour eviter les boucles infinies
            break;
    } while (estJoueurElimine(d, d->tour_actuel) == 1);

    printf("Tour du joueur : %d\n", d->tour_actuel + 1);
}

//Léon
//Initialise les positions et parametre dans la partie, des humains comme des ia
void lancerLaPartie(Donnees *d){

    //Variable de base
    d->nb_total = d->nb_humains + d->nb_ia;
    d->tour_actuel = 0;
    d->carte = 0;

    //gestion trou
    d->case_trou = -1;
    d->parcours_trou = 0;

    d->temps_victoire = 0;
    d->tout_le_monde_mort = 0; // On reset la défaite
    d->deja_gagne = 0;

    d->timer_ia = 0;
    d->phase_ia = 0;

    d->id_message_mort = 0; //On reset le message de mort
    d->temps_message_mort = 0; //reset le temps
    for(int k = 0; k < 4; k ++) {
        d->est_deja_mort[k] = 0;
    }
    //Initialisation des couleurs des joueurs
    SDL_Color couleurs[4] = {
        {222,63,156, 255}, //J1
        {59,190,227,255}, //J2
        {160,42,244,255}, //J3
        {223,235,51,255} //J4
    };

    //Positions et activité
    for (int i = 0; i < 4; i ++){
        for (int j = 0; j < 4; j ++){
            d->joueurs[i].lapins[j] = 0;

            
            d->joueurs[i].x_visu[j] = d->plateau[0].rec.x;
            d->joueurs[i].y_visu[j] = d->plateau[0].rec.y;
            
        }

        d->joueurs[i].a_fini = 0;
        d->joueurs[i].couleur = couleurs[i];

        if (i < d->nb_total){
            d->joueurs[i].est_actif = 1;
            if (i < d->nb_humains)
                d->joueurs[i].est_humain = 1;
            else 
                d->joueurs[i].est_humain = 0;
        }
        else {
            d->joueurs[i].est_actif = 0;
        }
    }

    d->etat_actuel = ETAT_JEU; //on entre dans le jeu
    Mix_HaltMusic();
    lancerMusiqueChoix(d, d->choix_affichage); //Musique au choix (selon le theme choisi)    
}


//GESTION IA: 
//Léon
// Simule le déplacement sans bouger le lapin (pour tester)
int calculer_dest_ia(Donnees *d, int pos_depart, int saut) {
    if (pos_depart < 0 || pos_depart >= 27) return -1; //Lapin mort ou arrivé

    int dest = pos_depart;
    int reste = saut;

    while (reste > 0) {
        dest ++;
        if (dest >= 27) 
            return 27;// Arrivé à la carotte

        // Si la case est libre, on consomme un point de mouvement
        if (estCaseOccupe(d, dest) == 0) {
            reste --;
        }
    }
    return dest;
}

//Léon
// IA niveau simple :
void IA_Simple(Donnees *d) {
    int tour = d->tour_actuel;
    int lapins_possibles[4];
    int compte = 0;

    //on liste les lapins qui peuvent bouger
    for (int i = 0; i < 4; i++) {
        int pos = d->joueurs[tour].lapins[i];
        if (pos != -1 && pos != 27) { //if pas mort et pas encore arrivé
            if (calculer_dest_ia(d, pos, d->carte) != -1) { //on vérifie si le deplacement est possible
                lapins_possibles[compte] = i;
                compte++;
            }
        }
    }

    if (compte == 0) 
        return; //Si aucun lapin ne peut bouger, on passe

    //tirage au sort des choix possibles, un nombre entre 0 et compte-1
    int choix_index = rand() % compte; 
    int lapin_choisi = lapins_possibles[choix_index];

    //Oon va a cette destination
    int dest = calculer_dest_ia(d, d->joueurs[tour].lapins[lapin_choisi], d->carte);
    
    
    if (dest == d->case_trou) { //Si on tombe dans le trou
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
        d->joueurs[tour].lapins[lapin_choisi] = -1;
    }
    else { //Si pas de trous
        d->joueurs[tour].lapins[lapin_choisi] = dest;
    }

    //si victoire 
    if (dest == 27) {
        d->deja_gagne = 1;
        d->temps_victoire = SDL_GetTicks();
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
}

//Léon
// IA niveau intermediaire
void IA_Moyenne(Donnees *d) {
    int tour = d->tour_actuel;
    int meilleur_lapin = -1;
    int meilleur_dest = -1;

    //On cherche le meilleur coup
    for (int i = 0; i < 4; i++) {
        int pos = d->joueurs[tour].lapins[i];

        if (pos != -1 && pos != 27) {
            int dest = calculer_dest_ia(d, pos, d->carte);

            if (dest != -1) {
                int danger = (dest == d->case_trou); //pour ne pas tomber dans un trou ouvert

                if (!danger && dest > meilleur_dest) { //Si c'est sûr et qu'on va plus loin que le précédent meilleur coup
                    meilleur_dest = dest;
                    meilleur_lapin = i;
                }
            }
        }
    }

    //si on n'a trouvé aucun coup sûr (tous mènent à un trou ou sont bloqués)
    if (meilleur_lapin == -1) {
        IA_Simple(d); //IA Simple pour jouer n'importe quoi 
        return;
    }

    //on joue le meilleur coup trouvé
    if (meilleur_dest == d->case_trou) {
        // Normalement impossible ici grâce au filtre, mais sécurité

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
        d->joueurs[tour].lapins[meilleur_lapin] = -1;
    }
    else { //la meilleure destination
        d->joueurs[tour].lapins[meilleur_lapin] = meilleur_dest;
    }

    //Victoire :
    if (meilleur_dest == 27) {
        d->deja_gagne = 1;
        d->temps_victoire = SDL_GetTicks();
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
}

//Léon
//return 1 si la case est a risque, 0 sinon
int est_a_risque(Donnees *d, int n) {
    // Vérifie si la case n est dans la liste des trous potentiels
    for(int i = 0; i < 8; i ++) {
        if(d->pos_trou[i] == n) 
            return 1;
    }
    return 0;
}

//Léon
//Calcul une valeur de score pour un certain plateau donné
int calculer_score_ia(Donnees *d) {
    int sc = 0; //Score
    int tour = d->tour_actuel;
    int positions[4]; //positions des lapins
    for(int j = 0; j < 4; j ++) 
        positions[j] = d->joueurs[tour].lapins[j];

    int i, j, temp;
    for (i = 0; i < 4 - 1; i++) {
        for (j = 0; j < 4 - i - 1; j++) {
            //si l'élément actuel est plus petit que le suivant
            if (positions[j] < positions[j + 1]) {
                //On les échange
                temp = positions[j];
                positions[j] = positions[j + 1];
                positions[j + 1] = temp;
            }
        }
    }

    sc += 6 * positions[0]; // Meilleur lapin
    sc += 3 * positions[1];
    sc += 1 * positions[2];

    sc+=200/((28-positions[0])*(28-positions[0]));//Bonus approche victoire
    
    //risque lié au trou
    for (int j = 0; j < 4; j++) {
        if (positions[j] != -1 && est_a_risque(d, positions[j])) {
            //On cherche l'indice du trou dans le cycle de 9 cases
            int k_trou = 0;
            while (k_trou < 9 && d->pos_trou[k_trou] != positions[j]) {
                k_trou++;
            }
            //Malus selon la proximité de l'ouverture du trou
            int n = (int)(fabs(k_trou - d->parcours_trou)) % 9;
            if (n != 0){
                sc -= (32 / (n * n));
            }
            else {
                sc-=30000;
            }
        }
    }
    
  return sc;
}

//Léon
//IA difficile :
void IA_Experte(Donnees *d) {
    int tour = d->tour_actuel;
    int meilleur_lapin = -1;
    float meilleure_ev = -1000000.0f; //Valeur initiale très basse
    int dest_optimale = -1;

    //Tester chaque lapin pour la carte actuelle
    for (int i = 0; i < 4; i++) {
        int pos_actuelle = d->joueurs[tour].lapins[i];
        if (pos_actuelle != -1 && pos_actuelle <= 27) {
            Donnees simu_initiale = *d; //On duplique l'état actuel pour eviter les bugs
            int dest = calculer_dest_ia(&simu_initiale, pos_actuelle, d->carte);
            //Appliquer le coup immédiat
            if (dest == simu_initiale.case_trou) 
                simu_initiale.joueurs[tour].lapins[i] = -1;
            else 
                simu_initiale.joueurs[tour].lapins[i] = dest;
            if (dest == 27) 
                simu_initiale.deja_gagne = 1;

            float ev = calculer_score_ia(&simu_initiale);
            if (ev > meilleure_ev) {
                meilleure_ev = ev;
                meilleur_lapin = i;
                dest_optimale = dest;
            }
        }
    }
    //Appliquer le meilleur choix sur le vrai plateau
    if (meilleur_lapin != -1) {
        if (dest_optimale == d->case_trou) {
            if (d->bruitages_actifs) Mix_PlayChannel(0, d->son_mario_falling, 0);
                d->joueurs[tour].lapins[meilleur_lapin] = -1;
        } 
        else {
            d->joueurs[tour].lapins[meilleur_lapin] = dest_optimale;
        }

        //Gestion de la victoire réelle
        if (dest_optimale == 27) {
            d->deja_gagne = 1;
            d->temps_victoire = SDL_GetTicks();
            Mix_HaltMusic();
            if (d->bruitages_actifs) {
                int r = rand() % 3 + 1;
                if (r == 1) 
                    Mix_PlayChannel(-1, d->son_victoire_kirby, 0);
                else if (r == 2) 
                    Mix_PlayChannel(-1, d->son_victoire_FF, 0);
                else 
                    Mix_PlayChannel(-1, d->son_victoire_mario, 0);
            }
        }
    } 
    else {
        // Si aucun mouvement n'est possible (tous morts/arrivés), sécurité IA_Moye
        IA_Moyenne(d);
    }
}


//Léon
//Gestion genral de l'ia
void gestion_Tour_IA(Donnees *d) {
    printf("L'IA joue avec la carte %d\n", d->carte); //Test a enelever a la fin

    if (d->carte == 4) { //Carotte tiré
        d->case_trou = d->pos_trou[d->parcours_trou % 9]; 
        d->parcours_trou++;
        if (d->bruitages_actifs == 1)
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
    
        //Vérification des chutes
        for (int i = 0; i < 4; i ++){
            if (d->joueurs[i].est_actif == 1){ //equivalent a if (d->joueurs[i].est_actif)
                for (int j = 0; j < 4; j ++){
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
                            d->joueurs[i].lapins[j] = -1;
                        }
                    }
                }
            }
        }
    }
    
   
    else { //carte 1, 2 ou 3
        //Choix difficulté IA :
        if (d->difficulte_ia == 1)
            IA_Simple(d);
        else if (d->difficulte_ia == 2)
            IA_Moyenne(d);
        else if (d->difficulte_ia == 3)
            IA_Experte(d);
    }

    //Fin  du tour
    d->carte = 0;
    passerAuProchainJoueur(d);
}

//Robin
//Libere la memoire pour le son
void nettoyerMusique(Mix_Music* musique) {
    if (NULL != musique) {
        Mix_FreeMusic(musique);
    }
}

//Robin
//Libere la memoire pour les soundeffect
void nettoyerSon(Mix_Chunk* son) {
    if (NULL != son) {
        Mix_FreeChunk(son);
    }
}

//Robin
//nettoie image
void nettoyerImage(SDL_Texture *image) {
    if (NULL != image) {
        SDL_DestroyTexture(image);
    }
}

//Robin
//Eviter toutes les fuites memoires 
void nettoyerPolice(TTF_Font *Police){
    if (NULL != Police) {
        TTF_CloseFont(Police);
    }
}

//Robin
//Pour les fuites de memoire
void nettoyerCurseur(SDL_Cursor *curseur){
    if (NULL != curseur){
        SDL_FreeCursor(curseur);
    }
}

//Robin
//libere toute la memoire allouée
void nettoyer_Tout(Donnees *d) {

//free image :
    nettoyerImage(d->image_dos_carte);
    nettoyerImage(d->image_dos_carte_2);
    nettoyerImage(d->image_carotte_fin);
    nettoyerImage(d->image_carte_1);
    nettoyerImage(d->image_carte_2);
    nettoyerImage(d->image_carte_3);
    nettoyerImage(d->image_carte_4);
    nettoyerImage(d->image_menu);
    nettoyerImage(d->image_presentation);
    nettoyerImage(d->image_presentation_2);
    nettoyerImage(d->image_menu_bois);
    nettoyerImage(d->image_menu_fleche);
    nettoyerImage(d->image_cre_par);

    nettoyerImage(d->image_case_trou_1);
    nettoyerImage(d->image_case_trou_2);
    nettoyerImage(d->image_case_trou_3);
    nettoyerImage(d->image_case_trou_4);
    nettoyerImage(d->image_case_trou_5);
    nettoyerImage(d->image_case_trou_6);

    nettoyerImage(d->image_pave_lapin_1);
    nettoyerImage(d->image_pave_lapin_2);
    nettoyerImage(d->image_pave_lapin_3);
    nettoyerImage(d->image_pave_lapin_4);
    nettoyerImage(d->image_pave_lapin_5);
    nettoyerImage(d->image_pave_lapin_6);

    nettoyerImage(d->image_case_depart_1);
    nettoyerImage(d->image_case_depart_2);
    nettoyerImage(d->image_case_depart_3);
    nettoyerImage(d->image_case_depart_4);
    nettoyerImage(d->image_case_depart_5);
    nettoyerImage(d->image_case_depart_6);

    nettoyerImage(d->image_fond_choix_1);
    nettoyerImage(d->image_fond_choix_2);
    nettoyerImage(d->image_fond_choix_3);
    nettoyerImage(d->image_fond_choix_4);
    nettoyerImage(d->image_fond_choix_5);
    nettoyerImage(d->image_fond_choix_6);

    nettoyerImage(d->image_fond_1);
    nettoyerImage(d->image_fond_2);
    nettoyerImage(d->image_fond_3);
    nettoyerImage(d->image_fond_4);
    nettoyerImage(d->image_fond_5);
    nettoyerImage(d->image_fond_6);

    nettoyerImage(d->image_boussole_1);
    nettoyerImage(d->image_boussole_2);
    nettoyerImage(d->image_boussole_3);
    nettoyerImage(d->image_boussole_4);
    nettoyerImage(d->image_boussole_5);
    nettoyerImage(d->image_boussole_6);

    nettoyerImage(d->image_lapin_ind_1);
    nettoyerImage(d->image_lapin_ind_2);
    nettoyerImage(d->image_lapin_ind_3);
    nettoyerImage(d->image_lapin_ind_4);
    nettoyerImage(d->image_lapin_robot_1);
    nettoyerImage(d->image_lapin_robot_2);
    nettoyerImage(d->image_lapin_robot_3);
    nettoyerImage(d->image_bouton_icone);

    nettoyerImage(d->image_fin_1);
    nettoyerImage(d->image_fin_2);
    nettoyerImage(d->image_fin_3);
    nettoyerImage(d->image_fin_4);
    nettoyerImage(d->image_fin_5);
    nettoyerImage(d->image_fin_6);
    
//Musique 
    //Sound_effect
    nettoyerSon(d->son_plouf);
    nettoyerSon(d->son_mario_falling);
    nettoyerSon(d->son_kratos_falling);
    nettoyerSon(d->son_slipandfall);
    nettoyerSon(d->son_victoire_kirby);
    nettoyerSon(d->son_victoire_mario);
    nettoyerSon(d->son_victoire_FF);
    nettoyerSon(d->son_game);
    nettoyerSon(d->son_cri);
    nettoyerSon(d->son_defaite_mario);
    nettoyerSon(d->son_defaite_among);

    nettoyerSon(d->son_carotte_tour_1);
    nettoyerSon(d->son_carotte_tour_2);
    nettoyerSon(d->son_carotte_tour_3);
    nettoyerSon(d->son_carotte_tour_4);
    nettoyerSon(d->son_carotte_tour_5);
    nettoyerSon(d->son_carotte_tour_6);
     nettoyerSon(d->son_feu_arti);
    //Musique 
    nettoyerMusique(d->musique_jeu_1);
    nettoyerMusique(d->musique_jeu_2);
    nettoyerMusique(d->musique_jeu_3);
    nettoyerMusique(d->musique_jeu_4);
    nettoyerMusique(d->musique_jeu_5);
    nettoyerMusique(d->musique_jeu_6);

    nettoyerMusique(d->musique_menu);
    nettoyerMusique(d->musique_choix);
    nettoyerMusique(d->musique_intro);
        
//Police 
    nettoyerPolice(d->maPolice_Victoire);
    nettoyerPolice(d->maPolice_Petite);
    nettoyerPolice(d->maPolice_Petite_2);
    nettoyerPolice(d->maPolice);
    nettoyerPolice(d->maPolice_Regle);

//Curseur
    nettoyerCurseur(d->curseur_fleche); 
    nettoyerCurseur(d->curseur_main);
    nettoyerCurseur(d->curseur_carotte);

//free renderer et window 
    if(NULL != d->renderer)
        SDL_DestroyRenderer(d->renderer);
    if(NULL != d->window)
        SDL_DestroyWindow(d->window);

//Fermeture de tout 
    Mix_CloseAudio();
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();

}