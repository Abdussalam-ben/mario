# Compilateur et options

# SDL externe pour Windows
EXTERN_DIR = extern
SDL_INCLUDE_DIR = $(EXTERN_DIR)/include
SDL_LIB_DIR = $(EXTERN_DIR)/lib
SDL_DLL_DIR = $(EXTERN_DIR)/bin

ifeq ($(OS),Windows_NT)
    SDL_CFLAGS = -I$(SDL_INCLUDE_DIR)
    SDL_LIBS = -L$(SDL_LIB_DIR) -lmingw32 -lSDL2main -lSDL2 -lSDL2_image
else
    SDL_CFLAGS = $(shell sdl2-config --cflags)
    SDL_LIBS = $(shell sdl2-config --libs) -lSDL2_image
endif

CC = g++
DOXY = doxygen
CFLAGS = -std=c++11 -Wall -Wextra -Wconversion -pedantic -ggdb

# Dossiers

SRC_DIR = src
CORE_DIR = $(SRC_DIR)/core
TEST_DIR = $(CORE_DIR)/test_regression
TEXT_DIR = $(SRC_DIR)/text
GRAPHIC_DIR = $(SRC_DIR)/graphic
OBJ_DIR = obj
BIN_DIR = bin
DOC_DIR = doc

# Cible par défaut


all : $(BIN_DIR)/TextGame

# Cible générant tous les tests de régression

test : $(BIN_DIR)/testVec2 \
	   $(BIN_DIR)/testRect \
	   $(BIN_DIR)/testEntity \
	   $(BIN_DIR)/testPlayer \
	   $(BIN_DIR)/testEnemy \
	   $(BIN_DIR)/testItem \
	   $(BIN_DIR)/testMovingPlatform \
	   $(BIN_DIR)/testFireBall \
	   $(BIN_DIR)/testLevel \
	   $(BIN_DIR)/testGame \
	   $(BIN_DIR)/testGameTextMode \

# Executables de jeu 

# 1) Mode texte 


$(BIN_DIR)/GraphicGame : 	$(OBJ_DIR)/GraphicGame.o \
							$(OBJ_DIR)/GameGraphicMode.o \
							$(OBJ_DIR)/SDLContext.o \
							$(OBJ_DIR)/TextureManager.o \
							$(OBJ_DIR)/Game.o \
							$(OBJ_DIR)/Level.o \
							$(OBJ_DIR)/Player.o \
							$(OBJ_DIR)/Enemy.o \
							$(OBJ_DIR)/Item.o \
							$(OBJ_DIR)/MovingPlatform.o \
							$(OBJ_DIR)/FireBall.o \
							$(OBJ_DIR)/MysteryTile.o \
							$(OBJ_DIR)/Entity.o \
							$(OBJ_DIR)/Vec2.o \
							$(OBJ_DIR)/Rect.o
	$(CC) $(CFLAGS) $^ $(SDL_LIBS) -o $@

$(BIN_DIR)/TextGame : $(OBJ_DIR)/TextGame.o \
                      $(OBJ_DIR)/GameTextMode.o \
                      $(OBJ_DIR)/Game.o \
                      $(OBJ_DIR)/Level.o \
                      $(OBJ_DIR)/Player.o \
                      $(OBJ_DIR)/Enemy.o \
                      $(OBJ_DIR)/Item.o \
                      $(OBJ_DIR)/MovingPlatform.o \
                      $(OBJ_DIR)/FireBall.o \
					  $(OBJ_DIR)/MysteryTile.o \
                      $(OBJ_DIR)/Entity.o \
					  $(OBJ_DIR)/Vec2.o \
					  $(OBJ_DIR)/Rect.o
	$(CC) $(CFLAGS) $^ -o $@
	


# Executables test de régression

$(BIN_DIR)/testRect : $(OBJ_DIR)/testRect.o $(OBJ_DIR)/Rect.o 
	$(CC) $(CFLAGS) $^ -o $@

$(BIN_DIR)/testVec2 : $(OBJ_DIR)/testVec2.o $(OBJ_DIR)/Vec2.o
	$(CC) $(CFLAGS) $^ -o $@

$(BIN_DIR)/testEnemy : $(OBJ_DIR)/testEnemy.o $(OBJ_DIR)/Enemy.o $(OBJ_DIR)/Entity.o $(OBJ_DIR)/Rect.o $(OBJ_DIR)/Vec2.o
	$(CC) $(CFLAGS) $^ -o $@

$(BIN_DIR)/testPlayer : $(OBJ_DIR)/testPlayer.o $(OBJ_DIR)/Player.o $(OBJ_DIR)/Entity.o $(OBJ_DIR)/Rect.o $(OBJ_DIR)/Vec2.o
	$(CC) $(CFLAGS) $^ -o $@

$(BIN_DIR)/testFireBall : $(OBJ_DIR)/testFireBall.o $(OBJ_DIR)/FireBall.o $(OBJ_DIR)/Entity.o $(OBJ_DIR)/Rect.o $(OBJ_DIR)/Vec2.o
	$(CC) $(CFLAGS) $^ -o $@

$(BIN_DIR)/testEntity : $(OBJ_DIR)/testEntity.o $(OBJ_DIR)/Entity.o $(OBJ_DIR)/Rect.o $(OBJ_DIR)/Vec2.o
	$(CC) $(CFLAGS) $^ -o $@

$(BIN_DIR)/testItem : $(OBJ_DIR)/testItem.o $(OBJ_DIR)/Item.o $(OBJ_DIR)/Entity.o $(OBJ_DIR)/Rect.o $(OBJ_DIR)/Vec2.o
	$(CC) $(CFLAGS) $^ -o $@

$(BIN_DIR)/testMovingPlatform : $(OBJ_DIR)/testMovingPlatform.o $(OBJ_DIR)/MovingPlatform.o $(OBJ_DIR)/Entity.o $(OBJ_DIR)/Rect.o $(OBJ_DIR)/Vec2.o
	$(CC) $(CFLAGS) $^ -o $@

$(BIN_DIR)/testLevel : $(OBJ_DIR)/testLevel.o \
					   $(OBJ_DIR)/Level.o \
					   $(OBJ_DIR)/Enemy.o \
					   $(OBJ_DIR)/Item.o \
					   $(OBJ_DIR)/MovingPlatform.o \
					   $(OBJ_DIR)/FireBall.o \
					   $(OBJ_DIR)/Entity.o \
					   $(OBJ_DIR)/Rect.o \
					   $(OBJ_DIR)/Vec2.o
	$(CC) $(CFLAGS) $^ -o $@

$(BIN_DIR)/testGame : $(OBJ_DIR)/testGame.o \
			          $(OBJ_DIR)/Game.o \
					  $(OBJ_DIR)/Level.o \
					  $(OBJ_DIR)/Player.o \
					  $(OBJ_DIR)/Enemy.o \
					  $(OBJ_DIR)/Entity.o \
					  $(OBJ_DIR)/Item.o \
					  $(OBJ_DIR)/MovingPlatform.o \
					  $(OBJ_DIR)/FireBall.o \
					  $(OBJ_DIR)/Rect.o \
					  $(OBJ_DIR)/Vec2.o
	$(CC) $(CFLAGS) $^ -o $@

$(BIN_DIR)/testGameTextMode : $(OBJ_DIR)/testGameTextMode.o \
							  $(OBJ_DIR)/GameTextMode.o \
							  $(OBJ_DIR)/Game.o \
							  $(OBJ_DIR)/Level.o \
							  $(OBJ_DIR)/Player.o \
							  $(OBJ_DIR)/Enemy.o \
							  $(OBJ_DIR)/Entity.o \
							  $(OBJ_DIR)/Item.o \
							  $(OBJ_DIR)/MovingPlatform.o \
							  $(OBJ_DIR)/FireBall.o \
							  $(OBJ_DIR)/Rect.o \
							  $(OBJ_DIR)/Vec2.o
	$(CC) $(CFLAGS) $^ -o $@



# Fichiers objets 

# 1) Fichiers objets de core 

$(OBJ_DIR)/Game.o : $(CORE_DIR)/Game.cpp
	$(CC) $(CFLAGS) -c $^ -o $@ 

$(OBJ_DIR)/Level.o : $(CORE_DIR)/Level.cpp
	$(CC) $(CFLAGS) -c $^ -o $@ 

$(OBJ_DIR)/Entity.o : $(CORE_DIR)/Entity.cpp
	$(CC) $(CFLAGS) -c $^ -o $@ 

$(OBJ_DIR)/Player.o : $(CORE_DIR)/Player.cpp
	$(CC) $(CFLAGS) -c $^ -o $@ 

$(OBJ_DIR)/Enemy.o : $(CORE_DIR)/Enemy.cpp
	$(CC) $(CFLAGS) -c $^ -o $@ 

$(OBJ_DIR)/Item.o : $(CORE_DIR)/Item.cpp
	$(CC) $(CFLAGS) -c $^ -o $@ 

$(OBJ_DIR)/MovingPlatform.o : $(CORE_DIR)/MovingPlatform.cpp
	$(CC) $(CFLAGS) -c $^ -o $@ 

$(OBJ_DIR)/FireBall.o : $(CORE_DIR)/FireBall.cpp
	$(CC) $(CFLAGS) -c $^ -o $@ 

$(OBJ_DIR)/MysteryTile.o : $(CORE_DIR)/MysteryTile.cpp
	$(CC) $(CFLAGS) -c $^ -o $@ 

$(OBJ_DIR)/Rect.o : $(CORE_DIR)/Rect.cpp
	$(CC) $(CFLAGS) -c $^ -o $@ 

$(OBJ_DIR)/Vec2.o : $(CORE_DIR)/Vec2.cpp
	$(CC) $(CFLAGS) -c $^ -o $@ 

# 2) Fichiers objets de test_regression

$(OBJ_DIR)/testGameTextMode.o : $(TEST_DIR)/testGameTextMode.cpp
	$(CC) $(CFLAGS) -c $^ -o $@ 

$(OBJ_DIR)/testGame.o : $(TEST_DIR)/testGame.cpp
	$(CC) $(CFLAGS) -c $^ -o $@ 

$(OBJ_DIR)/testLevel.o : $(TEST_DIR)/testLevel.cpp
	$(CC) $(CFLAGS) -c $^ -o $@ 

$(OBJ_DIR)/testEntity.o : $(TEST_DIR)/testEntity.cpp
	$(CC) $(CFLAGS) -c $^ -o $@ 

$(OBJ_DIR)/testPlayer.o : $(TEST_DIR)/testPlayer.cpp
	$(CC) $(CFLAGS) -c $^ -o $@ 

$(OBJ_DIR)/testEnemy.o : $(TEST_DIR)/testEnemy.cpp
	$(CC) $(CFLAGS) -c $^ -o $@ 

$(OBJ_DIR)/testItem.o : $(TEST_DIR)/testItem.cpp
	$(CC) $(CFLAGS) -c $^ -o $@ 

$(OBJ_DIR)/testMovingPlatform.o : $(TEST_DIR)/testMovingPlatform.cpp
	$(CC) $(CFLAGS) -c $^ -o $@ 

$(OBJ_DIR)/testFireBall.o : $(TEST_DIR)/testFireBall.cpp
	$(CC) $(CFLAGS) -c $^ -o $@ 

$(OBJ_DIR)/testVec2.o : $(TEST_DIR)/testVec2.cpp
	$(CC) $(CFLAGS) -c $^ -o $@ 

$(OBJ_DIR)/testRect.o : $(TEST_DIR)/testRect.cpp
	$(CC) $(CFLAGS) -c $^ -o $@ 


# 3) Fichiers objets de text

$(OBJ_DIR)/TextGame.o : $(TEXT_DIR)/TextGame.cpp
	$(CC) $(CFLAGS) -c $^ -o $@

$(OBJ_DIR)/GameTextMode.o : $(TEXT_DIR)/GameTextMode.cpp
	$(CC) $(CFLAGS) -c $^ -o $@


# 4) Fichiers objets de graphic
$(OBJ_DIR)/SDLContext.o : $(GRAPHIC_DIR)/SDLContext.cpp
	$(CC) $(CFLAGS) $(SDL_CFLAGS) -c $^ -o $@

$(OBJ_DIR)/TextureManager.o : $(GRAPHIC_DIR)/TextureManager.cpp
	$(CC) $(CFLAGS) $(SDL_CFLAGS) -c $^ -o $@

$(OBJ_DIR)/GameGraphicMode.o : $(GRAPHIC_DIR)/GameGraphicMode.cpp
	$(CC) $(CFLAGS) $(SDL_CFLAGS) -c $^ -o $@

$(OBJ_DIR)/GraphicGame.o : $(GRAPHIC_DIR)/GraphicGame.cpp
	$(CC) $(CFLAGS) $(SDL_CFLAGS) -c $^ -o $@

# Création des dossiers bin et obj si inexistants

$(BIN_DIR) : 
	mkdir -p $@

$(OBJ_DIR) : 
	mkdir -p $@
# Documentation

docu:
	$(DOXY) $(DOC_DIR)/doxyfile
	

# Nettoyage 

ifeq ($(OS),Windows_NT)
clean:
	-del /Q $(OBJ_DIR)\*.o 2>NUL
	-del /Q $(BIN_DIR)\*   2>NUL
else

clean:

	rm -rf $(OBJ_DIR)/*.o $(BIN_DIR)/* $(DOC_DIR)/html

endif