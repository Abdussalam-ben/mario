#include "Level.h"
#include <fstream>
#include <iostream>
#include <cassert>

using namespace std;

Level::Level(const string & filePath){

    ifstream levelFile(filePath);
    assert(levelFile.is_open());

    unsigned int id, dimx, dimy;
    char c;
    unsigned int nbSpawnPosition = 0, nbEndPosition = 0; // variable de controle du format de fichier -> un seul point d'apparition / drapeau de fin 

    levelFile >> id >> dimx >> dimy; // on récupère l'idLevel, sa largeur et sa hauteur.
    assert(levelFile.good()); // vérifie que la lecture s'est bien passée (good() retourne true si aucun flag d'erreur n'a été levé lors de la lecture)
    // assert(id >= 0);
    assert(dimx > 0);
    assert(dimy > 0);
    for (unsigned int y = 0; y < dimy; y++){

        for (unsigned int x = 0; x < dimx; x++){
            
            levelFile >> c;
            assert(levelFile.good());

            switch(c){

                case '.':
                    tileMap.push_back(TileType::Empty);
                    break;

                case '#':
                    tileMap.push_back(TileType::Ground);
                    break;

                case 'B':
                    tileMap.push_back(TileType::Breakable);
                    break;

                case 'U':
                    tileMap.push_back(TileType::Unbreakable);
                    break;

                case 'T' :
                    tileMap.push_back(TileType::Pipe);
                    break;

                case '?':
                {
                    Vec2 positionMysteryTile = Vec2(static_cast<float>(x)*TILE_SIZE, static_cast<float>(y)* TILE_SIZE);
                    MysteryTile m(positionMysteryTile, ItemType::Mushroom); // a modifier : comportement doit être aléatoire
                    initalMysteryTiles.push_back(m);
                    tileMap.push_back(TileType::Mystery);
                    break;
                }

                case 'S' : // point d'apparition du joueur
                {
                    float xSpawn = static_cast<float>(x) * TILE_SIZE;
                    float ySpawn = (static_cast<float>(y) + 1.f) * TILE_SIZE - PLAYER_HEIGHT; // on ne prend pas y * TILESIZE car sinon le joueur apparait au dessus de la tuile de spawn : or on veut qu'il apparaisse sur le bord bas de la tuile

                    spawnPosition = Vec2(xSpawn, ySpawn);
                    nbSpawnPosition++;
                    tileMap.push_back(TileType::Empty);
                    break;
                }

                case 'F' : // drapeau de fin
                    endPosition = Vec2(static_cast<float>(x)*TILE_SIZE, static_cast<float>(y) * TILE_SIZE); 
                    nbEndPosition++;
                    tileMap.push_back(TileType::Empty);
                    break;

                case 'G' : // ennemi goomba
                {
                    Vec2 positionGoomba = Vec2(static_cast<float>(x)*TILE_SIZE, static_cast<float>(y)* TILE_SIZE);
                    Enemy goomba(positionGoomba, EnemyType::Goomba);
                    initialEnemies.push_back(goomba);
                    tileMap.push_back(TileType::Empty);
                    break;
                }

                case 'K' : // ennemi koopa
                {
                    Vec2 positionKoopa = Vec2(static_cast<float>(x)*TILE_SIZE, static_cast<float>(y)* TILE_SIZE);
                    Enemy koopa(positionKoopa, EnemyType::Koopa);
                    initialEnemies.push_back(koopa);
                    tileMap.push_back(TileType::Empty);
                    break;
                }

                case 'C' : // item pièce
                {
                    Vec2 positionPiece = Vec2(static_cast<float>(x)*TILE_SIZE + (TILE_SIZE - COIN_WIDTH) / 2.f, static_cast<float>(y) * TILE_SIZE + (TILE_SIZE - COIN_HEIGHT) / 2.f); // centre l'item dans la tuile. 
                    Item piece(positionPiece, ItemType::Coin);
                    initialItems.push_back(piece);
                    tileMap.push_back(TileType::Empty);
                    break;
                }

                case 'M' : // item champignon
                {
                    Vec2 positionMushroom = Vec2(static_cast<float>(x)*TILE_SIZE + (TILE_SIZE - MUSHROOM_WIDTH) / 2.f, static_cast<float>(y) * TILE_SIZE + (TILE_SIZE - MUSHROOM_HEIGHT) / 2.f);
                    Item mushroom(positionMushroom, ItemType::Mushroom);
                    initialItems.push_back(mushroom);
                    tileMap.push_back(TileType::Empty);
                    break;
                }

                case 'L' : // item fleur de feu
                {
                    Vec2 positionFireFlower = Vec2(static_cast<float>(x)*TILE_SIZE + (TILE_SIZE - FLOWER_WIDTH) / 2.f, static_cast<float>(y) * TILE_SIZE + (TILE_SIZE - FLOWER_HEIGHT) / 2.f);
                    Item fireFlower(positionFireFlower, ItemType::FireFlower);
                    initialItems.push_back(fireFlower);
                    tileMap.push_back(TileType::Empty);
                    break;
                }

                case 'H' : // platforme mobile, axe horizontal
                {
                    Vec2 positionPlatform = Vec2(static_cast<float>(x)*TILE_SIZE, static_cast<float>(y)* TILE_SIZE);
                    MovingPlatform platform(positionPlatform, PLATFORM_AMPLITUDE, PlatformAxis::Horizontal);
                    initialPlatforms.push_back(platform);
                    tileMap.push_back(TileType::Empty);
                    break;
                }

                case 'V' : // platforme mobile, axe vertical
                {
                    Vec2 positionPlatform = Vec2(static_cast<float>(x)*TILE_SIZE, static_cast<float>(y) * TILE_SIZE);
                    MovingPlatform platform(positionPlatform, PLATFORM_AMPLITUDE, PlatformAxis::Vertical);
                    initialPlatforms.push_back(platform);
                    tileMap.push_back(TileType::Empty);
                    break;
                }

                default:
                    assert(false && "Caractere invalide dans la tilemap");
                    break;
            }

        }
    }
    
    
    idLevel = id;
    levelWidth = dimx;
    levelHeight = dimy;

    initialTileMap = tileMap;

    levelFile >> ws; // lis tous les caractères "blancs" restants (espace, tabulation, retour à la ligne)
    
    assert(levelFile.eof());
    assert(nbSpawnPosition == 1);
    assert(nbEndPosition == 1);

    levelFile.close();

}



unsigned int Level::getWidth() const {
    return levelWidth;
}

unsigned int Level::getHeight() const {
    return levelHeight;
}

unsigned int Level::getId() const {
    return idLevel;
}

const vector<Enemy>& Level::getInitialEnemies() const {
    return initialEnemies;
}

const vector<Item> & Level::getInitialItems() const {
    return initialItems;
}

const vector<MovingPlatform> & Level::getInitialPlatforms() const {
    return initialPlatforms;
}

const std::vector<MysteryTile>& Level::getInitalMysteryTiles() const {
    return initalMysteryTiles;
}

const vector<TileType> & Level::getTileMap() const {
    return tileMap;
}

Vec2 Level::getSpawnPosition() const {
    assert(spawnPosition.x >= 0.f);
    assert(spawnPosition.x <= static_cast<float>(levelWidth) * TILE_SIZE);
    assert(spawnPosition.y >= 0.f);
    assert(spawnPosition.y <= static_cast<float>(levelHeight) * TILE_SIZE);

    return spawnPosition;
}

Vec2 Level::getEndPosition() const {
    assert(endPosition.x >= 0.f);
    assert(endPosition.x <= static_cast<float>(levelWidth) * TILE_SIZE);
    assert(endPosition.y >= 0.f);
    assert(endPosition.y <= static_cast<float>(levelHeight) * TILE_SIZE);

    return endPosition;
}


TileType Level::getTile(unsigned int x, unsigned int y) const{
    assert(x < levelWidth); 
    assert(y < levelHeight);

    unsigned int dimx = getWidth();
    return tileMap[y*dimx + x];
}

void Level::setTile(const unsigned int x, const unsigned int y, const TileType type){
    assert(x < levelWidth); 
    assert(y < levelHeight);

    unsigned int dimx = getWidth();
    tileMap[y*dimx + x] = type;
}


bool Level::isSolid(int x, int y) const {
    // Note : pas de test de préconditions par assert dans isSolid() : cette méthode est volontairement conçue pour accepter aussi
    // des coordonnées hors de la grille et retourner false dans ce cas. Ce comportement est utile pour les appels de collision en bord
    // de carte, sans provoquer d'arrêt du programme.

    if (x < 0 || y < 0 || x >= static_cast<int>(getWidth()) || y >= static_cast<int>(getHeight()))
        return false;

    TileType type = getTile(static_cast<unsigned int>(x), static_cast<unsigned int>(y));

    return type != TileType::Empty;
}

void Level::resetTileMap(){
    tileMap = initialTileMap;
}


// void Level::testRegression(const string& filePath) {

//     cout << "[DEBUT] - Test de regression sur la classe Level." << endl;

//     Level level(filePath);

//     const unsigned int dimx = 12;
//     const unsigned int dimy = 8;

//     // =========================
//     // TEST 1 : constructeur + getters principaux
//     // Postconditions attendues :
//     // - l'identifiant du niveau est correctement initialisé
//     // - la largeur et la hauteur sont correctement initialisées
//     // - la tileMap contient bien dimx * dimy tuiles
//     // =========================
//     assert(level.getId() == 0);
//     assert(level.getWidth() == dimx);
//     assert(level.getHeight() == dimy);
//     assert(level.getTileMap().size() == dimx * dimy);

//     cout << "[TEST 1] - Aucune erreur detectee lors de l'appel au constructeur de Level." << endl;

//     // =========================
//     // TEST 2 : contenu complet de la tileMap via getTile()
//     // Postconditions attendues :
//     // - chaque case de la grille contient le bon type de tuile
//     // - les entités du fichier (S, F, G, K, C, M, L, H, V) sont bien remplacées
//     //   par des cases Empty dans la tileMap
//     // =========================

//     // Ligne 0 : ............
//     for (unsigned int x = 0; x < 12; x++)
//         assert(level.getTile(x, 0) == TileType::Empty);

//     // Ligne 1 : ..C..M.B..L.
//     assert(level.getTile(0, 1) == TileType::Empty);
//     assert(level.getTile(1, 1) == TileType::Empty);
//     assert(level.getTile(2, 1) == TileType::Empty);      // C
//     assert(level.getTile(3, 1) == TileType::Empty);
//     assert(level.getTile(4, 1) == TileType::Empty);
//     assert(level.getTile(5, 1) == TileType::Empty);      // M
//     assert(level.getTile(6, 1) == TileType::Empty);
//     assert(level.getTile(7, 1) == TileType::Breakable);  // B
//     assert(level.getTile(8, 1) == TileType::Empty);
//     assert(level.getTile(9, 1) == TileType::Empty);
//     assert(level.getTile(10, 1) == TileType::Empty);     // L
//     assert(level.getTile(11, 1) == TileType::Empty);

//     // Ligne 2 : ......G.....
//     for (unsigned int x = 0; x < 12; x++)
//         assert(level.getTile(x, 2) == TileType::Empty);  // G

//     // Ligne 3 : ....###.....
//     assert(level.getTile(0, 3) == TileType::Empty);
//     assert(level.getTile(1, 3) == TileType::Empty);
//     assert(level.getTile(2, 3) == TileType::Empty);
//     assert(level.getTile(3, 3) == TileType::Empty);
//     assert(level.getTile(4, 3) == TileType::Solid);
//     assert(level.getTile(5, 3) == TileType::Solid);
//     assert(level.getTile(6, 3) == TileType::Solid);
//     assert(level.getTile(7, 3) == TileType::Empty);
//     assert(level.getTile(8, 3) == TileType::Empty);
//     assert(level.getTile(9, 3) == TileType::Empty);
//     assert(level.getTile(10, 3) == TileType::Empty);
//     assert(level.getTile(11, 3) == TileType::Empty);

//     // Ligne 4 : ..T.T..B....
//     assert(level.getTile(0, 4) == TileType::Empty);
//     assert(level.getTile(1, 4) == TileType::Empty);
//     assert(level.getTile(2, 4) == TileType::Pipe);
//     assert(level.getTile(3, 4) == TileType::Empty);
//     assert(level.getTile(4, 4) == TileType::Pipe);
//     assert(level.getTile(5, 4) == TileType::Empty);
//     assert(level.getTile(6, 4) == TileType::Empty);
//     assert(level.getTile(7, 4) == TileType::Breakable);
//     assert(level.getTile(8, 4) == TileType::Empty);
//     assert(level.getTile(9, 4) == TileType::Empty);
//     assert(level.getTile(10, 4) == TileType::Empty);
//     assert(level.getTile(11, 4) == TileType::Empty);

//     // Ligne 5 : ....H....V..
//     for (unsigned int x = 0; x < 12; x++)
//         assert(level.getTile(x, 5) == TileType::Empty);  // H et V

//     // Ligne 6 : .S.##..K...F
//     assert(level.getTile(0, 6) == TileType::Empty);
//     assert(level.getTile(1, 6) == TileType::Empty);  // S
//     assert(level.getTile(2, 6) == TileType::Empty);
//     assert(level.getTile(3, 6) == TileType::Solid);
//     assert(level.getTile(4, 6) == TileType::Solid);
//     assert(level.getTile(5, 6) == TileType::Empty);
//     assert(level.getTile(6, 6) == TileType::Empty);
//     assert(level.getTile(7, 6) == TileType::Empty);  // K
//     assert(level.getTile(8, 6) == TileType::Empty);
//     assert(level.getTile(9, 6) == TileType::Empty);
//     assert(level.getTile(10, 6) == TileType::Empty);
//     assert(level.getTile(11, 6) == TileType::Empty); // F

//     // Ligne 7 : ############
//     for (unsigned int x = 0; x < 12; x++)
//         assert(level.getTile(x, 7) == TileType::Solid);

//     cout << "[TEST 2] - Aucune erreur detectee lors de la verification complete de la tileMap via getTile()." << endl;

//     // =========================
//     // TEST 3 : spawnPosition et endPosition
//     // Postconditions attendues :
//     // - la position de spawn est correctement calculée à partir de la case S
//     // - la position de fin est correctement calculée à partir de la case F
//     // =========================
//     Vec2 spawn = level.getSpawnPosition();
//     Vec2 end = level.getEndPosition();

//     assert(spawn.x == 1.f * TILE_SIZE);
//     assert(spawn.y == (6.f + 1.f) * TILE_SIZE - PLAYER_HEIGHT);

//     assert(end.x == 11.f * TILE_SIZE);
//     assert(end.y == 6.f * TILE_SIZE);

//     cout << "[TEST 3] - Aucune erreur detectee lors de la verification des positions de spawn et de fin." << endl;

//     // =========================
//     // TEST 4 : ennemis initiaux
//     // Postconditions attendues :
//     // - le nombre d'ennemis est correct
//     // - leur type est correct
//     // - leur position est correcte
//     // =========================
//     const vector<Enemy>& enemies = level.getInitialEnemies();
//     assert(enemies.size() == 2);

//     assert(enemies[0].getType() == EnemyType::Goomba);
//     assert(enemies[0].getPosition().x == 6.f * TILE_SIZE);
//     assert(enemies[0].getPosition().y == 2.f * TILE_SIZE);

//     assert(enemies[1].getType() == EnemyType::Koopa);
//     assert(enemies[1].getPosition().x == 7.f * TILE_SIZE);
//     assert(enemies[1].getPosition().y == 6.f * TILE_SIZE);

//     cout << "[TEST 4] - Aucune erreur detectee lors de la verification des ennemis initiaux." << endl;

//     // =========================
//     // TEST 5 : items initiaux
//     // Postconditions attendues :
//     // - le nombre d'items est correct
//     // - leur type est correct
//     // - leur position centrée dans la tuile est correcte
//     // =========================
//     const vector<Item>& items = level.getInitialItems();
//     assert(items.size() == 3);

//     assert(items[0].getType() == ItemType::Coin);
//     assert(items[0].getPosition().x == 2.f * TILE_SIZE + (TILE_SIZE - ITEM_WIDTH) / 2.f);
//     assert(items[0].getPosition().y == 1.f * TILE_SIZE + (TILE_SIZE - ITEM_HEIGHT) / 2.f);

//     assert(items[1].getType() == ItemType::Mushroom);
//     assert(items[1].getPosition().x == 5.f * TILE_SIZE + (TILE_SIZE - ITEM_WIDTH) / 2.f);
//     assert(items[1].getPosition().y == 1.f * TILE_SIZE + (TILE_SIZE - ITEM_HEIGHT) / 2.f);

//     assert(items[2].getType() == ItemType::FireFlower);
//     assert(items[2].getPosition().x == 10.f * TILE_SIZE + (TILE_SIZE - ITEM_WIDTH) / 2.f);
//     assert(items[2].getPosition().y == 1.f * TILE_SIZE + (TILE_SIZE - ITEM_HEIGHT) / 2.f);

//     cout << "[TEST 5] - Aucune erreur detectee lors de la verification des items initiaux." << endl;

//     // =========================
//     // TEST 6 : plateformes mobiles initiales
//     // Postconditions attendues :
//     // - le nombre de plateformes est correct
//     // - leur axe est correct
//     // - leur amplitude est correcte
//     // - leur position est correcte
//     // =========================
//     const vector<MovingPlatform>& platforms = level.getInitialPlatforms();
//     assert(platforms.size() == 2);

//     assert(platforms[0].getAxis() == PlatformAxis::Horizontal);
//     assert(platforms[0].getAmplitude() == PLATFORM_AMPLITUDE);
//     assert(platforms[0].getPosition().x == 4.f * TILE_SIZE);
//     assert(platforms[0].getPosition().y == 5.f * TILE_SIZE);

//     assert(platforms[1].getAxis() == PlatformAxis::Vertical);
//     assert(platforms[1].getAmplitude() == PLATFORM_AMPLITUDE);
//     assert(platforms[1].getPosition().x == 9.f * TILE_SIZE);
//     assert(platforms[1].getPosition().y == 5.f * TILE_SIZE);

//     cout << "[TEST 6] - Aucune erreur detectee lors de la verification des plateformes initiales." << endl;

//     // =========================
//     // TEST 7 : isSolid()
//     // Postconditions attendues :
//     // - isSolid renvoie true pour Solid, Breakable et Pipe
//     // - isSolid renvoie false pour Empty
//     // - isSolid renvoie false hors limites
//     // =========================
//     assert(level.isSolid(4, 3) == true);
//     assert(level.isSolid(5, 3) == true);
//     assert(level.isSolid(6, 3) == true);
//     assert(level.isSolid(2, 4) == true);
//     assert(level.isSolid(4, 4) == true);
//     assert(level.isSolid(7, 4) == true);
//     assert(level.isSolid(3, 6) == true);
//     assert(level.isSolid(4, 6) == true);

//     assert(level.isSolid(0, 0) == false);
//     assert(level.isSolid(2, 1) == false);   // C -> Empty
//     assert(level.isSolid(6, 2) == false);   // G -> Empty
//     assert(level.isSolid(4, 5) == false);   // H -> Empty
//     assert(level.isSolid(1, 6) == false);   // S -> Empty
//     assert(level.isSolid(7, 6) == false);   // K -> Empty
//     assert(level.isSolid(11, 6) == false);  // F -> Empty

//     assert(level.isSolid(-1, 0) == false);
//     assert(level.isSolid(0, -1) == false);
//     assert(level.isSolid(12, 0) == false);
//     assert(level.isSolid(0, 8) == false);

//     cout << "[TEST 7] - Aucune erreur detectee lors de l'appel a isSolid()." << endl;

//     // =========================
//     // TEST 8 : setTile()
//     // Postconditions attendues :
//     // - la tuile visée est bien remplacée par le nouveau type
//     // - les autres tuiles restent inchangées
//     // =========================
//     assert(level.getTile(0, 0) == TileType::Empty);
//     assert(level.getTile(4, 3) == TileType::Solid);

//     level.setTile(0, 0, TileType::Pipe);
//     assert(level.getTile(0, 0) == TileType::Pipe);
//     assert(level.getTile(4, 3) == TileType::Solid);

//     level.setTile(4, 3, TileType::Empty);
//     assert(level.getTile(4, 3) == TileType::Empty);
//     assert(level.getTile(0, 0) == TileType::Pipe);

//     cout << "[TEST 8] - Aucune erreur detectee lors de l'appel a setTile()." << endl;

//     // =========================
//     // TEST 9 : resetTileMap()
//     // Postconditions attendues :
//     // - la tileMap courante redevient identique à la tileMap initiale
//     // =========================
//     level.resetTileMap();

//     assert(level.getTile(0, 0) == TileType::Empty);
//     assert(level.getTile(4, 3) == TileType::Solid);
//     assert(level.getTile(3, 6) == TileType::Solid);
//     assert(level.getTile(4, 6) == TileType::Solid);
//     assert(level.getTile(7, 4) == TileType::Breakable);

//     cout << "[TEST 9] - Aucune erreur detectee lors de l'appel a resetTileMap()." << endl;

//     cout << "[FIN] - Test de regression Level : OK !" << endl;
// }