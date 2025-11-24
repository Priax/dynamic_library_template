CC = g++
CFLAGS = -Wall -Wextra -std=c++17 -g3 -fPIC -I$(SRC_DIR)
LDFLAGS = -ldl
LIBS = -shared -lncurses -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio
SRC_DIR = src
OBJ_DIR = obj
BUILD_DIR = build
SO_DIR = lib
PLUGIN_DIR = $(SRC_DIR)/plugins

PLUGIN1_SRC = $(PLUGIN_DIR)/plugin1.cpp
PLUGIN2_SRC = $(PLUGIN_DIR)/plugin2.cpp
NCURSES_PLUGIN_SRC = $(PLUGIN_DIR)/NcursesPlugin.cpp
SFML_PLUGIN_SRC = $(PLUGIN_DIR)/SFMLPlugin.cpp
MAIN_SRC = $(SRC_DIR)/main.cpp

PLUGIN1_OBJ = $(OBJ_DIR)/plugin1.o
PLUGIN2_OBJ = $(OBJ_DIR)/plugin2.o
NCURSES_PLUGIN_OBJ = $(OBJ_DIR)/NcursesPlugin.o
SFML_PLUGIN_OBJ = $(OBJ_DIR)/SFMLPlugin.o
MAIN_OBJ = $(OBJ_DIR)/main.o

PLUGIN1_LIB = $(SO_DIR)/libplugin1.so
PLUGIN2_LIB = $(SO_DIR)/libplugin2.so
NCURSES_PLUGIN_LIB = $(SO_DIR)/libNcursesPlugin.so
SFML_PLUGIN_LIB = $(SO_DIR)/libSFMLPlugin.so
MAIN_BIN = $(BUILD_DIR)/main

all: $(PLUGIN1_LIB) $(PLUGIN2_LIB) $(NCURSES_PLUGIN_LIB) $(SFML_PLUGIN_LIB) $(MAIN_BIN)

$(PLUGIN1_LIB): $(PLUGIN1_SRC)
	@mkdir -p $(SO_DIR)
	$(CC) $(CFLAGS) $(PLUGIN1_SRC) $(LIBS) -o $(PLUGIN1_LIB)

$(PLUGIN2_LIB): $(PLUGIN2_SRC)
	@mkdir -p $(SO_DIR)
	$(CC) $(CFLAGS) $(PLUGIN2_SRC) $(LIBS) -o $(PLUGIN2_LIB)

$(NCURSES_PLUGIN_LIB): $(NCURSES_PLUGIN_SRC)
	@mkdir -p $(SO_DIR)
	$(CC) $(CFLAGS) $(NCURSES_PLUGIN_SRC) $(LIBS) -o $(NCURSES_PLUGIN_LIB)

$(SFML_PLUGIN_LIB): $(SFML_PLUGIN_SRC)
	@mkdir -p $(SO_DIR)
	$(CC) $(CFLAGS) $(SFML_PLUGIN_SRC) $(LIBS) -o $(SFML_PLUGIN_LIB)

$(MAIN_BIN): $(PLUGIN1_LIB) $(PLUGIN2_LIB) $(NCURSES_PLUGIN_LIB) $(SFML_PLUGIN_LIB) $(MAIN_SRC)
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) $(MAIN_SRC) $(LDFLAGS) -o $(MAIN_BIN)

push:
	@echo "Usage: make push-\"message\""
	@exit 1

push-%:
	@(find . -type f -name "#.#" -delete -o -name "*~" -delete)
	@(git add .)
	@(git commit -m "$*")
	@(git push)

clean:
	@rm -rf $(OBJ_DIR) $(BUILD_DIR) $(SO_DIR)
	@echo "Objets et dossiers de build supprimés."

fclean: clean
	@rm -f $(PLUGIN1_LIB) $(PLUGIN2_LIB) $(NCURSES_PLUGIN_LIB) $(SFML_PLUGIN_LIB)
	@echo "Fichiers .so supprimés."

re: fclean all
	@echo "Tout est nettoyé et recompilé."

.PHONY: all clean fclean re push

