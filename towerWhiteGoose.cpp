/*!
 * \brief Declares the characteristics of the White Goose Tower
 * 
 * This class defines the specific characteristics of the White Goose tower character in the game
 * 
 * \author Michael Gao
 */

#include "towerWhiteGoose.h"

/*!
 * \brief Constructor for White Goose Tower
 * 
 * This is the constructor class for the White Goose Tower object, where we declare its cost, 
 * attack speed, attack range, damage, type, and sprite
 */
towerWhiteGoose::towerWhiteGoose() {
    setCost(100);
    setAtkSpeed(0.75);
    setAtkRange(200);
    setDamage(2);
    setType("White");
    setSprite();
}
