#ifndef CONSTANTS_H
#define CONSTANTS_H 

#include <string>
#include <vector>

/**
 * @file Constants.h
 * @brief Regroupe les constantes globales du jeu.
 *
 * Les dimensions sont exprimées en pixels.
 * Les vitesses sont exprimées en pixels par seconde.
 * Les accélérations sont exprimées en pixels par seconde carrée.
 * Les durées sont exprimées en secondes.
 */



// =========================
// Player
// =========================

const unsigned int PLAYER_LIVES = 3;

const float PLAYER_WIDTH  = 16.f; // largeur du joueur (px)
const float PLAYER_HEIGHT = 16.f; // hauteur du joueur (px)

const float TALL_PLAYER_HEIGHT = 32.f; // hauteur du joueur quand il est grand ou feu.

const float PLAYER_MAX_VX   = 150.f;  // vitesse horizontale max
const float PLAYER_ACCEL_X  = 2400.f; // accélération horizontale 
const float FRICTION        = 2400.f; //décélération horizontale au sol

const float GRAVITY         = 1200.f;  // gravité appliquée au joueur  
const float MAX_FALL_SPEED  = 600.f;   // vitesse maximale de chute 
const float JUMP_SPEED      = 420.f;   // vitesse initiale du saut 

const float PLAYER_BOUNCE_Y_SPEED = 50.f; // rebond après collision/saut sur ennemi
const float PLAYER_BOUNCE_X_SPEED = 350.f; // rebond après collision latérale avec ennemi -> joueur prend un dégât
const float PLAYER_INVULNERABILITY_DURATION = 1.0f; // durée d'invulnérabilité après collision avec un ennemi

const unsigned int MOVING_STATE_UPDATE_TIMER = 120;

// =========================
// Enemy
// =========================

const float ENEMY_WIDTH = 16.f; // largeur de l'ennemi
const float ENEMY_HEIGHT = 16.f; // hauteur de l'ennemy
const float ENEMY_VELOCITY_X = 80.f; // vitesse horizontale 


// =========================
// Item
// =========================

const float COIN_WIDTH = 8.f;
const float COIN_HEIGHT = 16.f;

const float MUSHROOM_WIDTH = 16.f;
const float MUSHROOM_HEIGHT = 16.f;

const float FLOWER_WIDTH = 16.f;
const float FLOWER_HEIGHT = 16.f;

// =========================
// FireBall
// =========================

const float FIREBALL_WIDTH = 8.f; // largeur de la boule de feu
const float FIREBALL_HEIGHT = 8.f; // hauteur de la boule de feu
const float FIREBALL_SPEED = 5.f; // vitesse de la boule de feu
const float FIREBALL_TTL = 3.f; // durée de vie (time to live)

// =========================
// MovingPlatform
// =========================

const float MOVINGPLATFORM_WIDTH = 32.f; // largeur de la plateforme
const float MOVINGPLATFORM_HEIGHT = 8.f; // hauteur de la plateforme
const float MOVINGPLATFORM_SPEED = 5.f; // vitesse de la plateforme
const float PLATFORM_AMPLITUDE = 128.f; // amplitude du mouvement


// =========================
// Level
// =========================

const float TILE_SIZE = 16.f; // taille d'une tuile



// =========================
// Game
// =========================

const float INITIAL_TIMER = 300.f; // temps initial de la partie
const std::string BEST_SCORE_FOLDER_PATH = "assets/score/"; // chemin vers le dossier des scores
const unsigned int SCORE_ENEMY_ELIMINATED = 100; // score ajouté lors de l'élimination d'un ennemi par le joueur 
const unsigned int SCORE_COIN_COLLECTED = 10; // score ajouté lors de la collecte d'une pièce par le joueur 
const unsigned int SCORE_MUSHROOM_COLLECTED = 30; // score ajouté lors de la collecte d'un champignon par le joueur (alors qu'il est grand ou en feu) 
const unsigned int SCORE_FIREFLOWER_COLLECTED = 50; // score ajouté lors de la collecte d'une fleur de feu par le joueur (alors qu'il est déjà en feu) 


// =========================
// GameTextMode
// =========================
const float FRAME_TIME = 1.f / 60.f; // durée d'une frame à 60 FPS 
const int STEPS_PER_INPUT = 12; // nombre d'itérations par input
const std::vector<unsigned int> AVAILABLE_LEVELS = {0,1,2}; // tableau des niveaux disponibles
const unsigned int NB_ROWS_TERMINAL = 20;
const unsigned int NB_COLS_TERMINAL = 130;


// =========================
// SDLContext
// =========================

const std::string GAME_NAME = "SuperMario++"; // titre du jeu
const unsigned int WINDOW_WIDTH = 768; 
const unsigned int WINDOW_HEIGHT = 720; 
const unsigned int WINDOW_NES_WIDTH = 256;// largeur de l'écran NES
const unsigned int WINDOW_NES_HEIGHT = 240; // hauteur de l'écran NES



// =========================
// GameGraphicMode
// =========================

const std::string SPRITES_FOLDER = "assets/sprites/";




#endif