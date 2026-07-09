/*!
 * \brief Declares the characteristics of the Grey Goose Tower
 * 
 * This class defines the specific characteristics of the Grey Goose tower character in the game
 * 
 * \author Michael Gao
 */

#include "towerGreyGoose.h"

/*!
 * \brief Constructor for Grey Goose Tower
 * 
 * This is the constructor class for the Grey Goose Tower object, where we declare its cost, 
 * attack speed, attack range, damage, type, and sprite
 */
towerGreyGoose::towerGreyGoose() {
    setCost(50);
    setAtkSpeed(0.5);
    setAtkRange(100);
    setDamage(1);
    setType("Grey");
    setSprite();
}
