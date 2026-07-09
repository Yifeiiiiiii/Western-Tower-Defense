/*!
 * \brief Declares the characteristics of the Canada Goose Tower
 * 
 * This class defines the specific characteristics of the Canada Goose tower character in the game
 * 
 * \author Michael Gao
 */

#include "towerCanadaGoose.h"

/*!
 * \brief Constructor for Canada Goose Tower
 * 
 * This is the constructor class for the Canada Goose Tower object, where we declare its cost, 
 * attack speed, attack range, damage, type, and sprite
 */
towerCanadaGoose::towerCanadaGoose() {
    setCost(200);
    setAtkSpeed(1);
    setAtkRange(300);
    setDamage(3);
    setType("Canada");
    setSprite();
}
