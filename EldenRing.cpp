#include <iostream>
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
#include <chrono>
#include <thread>
#include <string>
#include <ctime>

#include "inOverworld.h"
#include "inCombat.h"
#include "maps.h"

bool gameOver;

int main()
{


    srand(time(0));
    bool inOverworld = false;
    bool inCombat = false;
    int mode;
    std::string enemy = "archer";
    
    enum enemyType{
        swordsman, archer, boss
    };

    enum enemyType firstEnemy = swordsman;

    std::string currentMap = "Limgrave";

    SetupOverworld(Limgrave);

    
    return 0;
}
