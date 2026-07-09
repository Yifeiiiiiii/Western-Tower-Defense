/*!
 * \brief Declares the characteristics of the professor enemy
 * 
 * This class defines the specific characteristics of the professor enemy character in the game
 * 
 * \author Yifei Ma
 */

#include "enemyProfessor.h"
#include "enemy.h"

/*!
 * \brief Constructor for professor enemy
 * 
 * This is the constructor class for the enemy professor object, where we declare its health, 
 * speed, damage, reward, type, and sprite
 */
enemyProfessor::enemyProfessor() {
    setHealth(3);
    setSpeed(3);
    setDamage(3);
    setReward(40);
    setType("Professor");
    setSprite();
}
