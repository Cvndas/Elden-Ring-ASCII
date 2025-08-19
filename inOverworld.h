#ifndef INOVERWORLD_H
#define INOVERWORLD_H

#include <iostream>
#include "kbhit.h"
#include "maps.h"
#include <vector>
#include <ctime>
#include <map>

#include "inCombat.h"







class OverworldEnemy
{
    public:
        OverworldEnemy(int mapWidth, int mapHeight);
        int enemyX;
        int enemyY;

        int movementCount;
        int movementDir;
        bool dirMidChange = false;

        bool enemyDead = false;

};

OverworldEnemy::OverworldEnemy(int mapWidth, int mapHeight){
    enemyX = (rand() % (mapWidth - 1) + 1);
    enemyY = (rand() % (mapHeight - 2) + 2);

    //left = 0, right = 1, up = 2, down = 3
    movementDir = rand() % 4;

    movementCount = rand () % 160;

}

std::vector <OverworldEnemy> enemyVector;


void DrawOverworld(int mWidth, int mHeight, int& playerX, int& playerY)
{

    system("clear");

    //printing top
    for (int i = 0; i < mWidth; i++)
        std::cout << "O-";
    std::cout << "O" << std::endl;

    for (int j = 2; j < mHeight; j++){    
        for (int i = 0; i <= mWidth; i++){

            //printing left and right walls
            if (i == 0 || i == mWidth - 1){
                std::cout << "O ";
            }

            //player and enemy printing

            bool enemyPresent = false;

            for (int k = 0; k < enemyVector.size(); k++){
                if (enemyVector.at(k).enemyX == i + 1 && enemyVector.at(k).enemyY == j){
                    enemyPresent = true;
                }
            }

            if (i == playerX - 1 && j == playerY || enemyPresent){
            
                if (i == playerX - 1 && j == playerY)
                    std::cout << "\033[0;36mX \033[0m";
                else if (enemyPresent)
                    std::cout << "\033[0;31mT \033[0m";
            }
        
            else 
            {
                std::cout << "  ";
            }
        }
        std::cout << std::endl;
    }

    //printing bottom
    for (int i = 0; i < mWidth; i++)
        std::cout << "O-";
    std::cout << "O" << std::endl;   

  

}

void InputOverWorld(int& playerX, int& playerY, int mWidth, int mHeight)
{
    
    if (kbhit())
    {   
        char key = getchar();
        
        if (key == 'a' && playerX - 1 != 0)  
            playerX--;
        else if (key == 'd' && playerX + 1 != mWidth)
            playerX++;
        else if (key == 'w' && playerY - 1 != 1)
            playerY--;
        else if (key == 's' && playerY + 1 != mHeight)
            playerY++;
    }

}

void LogicOverworld(std::vector<std::vector<bool>>& visitedVector, int mWidth, int mHeight)
{
 //OUT OF RANGE ERROR WHEN THE Y VALUE OF AN ENEMY == 0


    /*for (int i = 0; i < enemyVector.size(); i++){
        std::cout << enemyVector.at(i).enemyY << " ";
        std::cout << enemyVector.at(i).enemyX << " " << std::endl;
    }*/

    

    for (int i = 0; i < enemyVector.size(); i++){

        if (enemyVector.at(i).movementCount < 115 && enemyVector.at(i).movementCount % 2){
            switch (enemyVector.at(i).movementDir){

                case 0:

                    //IF COLLISION WITH WALL OR OTHER ENEMIES
                    if (enemyVector.at(i).enemyX - 1 == 0 || (visitedVector.at(enemyVector.at(i).enemyY).at(enemyVector.at(i).enemyX - 1) == true)){
                        enemyVector.at(i).movementDir = rand() %4;
                        break;
                    }
                    
                    //IF NO COLLISION 
                    else {
                        visitedVector.at(enemyVector.at(i).enemyY).at(enemyVector.at(i).enemyX) = false;
                        enemyVector.at(i).enemyX--;
                        visitedVector.at(enemyVector.at(i).enemyY).at(enemyVector.at(i).enemyX) = true;
                        break;
                    }

                case 1:

                    if (enemyVector.at(i).enemyX + 1 == mWidth || (visitedVector.at(enemyVector.at(i).enemyY).at(enemyVector.at(i).enemyX + 1) == true)){
                        enemyVector.at(i).movementDir = rand() %4;
                        break;
                    }
                    else {
                        visitedVector.at(enemyVector.at(i).enemyY).at(enemyVector.at(i).enemyX) = false;
                        enemyVector.at(i).enemyX++;
                        visitedVector.at(enemyVector.at(i).enemyY).at(enemyVector.at(i).enemyX) = true;
                        break;
                    }

                case 2:

                    if (enemyVector.at(i).enemyY - 1 < 2){
                        enemyVector.at(i).movementDir = rand() %4;
                        break;
                    }
                    else if (visitedVector.at(enemyVector.at(i).enemyY - 1).at(enemyVector.at(i).enemyX) == true){
                        enemyVector.at(i).movementDir = rand() %4;
                        break;
                    }
                    else {
                        visitedVector.at(enemyVector.at(i).enemyY).at(enemyVector.at(i).enemyX) = false;
                        enemyVector.at(i).enemyY--;
                        visitedVector.at(enemyVector.at(i).enemyY).at(enemyVector.at(i).enemyX) = true;
                        break;
                    }

                case 3:

                    if (enemyVector.at(i).enemyY + 1 == mHeight || (visitedVector.at(enemyVector.at(i).enemyY + 1).at(enemyVector.at(i).enemyX) == true)){
                        enemyVector.at(i).movementDir = rand() %4;
                        break;
                    }
                    else {
                        visitedVector.at(enemyVector.at(i).enemyY).at(enemyVector.at(i).enemyX) = false;
                        enemyVector.at(i).enemyY++;
                        visitedVector.at(enemyVector.at(i).enemyY).at(enemyVector.at(i).enemyX) = true;
                        break;
                    }
                default:
                    break;
            }
            //end of switch
        } //end of switch statement
        if (enemyVector.at(i).movementCount < 115)
            enemyVector.at(i).movementCount = enemyVector.at(i).movementCount + rand() % 3 + 1;

         //here write down conditions for pausing and turning.  
        if ((enemyVector.at(i).movementCount > 30 && enemyVector.at(i).movementCount < 40)){
            
            int diceroll1 = rand() % 2;
            int diceroll2 = rand() % 2;

            if (diceroll1 != 0 && diceroll2 != 0){
                enemyVector.at(i).movementDir = rand() %4;
                enemyVector.at(i).movementCount = 0;
            }

            else if (diceroll1 != 0 || diceroll2 != 0){
                enemyVector.at(i).movementDir = rand() %4;
                enemyVector.at(i).movementCount = 40;
            }

            else {
                enemyVector.at(i).movementCount = 115;
            }
        }

        if ((enemyVector.at(i).movementCount > 70 && enemyVector.at(i).movementCount < 80)){
            
            int diceroll1 = rand() % 2;
            int diceroll2 = rand() % 2;

            if (diceroll1 != 0 || diceroll2 != 0){
                enemyVector.at(i).movementDir = rand() %4;
                enemyVector.at(i).movementCount = 80;
            }
            else {
                enemyVector.at(i).movementCount = 115;
            }
        }

        if (enemyVector.at(i).movementCount >= 115){
            enemyVector.at(i).movementCount = enemyVector.at(i).movementCount + rand() % 3;
        }
        //INCREASE THIS NUMBER TO EXTEND THE BREAK TIME
        if (enemyVector.at(i).movementCount >= 140){
            enemyVector.at(i).movementCount = 0;
            enemyVector.at(i).movementDir = rand() % 4;
        }

        
         
        /*for (int i = 0; i < enemyVector.size(); i++){
           std::cout << "Enemy "<< i << "s stats: \nMovementCount: " << enemyVector.at(i).movementCount << std::endl << "MovementDir: " << enemyVector.at(i).movementDir << std::endl;
        }
        std::cout <<std::endl;*/
        
        
    }
    /*int x;
       std::cin >> x;
        std::cin.clear();*/

        //TRIGGER BATTLE 

            
        /*for (int i = 0; i < enemyVector.size(); i++){
            if (enemyVector.at(i).enemyX == playerX && enemyVector.at(i).enemyY == playerY){
                enemyVector.erase(enemyVector.begin() + i - 1);
                break;
            }
        }
        
     */
    
    std::cout << std::flush;
}

void GenerateEnemies(int mWidth, int mHeight)
{

    //to do: DON'T spawn enemies on player
    //       DON'T spawn enemies on obstacles (first implement level design of course
    
    int enemyCount = 1;
    OverworldEnemy firstEnemy(mWidth, mHeight);
    enemyVector.push_back(firstEnemy);

    while (enemyCount < 7) //random number between 10 and 12 
    {
        OverworldEnemy NewEnemy(mWidth, mHeight);
        bool duplicateFound = false;

        for (int j = 0; j < enemyVector.size(); j++){
            //also add map obstacle functionality here
            if ((NewEnemy.enemyX == enemyVector.at(j).enemyX) && (NewEnemy.enemyY == enemyVector.at(j).enemyY)){
                duplicateFound = true;
                break;
            
            }
        }
       
        if (!duplicateFound){
            enemyVector.push_back(NewEnemy);
            enemyCount++;
        }         
    }    
    std::cout << enemyCount << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
}

void markCoords(int mHeight, int mWidth, std::vector<std::vector<bool>>& visitedVector)
{

    visitedVector.resize(mHeight, std::vector<bool> (mWidth, false));

    for (int i = 0; i < visitedVector.size(); i++){
        for (int j = 0; j < visitedVector.at(i).size(); j++){
            for (int k = 0; k < enemyVector.size(); k++){

                if (enemyVector.at(k).enemyX == j && enemyVector.at(k).enemyY == i){
                    visitedVector.at(i).at(j) = true;
                }
            }
        }
    }

    int visitedCount = 0;
    for (int i = 0; i < visitedVector.size(); i++){
        for (int j = 0; j < visitedVector.at(i).size(); j++){
            if (visitedVector.at(i).at(j) == false){
                visitedCount++;
            }
        }
    }
}

void SetupOverworld(map owMap)
{

    

    bool leaveOverworld = false;

    int playerX = owMap.characterX;
    int playerY = owMap.characterY;
    int mWidth = owMap.MAP_WIDTH;
    int mHeight = owMap.MAP_HEIGHT;

    int mainHP = 20;
    int mainEstus = 5;
    int maxHP = 20;
    int maxEstus = 5;

    bool death = false;

    system("clear");
        if (death){
            std::cout << "YOU DIED" << std::flush;
            sleep(3);
        }

    std::vector<std::vector<bool>> visitedVector;

    GenerateEnemies(mWidth, mHeight);
    markCoords(mHeight, mWidth, visitedVector);

    while (!leaveOverworld){
        

        DrawOverworld(mWidth, mHeight, playerX, playerY);
        
        for (int i = 0; i < enemyVector.size(); i++){

            if (enemyVector.at(i).enemyY == playerY && enemyVector.at(i).enemyX == playerX){
                std::string enemyType = "archer";
                SetupCombat(mainEstus, mainHP, maxEstus, maxHP, death, enemyType, "Stormveil");

                enemyVector.erase(enemyVector.begin() + i);

                system("clear");
                if (death){
                    std::cout << "YOU DIED" << std::flush;
                    sleep(3);
                    leaveOverworld = true;
                }
                
            }
        }

        InputOverWorld(playerX, playerY, mWidth, mHeight);
        LogicOverworld(visitedVector, mWidth, mHeight);

        
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
}

#endif