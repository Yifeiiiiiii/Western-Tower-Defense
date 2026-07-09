/*!
 * \brief The Tower class represents a tower in the game.
 * 
 * This class manages tower attributes, sprite rendering, attack mechanics, 
 * and enemy targeting for a tower defense game.
 * 
 * \author Michael Gao
 */

#include "tower.h"
#include <QString>
#include <QPixmap>
#include <QWidget>
#include <QLabel>
#include <QtCore/qtimer.h>
#include <QtGui/qpen.h>
#include <QtWidgets/qgraphicsscene.h>

/*!
 * \brief Constructor for tower
 * 
 * This constructor initializes a Tower object as a QGraphicsPixmapItem. The parent 
 * parameter allows the tower to be part of a QGraphicsScene hierarchy.
 * 
 * \param parent A pointer to the parent QGraphicsItem (default is nullptr)
 */
Tower::Tower(QGraphicsItem* parent) : QGraphicsPixmapItem(parent) {

}

/*!
 * \brief Sets the sprite for the Tower based on its type.
 *
 * This function loads and sets the appropriate sprite for the Enemy object depending 
 * on its type (`White`, `Grey`, or `Canada`).
 */
void Tower::setSprite() {

    //if else statements to load the appropriate sprite
    if (this->getType() == "White") {
        pix.load(":/towerSprites/whitegoose.png");
        this->setPixmap(pix);
    }
    else if (this->getType() == "Grey") {
        pix.load(":/towerSprites/greygoose.png");
        this->setPixmap(pix);
    }
    else if (this->getType() == "Canada") {
        pix.load(":/towerSprites/canadagoose.png");
        this->setPixmap(pix);
    }
}

/*!
 * \brief Sets the attack speed of the Tower.
 * 
 * This function updates the attack speed attribute of the Tower object.
 * 
 * \param speed The new attack speed value to be assigned.
 */
void Tower::setAtkSpeed(double speed) {
    this->atkSpeed = speed;
}

/*!
 * \brief Sets the attack range of the Tower.
 * 
 * This function updates the attack range attribute of the Tower object.
 * 
 * \param range The new attack range value to be assigned.
 */
void Tower::setAtkRange(int range) {
    this->atkRange = range;
}

/*!
 * \brief Sets the damage of the Tower.
 * 
 * This function updates the damage attribute of the Tower object.
 * 
 * \param damage The new damage value to be assigned.
 */
void Tower::setDamage(int damage) {
    this->damage = damage;
}

/*!
 * \brief Sets the position of the Tower.
 * 
 * This function updates the position attribute of the Tower object.
 * 
 * \param x X-coordinate of the tower
 * \param y Y-coordinate of the tower
 */
void Tower::setPosition(int x, int y) {
    this->x = x;
    this->y = y;
    this->setPos(x, y);
}

/*!
 * \brief Sets the type of the Tower.
 * 
 * This function updates the type attribute of the Tower object.
 * 
 * \param type The new type value to be assigned.
 */
void Tower::setType(QString type) {
    this->type = type;
}

/*!
 * \brief Sets the cost of the Tower.
 * 
 * This function updates the cost attribute of the Tower object.
 * 
 * \param cost The new cost value to be assigned.
 */
void Tower::setCost(int cost) {
    this->cost = cost;
}

/*!
 * \brief Gets the current attack speed of the Tower.
 * 
 * This function returns the current attack speed value of the Tower object.
 * 
 * \return double The current attack speed of the Tower.
 */
double Tower::getAtkSpeed() {
    return this->atkSpeed;
}

/*!
 * \brief Gets the current attack range of the Tower.
 * 
 * This function returns the current attack range value of the Tower object.
 * 
 * \return int The current attack range of the Tower.
 */
int Tower::getAtkRange() {
    return this->atkRange;
}

/*!
 * \brief Gets the current damage of the Tower.
 * 
 * This function returns the current damage value of the Tower object.
 * 
 * \return int The current damage of the Tower.
 */
int Tower::getDamage() {
    return this->damage;
}

/*!
 * \brief Gets the current coordinate position of the Tower.
 * 
 * This function returns the current position in terms of coordinates of the Tower object.
 * 
 * \return int The current x coordinate of the Tower.
 * \return int The current y coordinate of the Tower.
 */
int Tower::getPos() {
    return this->x, this->y;
}

/*!
 * \brief Gets the current sprite of the Tower.
 * 
 * This function returns the current sprite of the Tower object.
 * 
 * \return QPixmap The current sprite of the Tower.
 */
QPixmap Tower::getSprite() {
    return pix;
}

/*!
 * \brief Gets the current type of the Tower.
 * 
 * This function returns the current type value of the Tower object.
 * 
 * \return QString The current type of the Tower.
 */
QString Tower::getType() {
    return this->type;
}

/*!
 * \brief Gets the current cost of the Tower.
 * 
 * This function returns the current cost value of the Tower object.
 * 
 * \return int The current cost of the Tower.
 */
int Tower::getCost() {
    return this->cost;
}

/*!
 * \brief Gets the current attack timer of the Tower.
 * 
 * This function returns the current attack timer value of the Tower object.
 * 
 * \return QTimer* The current attack timer of the Tower.
 */
QTimer* Tower::getAttackTimer() const {
    return this->attackTimer;
}

/*!
 * \brief Pause the tower's attack.
 * 
 * Stops the tower from attacking and disables its attack timer.
 */
void Tower::pauseTower() {
    isPaused = true;
    if (attackTimer) {
        attackTimer->stop();
    }
}

/*!
 * \brief Resume the tower's attack.
 * 
 * Restarts the tower's attack if there's a current target.
 */
void Tower::resumeTower() {
    isPaused = false;
    if (attackTimer && currentTarget) {
        attackTimer->start(1000 / atkSpeed);
    }
}

/*!
 * \brief Check for and target enemies within attack range
 * 
 * This function iterates over all enemies and calculates their distance from the tower. 
 * If an enemy is within the tower's attack range and is closer than any previous target, 
 * it becomes the new target. If the current target moves out of range, it is cleared.
 * 
 * \param enemies List of enemies in the game
 */
void Tower::checkForEnemies(const QList<Enemy*>& enemies) {

    // If the tower is paused, do nothing
    if (isPaused) return;

    // If the current target is no longer in the list of enemies, clear it
    if (currentTarget && !enemies.contains(currentTarget)) {
        currentTarget = nullptr;
    }

    // If there is no current target, search for the closest enemy within attack range
    if (!currentTarget) {
        int closestDistance = atkRange + 1;
        Enemy* closestEnemy = nullptr;

        QPointF towerCenter = mapToScene(boundingRect().center());

        // Iterate over all enemies to find the closest one within attack range
        for (Enemy* enemy : enemies) {
            QPointF enemyCenter = enemy->mapToScene(enemy->boundingRect().center());
            int distance = QLineF(towerCenter, enemyCenter).length();

            // Update the closest enemy if it is within range and closer than the previous one
            if (distance <= atkRange && distance < closestDistance) {
                closestDistance = distance;
                closestEnemy = enemy;
            }
        }

        // If a closest enemy was found, set it as the target and start the attack timer
        if (closestEnemy) {
            currentTarget = closestEnemy;
            if (!attackTimer->isActive()) {
                attackTimer->start(1000 / atkSpeed);
            }
        }
    } else {
        // If a target is already set, check if it is still within range
        QPointF towerCenter = mapToScene(boundingRect().center());
        QPointF enemyCenter = currentTarget->mapToScene(currentTarget->boundingRect().center());
        int distance = QLineF(towerCenter, enemyCenter).length();

        // If the target is out of range, clear the target
        if (distance > atkRange) {
            currentTarget = nullptr;
        }
    }
}

/*!
 * \brief Attacks the current target enemy.
 * 
 * If the tower has a current target and the target is within range, this function applies 
 * the tower's damage to the enemy. If the enemy's health drops to zero or below, the 
 * target is cleared.
 */
void Tower::attackEnemy() {
    if (isPaused) return;

    if (currentTarget) {
        // Apply damage to the enemy
        if (currentTarget->getHealth() > 0) {
            currentTarget->takeDamage(this->damage);
        }

        // If enemy is dead after attack, clear target
        if (currentTarget->getHealth() <= 0) {
            currentTarget = nullptr;
        }
    } else {
        // No target, stop attacking
        attackTimer->stop();
    }
}

/*!
 * \brief Sets the attack timer for the tower.
 * 
 * This function sets the timer that controls the tower's attack speed. If an existing timer 
 * is already set, it will be stopped and deleted before assigning the new one.
 * 
 * \param timer The new QTimer to be used for the tower's attack timing.
 */
void Tower::setAttackTimer(QTimer* timer) {
    // If there's an existing timer, disconnect and delete it
    //if (attackTimer) {
    //    attackTimer->stop();
    //    delete attackTimer;
    //}

    // Set the new timer
    attackTimer = timer;
}

/*!
 * @brief Destructor for the Tower class.
 *
 * This function is called when a tower is sold or removed from the board. 
 */
Tower::~Tower() {

}
