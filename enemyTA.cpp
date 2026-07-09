/*!
 * \brief Declares the characteristics of the TA enemy
 * 
 * This class defines the specific characteristics of the TA enemy character in the game
 * 
 * \author Yifei Ma
 */

 #include "enemyTA.h"
 #include "enemy.h"

/*!
 * \brief Constructor for TA enemy
 * 
 * This is the constructor class for the enemy TA object, where we declare its health, 
 * speed, damage, reward, type, and sprite
 */
enemyTA::enemyTA() {
    setHealth(2);
    setSpeed(3);
    setDamage(2);
    setReward(30);
    setType("TA");
    setSprite();
}



