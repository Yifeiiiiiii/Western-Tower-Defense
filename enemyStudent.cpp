/*!
 * \brief Declares the characteristics of the student enemy
 * 
 * This class defines the specific characteristics of the student enemy character in the game
 * 
 * \author Yifei Ma
 */

 #include "enemyStudent.h"
 #include "enemy.h"

 /*!
 * \brief Constructor for student enemy
 * 
 * This is the constructor class for the enemy student object, where we declare its health, 
 * speed, damage, reward, type, and sprite
 */
enemyStudent::enemyStudent() {
    setHealth(1);
    setSpeed(2);
    setDamage(1);
    setReward(20);
    setType("Student");
    setSprite();
}
