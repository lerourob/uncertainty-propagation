NAME = TP_Physique

#COMPILATEUR ET OPTIONS
CC = gcc

# Options de compilation (CFLAGS)
# -Wall -Wextra : Affiche les avertissements
# -I... : Où trouver les fichiers .h 
CFLAGS = -Wall -Wextra -I/opt/homebrew/include

LDFLAGS = -L/opt/homebrew/lib 

#FICHIERS SOURCES
# Liste de tous les fichiers .c
SRC = main.c \
      fonction.c 

#FICHIERS OBJETS
# Transforme automatiquement la liste des .c en .o 
OBJ = $(SRC:.c=.o)


# --- RÈGLES ---

#make
all: $(NAME)

# Crée l'exécutable $(NAME) à partir des objets $(OBJ)
# $@ remplace le nom de la cible (ici "Croque_carote")
# $^ remplace la liste des dépendances (ici "main.o dessin.o")
$(NAME): $(OBJ)
	$(CC) $(OBJ) -o $@ $(LDFLAGS)
	@echo "Compilation terminée avec succès ! tapez ./TP_Physique pour lancer le programme"

#LA COMPILATION SÉPARÉE
# $< remplace le fichier source (ex: main.c)
# $@ remplace le fichier cible (ex: main.o)
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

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