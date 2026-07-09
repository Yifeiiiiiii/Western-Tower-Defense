/*!
 * \brief Header file of the TA enemy object
 * 
 * This file defines the functions required for the enemy TA object
 * 
 * \author Yifei Ma
 */

 #ifndef ENEMYTA_H
#define ENEMYTA_H

#include "enemy.h"
#include <QString>

class enemyTA: public Enemy
{
public:
    /*!
     * \brief Constructor for TA enemy
     * 
     * This is the constructor class for the enemy TA object, where we declare its characteristics
     */
    enemyTA();

};

#endif // ENEMYTA_H
