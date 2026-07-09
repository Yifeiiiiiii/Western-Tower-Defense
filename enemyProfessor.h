/*!
 * \brief Header file of the professor enemy object
 * 
 * This file defines the functions required for the enemy professor object
 * 
 * \author Yifei Ma
 */

#ifndef ENEMYPROFESSOR_H
#define ENEMYPROFESSOR_H

#include "enemy.h"
#include <QString>

class enemyProfessor: public Enemy
{
public:
/*!
 * \brief Constructor for professor enemy
 * 
 * This is the constructor class for the enemy professor object, where we declare its characteristics
 */
    enemyProfessor();

};

#endif // ENEMYPROFESSOR_H
