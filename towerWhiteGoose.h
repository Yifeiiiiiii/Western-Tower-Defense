/*!
 * \brief Declares the characteristics of the White Goose Tower
 * 
 * This class defines the specific characteristics of the White Goose tower character in the game
 * 
 * \author Michael Gao
 */

#ifndef TOWERWHITEGOOSE_H
#define TOWERWHITEGOOSE_H

#include "tower.h"
#include <QString>

class towerWhiteGoose: public Tower
{
public:
    /*!
     * \brief Constructor for White Goose Tower
     * 
     * This is the constructor class for the White Goose Tower object, where we declare its cost, 
     * attack speed, attack range, damage, type, and sprite
     */
    towerWhiteGoose();

};

#endif // TOWERWHITEGOOSE_H