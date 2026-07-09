/*!
 * \brief Declares the characteristics of the Canada Goose Tower
 * 
 * This class defines the specific characteristics of the Canada Goose tower character in the game
 * 
 * \author Michael Gao
 */

#ifndef TOWERCANADAGOOSE_H
#define TOWERCANADAGOOSE_H

#include "tower.h"
#include <QString>

class towerCanadaGoose: public Tower
{
public:
    /*!
     * \brief Constructor for Canada Goose Tower
     * 
     * This is the constructor class for the Canada Goose Tower object, where we declare its cost, 
     * attack speed, attack range, damage, type, and sprite
     */
    towerCanadaGoose();

};

#endif // TOWERCANADAGOOSE_H