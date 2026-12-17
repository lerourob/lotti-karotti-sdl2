CROQUE CAROTTE (C++ / SDL2)
=============================================================================

Une adaptation numérique du célèbre jeu de société de Ravensburger.
Développé en langage C++ avec la bibliothèque graphique SDL2. (Source : Ravensburger)

BUT DU JEU 
-----------------------------------------------------------------------------
Le but est d'être le premier à amener l'un de ses 4 lapins au sommet de la
colline, sur la case de la Carotte géante. 
Mais attention : le chemin est piégé ! Des trous s'ouvrent soudainement et 
les lapins tombent dedans.

RÈGLES DU JEU 
-----------------------------------------------------------------------------
- Plateau : Un parcours en spirale vers le sommet.
- Joueurs : 2 à 4 joueurs (Humains ou Ordinateur).
- Chaque joueur dispose de 4 lapins.

DÉROULEMENT D'UN TOUR :
1. Le joueur tire une carte :
   - Carte "1, 2 ou 3 cases" : Le joueur avance un de ses lapins du nombre indiqué.
   - Carte "Carotte" : Le joueur doit tourner la carotte géante au sommet.
2. Déplacements :
   - On saute par-dessus les lapins adverses (ils ne comptent pas comme des cases).
   - Si un lapin termine son mouvement sur un trou ouvert, il disparait !
3. La Carotte (Le Piège) :
   - Tourner la carotte ouvre un trou aléatoire sur le plateau.
   - Si un lapin se trouve sur ce trou à ce moment-là, il tombe et est éliminé.

CONDITION DE VICTOIRE :
- Pour gagner, il faut atteindre la case finale (la Carotte).

FONCTIONNALITÉS 
----------------------------------------------------------------------------
- Graphismes : Interface complète, animations fluides et gestion des sprites.
- Audio : Musiques d'ambiance dynamiques (selon les thèmes) et bruitages (chutes, victoires).
- Adversaire Ordianteur :
  - Mode Facile (Aléatoire)
  - Mode Moyen (Prudent : évite les trous ouverts)
  - Mode Difficile (Stratège : anticipe les pièges et vise la victoire)
- Interface : Menus interactifs, réglages du son, choix des thèmes visuels.

PRÉREQUIS
---------------------------------------------------------------------------
Le jeu nécessite les bibliothèques SDL2 suivantes :
- SDL2 (Coeur)
- SDL2_image (Images)
- SDL2_mixer (Sons)
- SDL2_ttf (Textes)

INSTALLATION ET COMPILATION 
---------------------------------------------------------------------------
>>> MACOS (Recommandé avec ce Makefile) :

1. Installer les dépendances via Homebrew :
   brew install sdl2 sdl2_image sdl2_mixer sdl2_ttf

2. Compiler le jeu :
   Ouvrez un terminal dans le dossier du projet et tapez :
   make

3. Lancer le jeu :
   ./Croque_carotte

>>> LINUX (Debian/Ubuntu) :

1. Installer les dépendances :
   sudo apt-get install libsdl2-dev libsdl2-image-dev libsdl2-mixer-dev libsdl2-ttf-dev build-essential

2. Compiler (Le Makefile fourni est spécifique macOS, utilisez ceci) :
   g++ *.cpp -o Croque_carotte -lSDL2 -lSDL2_image -lSDL2_mixer -lSDL2_ttf

3. Lancer :
   ./Croque_carotte

>>> WINDOWS :

1. Méthode recommandée : Code::Blocks ou Visual Studio.
2. Créer un nouveau projet SDL2.
3. Ajouter tous les fichiers .cpp et .h du dossier.
4. Lier les bibliothèques (Linker settings) : -lmingw32 -lSDL2main -lSDL2 -lSDL2_image -lSDL2_mixer -lSDL2_ttf
5. IMPORTANT : Copier les fichiers .dll (SDL2.dll, etc.) et le dossier "images" à côté de l'exécutable généré.

STRUCTURE DU PROJET
--------------------------------------------------------------------------------
main.cpp           : Point d'entrée, boucle principale.
u1-interface.h/cpp : Structures de données et initialisation.
u2-dessin.h/cpp    : Fonctions d'affichage et dessins (SDL_Renderer).
u3-callbacks.h/cpp : Gestion des événements (clics, IA, logique).
u4-fonctions.h/cpp : Logique du jeu (déplacements, règles).
image/             : Dossier contenant les images et textures.
musique/           : Dossier contenant les musiques et bruitages.
police/            : Dossier contenant les polices d'écriture (.ttf).

CRÉDITS
--------------------------------------------------------------------------------
Développé par : LE ROUX Robin, WIATR Léon, MALZAHN Emilien
Cadre : Projet étudiant PHELMA
Ressources graphiques/sonores : 
Ce projet a été réalisé dans un cadre strictement éducatif et non lucratif.
- Les mécaniques de jeu sont basées sur "Croque Carotte" (Ravensburger).
- Les effets sonores et musiques (Mario, Kirby, Among Us, Final Fantasy, Zelda, Nintendogs, Undertale, Elden Ring, Super Smash Bros) sont la propriété de leurs ayants droit respectifs (Nintendo, Innersloth, Square Enix, etc.).
- Certaines images proviennent de ressources libres ou ont été adaptées pour le projet, d'autres sont dessinées par une artiste : RAMBAUD Anaïs

=============================================================================
