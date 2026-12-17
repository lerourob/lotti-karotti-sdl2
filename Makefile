#NOM DU PROGRAMME
NAME = Croque_carotte

#COMPILATEUR ET OPTIONS
CC = g++

# Options de compilation (CFLAGS)
# -Wall -Wextra : Affiche les avertissements
# -I... : Où trouver les fichiers .h 
CFLAGS = -Wall -Wextra -std=c++11 -I/opt/homebrew/include

# Options d'édition de liens (LDFLAGS)
# -L... : Où trouver les bibliothèques compilées
# -l... : Les bibliothèques à lier
LDFLAGS = -L/opt/homebrew/lib \
          -lSDL2 -lSDL2_image -lSDL2_mixer -lSDL2_ttf \
          -framework CoreVideo -framework IOKit -framework Cocoa -framework Carbon

#FICHIERS SOURCES
# Liste de tous les fichiers .c
SRC = main.cpp \
      u1-interface.cpp \
      u2-dessin.cpp \
      u3-callbacks.cpp \
	  u4-fonctions.cpp

#FICHIERS OBJETS
# Transforme automatiquement la liste des .c en .o 
OBJ = $(SRC:.cpp=.o)

# --- RÈGLES ---

#make
all: $(NAME)

# Crée l'exécutable $(NAME) à partir des objets $(OBJ)
# $@ remplace le nom de la cible (ici "Croque_carote")
# $^ remplace la liste des dépendances (ici "main.o dessin.o")
$(NAME): $(OBJ)
	$(CC) $(OBJ) -o $@ $(LDFLAGS)
	@echo "Compilation terminée avec succès ! tapez ./Croque_carotte pour lancer le jeu"

#LA COMPILATION SÉPARÉE
# $< remplace le fichier source (ex: main.c)
# $@ remplace le fichier cible (ex: main.o)
%.o: %.cpp
	$(CC) -O3 $(CFLAGS) -c $< -o $@

#LE MÉNAGE
# Supprime les fichiers .o temporaires
clean:
	rm -f $(OBJ)
	@echo "Fichiers objets supprimés."

# LE GRAND MÉNAGE
# Supprime les .o ET l'exécutable
fclean: clean
	rm -f $(NAME)
	@echo "Exécutable supprimé."

# TOUT REFAIRE
re: fclean all

# Sécurité 
.PHONY: all clean fclean re