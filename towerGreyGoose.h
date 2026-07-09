/*!
 * \brief Declares the characteristics of the Grey Goose Tower
 * 
 * This class defines the specific characteristics of the Grey Goose tower character in the game
 * 
 * \author Michael Gao
 */

#ifndef TOWERGREYGOOSE_H
#define TOWERGREYGOOSE_H

#include "tower.h"
#include <QString>

class towerGreyGoose: public Tower
{
public:
    /*!
     * \brief Constructor for Grey Goose Tower
     * 
     * This is the constructor class for the Grey Goose Tower object, where we declare its cost, 
     * attack speed, attack range, damage, type, and sprite
     */
    towerGreyGoose();

};

#endif // TOWERGREYGOOSE_H