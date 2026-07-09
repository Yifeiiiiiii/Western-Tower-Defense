/*!
 * \brief Header file of the student enemy object
 * 
 * This file defines the functions required for the enemy student object
 * 
 * \author Yifei Ma
 */

#ifndef ENEMYSTUDENT_H
#define ENEMYSTUDENT_H

#include "enemy.h"
#include <QString>

class enemyStudent: public Enemy
{
public:
    /*!
     * \brief Constructor for student enemy
     * 
     * This is the constructor class for the enemy student object, where we declare its characteristics
     */
    enemyStudent();

};

#endif // ENEMYSTUDENT_H
