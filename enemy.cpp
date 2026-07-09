/*!
 * \brief The Enemy class represents an enemy in the game.
 * 
 * This class defines an enemy object with attributes such as health, speed, damage, 
 * reward, and type. It inherits from `QGraphicsPixmapItem` for graphical representation 
 * and `QObject` for signal-slot functionality.
 * 
 * \author Yifei Ma
 */

#include "enemy.h"
#include <QString>
#include <QPixmap>
#include <QWidget>
#include <QLabel>
#include <QtWidgets/qgraphicsscene.h>

/*!
 * \brief Constructor for enemy
 * 
 * This constructor initializes an Enemy object as a QGraphicsPixmapItem. The parent 
 * parameter allows the enemy to be part of a QGraphicsScene hierarchy.
 * 
 * \param parent A pointer to the parent QGraphicsItem (default is nullptr)
 */
Enemy::Enemy(QGraphicsItem* parent) : QGraphicsPixmapItem(parent) {
}

/*!
 * \brief Returns the bounding rectangle of the Enemy.
 * 
 * This function defines the area that encloses the Enemy object. It is used 
 * by the Qt graphics system for rendering and collision detection.
 * 
 * \return QRectF The bounding rectangle with a fixed size of 30x30.
 */
QRectF Enemy::boundingRect() const {
    return QRectF(0, 0, 30, 30); // Fixed size (30x30)
}

/*!
 * \brief Sets the sprite for the Enemy based on its type and health.
 *
 * This function loads and sets the appropriate sprite for the Enemy object depending 
 * on its type (`Student`, `Professor`, or `TA`) and health level. Different sprites are 
 * used for different health values.
 */
void Enemy::setSprite() {

    // If else statements to load the appropriate sprite based on type and health
    if (this->getType() == "Student") {
        pix.load(":/enemySprites/student.png");
        this->setPixmap(pix);
    }
    else if (this->getType() == "Professor" && this->getHealth() == 3) {
        pix.load(":/enemySprites/professor.png");
        this->setPixmap(pix);
    }
    else if (this->getType() == "Professor" && this->getHealth() == 2) {
        pix.load(":/enemySprites/professor1.png");
        this->setPixmap(pix);
    }
    else if (this->getType() == "Professor" && this->getHealth() == 1) {
        pix.load(":/enemySprites/professor2.png");
        this->setPixmap(pix);
    }
    else if (this->getType() == "TA"  && this->getHealth() == 2) {
        pix.load(":/enemySprites/ta.png");
        this->setPixmap(pix);
    }
    else if (this->getType() == "TA"  && this->getHealth() == 1) {
        pix.load(":/enemySprites/ta1.png");
        this->setPixmap(pix);
    }

    // Scale the sprite and apply smooth transformation
    setPixmap(pix.scaled(30, 30, Qt::KeepAspectRatio, Qt::SmoothTransformation));
}

/*!
 * \brief Sets the health of the Enemy.
 * 
 * This function updates the health attribute of the Enemy object.
 * 
 * \param health The new health value to be assigned.
 */
void Enemy::setHealth(int health) {
    this->health = health;
}

/*!
 * \brief Sets the speed of the Enemy.
 * 
 * This function updates the speed attribute of the Enemy object.
 * 
 * \param speed The new speed value to be assigned.
 */
void Enemy::setSpeed(int speed) {
    this->speed = speed;
}

/*!
 * \brief Sets the damage of the Enemy.
 * 
 * This function updates the damage attribute of the Enemy object.
 * 
 * \param damage The new damage value to be assigned.
 */
void Enemy::setDamage(int damage) {
    this->damage = damage;
}

/*!
 * \brief Sets the reward value of the Enemy.
 * 
 * This function updates the reward value attribute of the Enemy object.
 * 
 * \param reward The new reward value to be assigned.
 */
void Enemy::setReward(int reward) {
    this->reward = reward;
}

/*!
 * \brief Sets the type of the Enemy.
 * 
 * This function updates the type attribute of the Enemy object.
 * 
 * \param type The new type value to be assigned.
 */
void Enemy::setType(QString type) {
    this->type = type;
}

/*!
 * \brief Gets the current health of the Enemy.
 * 
 * This function returns the current health value of the Enemy object.
 * 
 * \return int The current health of the Enemy.
 */
int Enemy::getHealth() {
    return this->health;
}

/*!
 * \brief Gets the current speed of the Enemy.
 * 
 * This function returns the current speed value of the Enemy object.
 * 
 * \return int The current speed of the Enemy.
 */
int Enemy::getSpeed() {
    return this->speed;
}

/*!
 * \brief Gets the current damage value of the Enemy.
 * 
 * This function returns the current damage value of the Enemy object.
 * 
 * \return int The current damage of the Enemy.
 */
int Enemy::getDamage() {
    return this->damage;
}

/*!
 * \brief Gets the current reward value of the Enemy.
 * 
 * This function returns the current reward value of the Enemy object.
 * 
 * \return int The current reward value of the Enemy.
 */
int Enemy::getReward() {
    return this->reward;
}

/*!
 * \brief Gets the current type of the Enemy.
 * 
 * This function returns the current type value of the Enemy object.
 * 
 * \return QString The current type of the Enemy.
 */
QString Enemy::getType() {
    return this->type;
}

/*!
 * \brief Reduces the Enemy's health by a specified amount.
 * 
 * This function decreases the Enemy's health by the given damage value. If the health 
 * drops to 0 or below, the Enemy is removed from the scene, and the `enemyDied` signal is 
 * emitted. Otherwise, the sprite is updated to reflect the new health status.
 * 
 * \param damage The amount of health to subtract from the Enemy.
 */
void Enemy::takeDamage(int damage) {
    // Calculates the new health of the enemy
    int newHealth = this->getHealth() - damage;

    // If the enemy does not have any health left, then remove the enemy from the map
    if (newHealth <= 0) {
        this->setHealth(0);
        if (this->scene()) {
            this->scene()->removeItem(this);
        }
        emit this->enemyDied(this);
    }
    // Update the new health and sprite to the enemy after taking damage
    else {
        this->setHealth(newHealth);
        this->setSprite();
    }
}

/*!
 * \brief Destructor for the Enemy class.
 * 
 * This destructor is called when an Enemy object is destroyed.
 */
Enemy::~Enemy() {

}
