#ifndef INCOMBAT_H
#define INCOMBAT_H

#include <iostream>
#include "kbhit.h"
#include <iomanip>


const int SKY_SIZE = 5;
const int MAP_WIDTH = 7;
const std::string GRASS = "\033[0;91m0O\033[\033[0;93moO0\033[\033[0;31moOo0\033[";
const std::string BRICK = "≡≡≡≡≡≡≡≡≡≡";

const std::string arrowModel = "<---∈";

enum playerMode{
    walkingMode, walkingLeft, swingingRight, swingingLeft, rolling
};

class PlayerCharacter
{
    public:
        PlayerCharacter(int player = 20);

        std::string playerAnimation(int bodyPart, bool& ROLLING, int& ROLLING_TIMER);
        std::string actionMode;  
        int swingTimer;
        bool walkingMode;   
        bool swingHitbox;
        int returnHealth(){
            return playerHealth;
        }   
        void setHealth(int value){
            playerHealth = value;
        }
        bool walkingLeft;
        void setEstus(int count){
            playerEstus = count;
        }
        int returnEstus(){
            return playerEstus;
        }

    private:

        int playerHealth;
        int playerEstus;
        
        
        //int playerX;
};

PlayerCharacter::PlayerCharacter(int health){
    actionMode = "walkingMode";
    playerHealth = health;
    walkingMode = true;
    swingTimer = 0;
    walkingLeft = false;
    playerEstus = 100;
    //playerX = 5;
}

std::string PlayerCharacter::playerAnimation (int bodyPart, bool& ROLLING, int& ROLLING_TIMER)
{
    if (ROLLING == true){
        if (bodyPart == 1){
            return "  ";
        }
        if (bodyPart == 2){
            return "        ";
        }
        if (bodyPart == 3 && ROLLING_TIMER < 3){
             return "\033[0;36m<^=> \033[0m";
        }
        if (bodyPart == 3 && ROLLING_TIMER >= 3){
             return "\033[0;36m<=^> \033[0m";
        }
    }
    if (actionMode == "walkingMode") { //IF WALKING RIGHT

        swingTimer = 0;

        if (bodyPart == 1){
            return "\033[0;36m.O \033[0m"  ;  
        }
        else if (bodyPart == 2){
            return "\033[0;36m|┡-x---- \033[0m";
        }
        else if (bodyPart == 3){
            return "\033[0;36m/\\ \033[0m"    ; 
        }
    }

    if (actionMode == "swingingRight") {

        if (swingTimer >= 0&& swingTimer <= 3){
            if (bodyPart  == 0){
                return "\033[0;36m   |  \033[0m"; 
            }
            else if (bodyPart == 1){
                return "\033[0;36m.O | \033[0m";
            }
            else if (bodyPart == 2){
                return "\033[0;36m|┡-+- \033[0m";
            }
            else if (bodyPart == 3){
                return "\033[0;36m/\\ *  \033[0m";
            }
        }

        if (swingTimer > 3 && swingTimer < 6){

            if (bodyPart  == 0){
                return "\033[0;36m      / \033[0m"; 
            }
            else if (bodyPart == 1){
                return "\033[0;36m  .O / \033[0m";
            }
            else if (bodyPart == 2){
                return "\033[0;36m /\\-% \033[0m";
            }
            else if (bodyPart == 3){
                return "\033[0;36m/\\* \033[0m";
            }
        }

        else {

            if (bodyPart == 1){
                return "\033[0;36m  .O \033[0m";
            }
            else if (bodyPart == 2){
                return "\033[0;36m /┡-x---- \033[0m";
            }
            else if (bodyPart == 3){
                return "\033[0;36m/\\ \033[0m";
            }

        }

    }

    return " ";
}

PlayerCharacter player;


class Swordsman
{
    public:
        Swordsman();
        //int returnX(){
        //    return xPos;
        //}

    private:
        int enemyHealth;
        //int xPos;
};

Swordsman::Swordsman()
{
    enemyHealth = rand() % (20 - 10 + 1) + 10;

}

class Archer
{
    public:
        Archer();

        void takeDamage();
        std::string archerAnimation(int bodyPart);

        std::string archerActionMode;
        int pullTimer;
        int shootTimer;

        
};

Archer::Archer()
{
    archerActionMode = "lookingLeft";
    shootTimer = 0;
    pullTimer = 0;
    

}

/*

 >\  P.
l-|-<|
>/  /\

   >|P.
  l|<|
 >| /\

*/

/*

  >--\  P.
 l---|-<|
 >--/  /\



    .O                                                               
    ||-x---                                                      
    /\  

     |
.O  |                                                              
||-+-                                                      
/\*  

*/


/*


  .O 
 /\ X   
/\   \

*/


std::string Archer::archerAnimation(int bodyPart)
{

    if (archerActionMode == "lookingLeft"){
        if (pullTimer < 5){

            if (bodyPart == 1){
                return "\033[0;92m   >\\  P.\033[0m";
            }
            else if (bodyPart == 2){
                return "\033[0;92m  l<|∈<|\033[0m";
            }
            else if (bodyPart == 3){
                return "\033[0;92m  >/  /\\\033[0m";
            }
        }
        else if (pullTimer < 15){
            if (bodyPart == 1){
                return "\033[0;92m    >--\\  P.\033[0m";
            }
            else if (bodyPart == 2){
                return "\033[0;92m <-l--∈|-<|\033[0m";
            }
            else if (bodyPart == 3){
                return "\033[0;92m   >--/  /\\\033[0m";
            }
        }
        else {
            if (bodyPart == 1){
                return "\033[0;92m    >|P.\033[0m";
            }
            else if (bodyPart == 2){
                return "\033[0;92m   l|<|\033[0m";
            }
            else if (bodyPart == 3){
                return "\033[0;92m  >| /\\\033[0m";
            }
        }
    }
    return " ";
}

Archer thisArcher;


void DrawCombat(int& enemyX, int& CombatPlayerX, bool& ROLLING, int& arrowX, bool& arrowExists, bool& ARCHER, bool& GRASSMAP, int& maximumHP, int& maximumEstus, bool& ROLLING_ANIMATION, int& ROLLING_TIMER, int& enemyHP)
{
    int j = 0;

    //sky
    for (int i = 0; i < SKY_SIZE; i++){
            std::cout << std::endl;
    }

    //printing player. Will later update to include large enemies too.
    for (int i = 0; i < 4; i++){
        for (int j = 0; j < MAP_WIDTH * 10; j++){

            if (j == CombatPlayerX){
                std::cout << player.playerAnimation (i, ROLLING, ROLLING_TIMER) << std::flush;

                if (ROLLING== true){
                    if (i == 1){
                        j++;
                    }
                    if (i == 2){
                        j= j + 7;
                    }
                    if (i == 3){ // this thing doesn't get triggered
                        j = j + 4;
                    }
                }
                
                else if (player.actionMode == "walkingMode"){

                    if (i == 1 || i == 3){
                        j++;
                    }
                    else if (i == 2) 
                    j = j + 7;
                }

                else if (player.actionMode == "swingingRight"){
                    
                    if (player.swingTimer <= 3){

                        if ((i == 0 || i == 1)){
                            j = j + 3;
                        }
                        else if (i == 2){
                            j = j + 4;
                        }
                        else {
                            j = j + 4;
                        }
                    }
                    else if (player.swingTimer < 6){
                        if (i == 0){
                            j = j + 6;
                        }
                        else if (i == 1){
                            j = j + 5;
                        }
                        else if (i == 2){
                            j = j + 4;
                        }
                        else {
                            j = j + 2;
                        }
                    }
                    else {
                        if (i == 1){
                            j = j + 3;
                        }
                        else if ( i == 2){
                            j = j + 8;
                        }
                        else{
                            j ++;
                        }
                    }
                }
            }

            else if (i == 2 && j == arrowX && arrowExists){
                std::cout << arrowModel << std::flush;
                j = j + 4;

            }

            //printing for ENEMY

            else if (j == enemyX){

                if (ARCHER){
                    std::cout << thisArcher.archerAnimation(i) << std::flush;
                    if (i == 0){
                        std::cout << "      ";
                    }
                }
             
            }



            else 
                std::cout << " ";
            
        }
    
        std::cout << std::endl;
        
       

        //std::this_thread::sleep_for(std::chrono::milliseconds(100));    
    }
            
    
    //Grass, unaffected by player movement.

    for (int i = 0; i < MAP_WIDTH; i++){
        if (GRASSMAP)
            std::cout << GRASS;
        else 
            std::cout << BRICK;

    }
    std::cout << std::endl;


   
    
    std::cout << "\033[0;37mHP: \033[0m" << player.returnHealth() << "/" << maximumHP << "                                              \033[0;37mArcher: \033[0m" << enemyHP;
    std::cout << "/20";
    std::cout << std::endl;
    std::cout << "\033[0;37mEstus: \033[0m" << player.returnEstus() << "\033[0;37m/\033[0m" << maximumEstus;
    std::cout << std::endl;

    
    ROLLING_ANIMATION = false;
    /*int pauser;
    std::cin >> pauser;
    std::cin.clear();*/
}   

void InputCombat(int& CombatPlayerX, bool& ROLLING, int& enemyX, int& maximumHP)
{
    if (kbhit())
    {   
        char key = getchar();
        
        //first movement
        if (key == 'a' && CombatPlayerX - 2 >= 0 && ROLLING == false){
            CombatPlayerX = CombatPlayerX - 2;
            player.walkingLeft = true;
        }
        else if (key == 'd' && CombatPlayerX + 2 <= MAP_WIDTH* 10 - 6 && ROLLING == false && 
                (enemyX - CombatPlayerX > 4)){
            CombatPlayerX = CombatPlayerX + 2;
            player.walkingLeft = false;
            }


        //sword button press
        if (key == 'm' && player.walkingMode){
            player.actionMode = "swingingRight";
        }
        if (key == ' ' && player.walkingMode){
            ROLLING = true;
        }
      
        if (key == 'r' && player.returnHealth() < maximumHP && player.returnEstus() > 0){
        
            player.setEstus(player.returnEstus() - 1);
            player.setHealth(player.returnHealth() + 10);
            if (player.returnHealth() > maximumHP){
                player.setHealth(maximumHP);
            }
        }
    }
}

void LogicCombat(int& arrowX, int& CombatPlayerX, int& ROLLING_TIMER, bool& ROLLING_ANIMATION, bool& arrowExists, bool& ROLLING, int& enemyX, int& enemyHP, bool& ARCHER, int& endTimer, bool& combatDeath, bool& inBattle)
{

    if ((arrowX - CombatPlayerX < 0 && CombatPlayerX - arrowX < 8  ) && arrowExists && ROLLING == false){
        player.setHealth(player.returnHealth() - (rand() % 3 + 4));
        arrowExists = false;
        
    }

    if (ROLLING == true){

        if (player.walkingLeft == true && CombatPlayerX - 2 >= 0){
            CombatPlayerX = CombatPlayerX - 2;
        }
        else if (enemyX - CombatPlayerX > 4){
            CombatPlayerX = CombatPlayerX + 2;
        }
        ROLLING_TIMER++;
        ROLLING_ANIMATION = true;

        if (ROLLING_TIMER >= 8){
            ROLLING = false;
            ROLLING_TIMER = false;
        }
    }
    if (player.actionMode == ("swingingRight")){

        if (player.swingTimer == 0){
            player.swingHitbox = true;
        }
        
        if (enemyX - CombatPlayerX < 8 && player.swingHitbox == true)
        {
            player.swingHitbox = false;
            enemyHP = enemyHP - (rand() % 3 + 2);
        }

        player.swingTimer++;
        if (player.swingTimer >= 10){
            player.actionMode = "walkingMode";
            player.swingTimer = 0;
            player.swingHitbox = false;
        }
    }

    if (ARCHER){

        if (thisArcher.archerActionMode == "lookingLeft"){
            thisArcher.pullTimer++;

            if (thisArcher.pullTimer == 15){
                arrowExists = true;
                arrowX = enemyX - 4;
            }
            if (thisArcher.pullTimer >= 60){
                thisArcher.pullTimer = 0;
            }
        }
        if (arrowExists){
            arrowX--;
        }
        if (arrowExists && arrowX <= 0){
            arrowExists = false;
        }
    }

    if (enemyHP <= 0 || player.returnHealth() <= 0){
        endTimer++;
    }

    if (enemyHP <=0){
        enemyHP = 0;
        enemyX = -30;
    }
    if (player.returnHealth() <=0){
        player.setHealth(0);
        combatDeath = true;
        CombatPlayerX = -30;
    }

    if (endTimer == 60){
        inBattle = false;
    }

}

void SetupCombat(int& startingEstusCount, int& startingPlayerHealth, int maxEstus, int maxHealth, bool& death, std::string enemyPick, std::string mapPick){
   
    bool inBattle = true;
    bool combatDeath = false;

    bool ROLLING = false;
    int ROLLING_TIMER = 0;
    bool ROLLING_ANIMATION = false;

    bool ARCHER = false;
    bool SWORDSMAN = false;

    bool BRICKMAP = false;
    bool GRASSMAP = false;

    int CombatPlayerX = 4;
    int enemyX = 50;
    int enemyHP = 20;

    int arrowX;
    bool arrowExists = false;
    int endTimer = 0;

    PlayerCharacter initPlayer;
    player = initPlayer;

    player.setHealth(startingPlayerHealth);
    player.setEstus(startingEstusCount);

    if (enemyPick == "archer"){
        Archer initArcher;
        thisArcher = initArcher;
        ARCHER = true;
    }

    if (mapPick == "Limgrave"){
        GRASSMAP = true;
    } 
    else {
        GRASSMAP = true;
    }
    
  
    while (inBattle){

        InputCombat(CombatPlayerX, ROLLING, enemyX, maxHealth);
        LogicCombat(arrowX, CombatPlayerX, ROLLING_TIMER, ROLLING_ANIMATION, arrowExists, ROLLING, enemyX, enemyHP, ARCHER, endTimer, combatDeath, inBattle);
        system("clear");
        DrawCombat(enemyX, CombatPlayerX, ROLLING, arrowX, arrowExists, ARCHER, GRASSMAP, maxHealth, maxEstus, ROLLING_ANIMATION, ROLLING_TIMER, enemyHP);


        std::this_thread::sleep_for(std::chrono::milliseconds(27));
        
        
        

    }
    death = combatDeath;
    startingPlayerHealth = player.returnHealth();
    startingEstusCount = player.returnEstus();
 
    

}

#endif