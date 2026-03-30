#include "GameTextMode.h"
#include <iostream>

using namespace std;

int main(){

    GameTextMode textMode;

    while(textMode.isRunning()){

        unsigned int chosenLevel = textMode.displayMenu();
        string path = "assets/levels/level" + to_string(chosenLevel) + ".txt";
        Level lvl(path);

        Vec2 spawnPosition = lvl.getSpawnPosition();
        Player p(spawnPosition);

        Game g(lvl, p);

        textMode.setGame(g);

        textMode.run_loop();

        // ici, running vaut false
        
        if(!textMode.askReplay()) { 
            break;
        }

        textMode.setRunningStatus(true); // on arrive ici ssi l'utilisateur veut refaire une partie. 

    }

    return EXIT_SUCCESS;

    
}