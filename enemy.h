/*!
 * \brief The Enemy class represents an enemy in the game.
 *
 * This class defines an enemy object with attributes such as health, speed, damage, 
 * reward, and type. It inherits from `QGraphicsPixmapItem` for graphical representation and 
 * `QObject` for signal-slot functionality.
 * 
 * \author Yifei Ma
 */

#ifndef ENEMY_H
#define ENEMY_H

#include <QString>
#include <QImage>
#include <QLabel>
#include <QPixmap>
#include <QObject>
#include <QtWidgets/qgraphicsitem.h>

class Enemy : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT
public:
    /*!
     * \brief Constructor for enemy
     * 
     * This constructor initializes an Enemy object as a QGraphicsPixmapItem. The parent 
     * parameter allows the enemy to be part of a QGraphicsScene hierarchy.
     * 
     * \param parent A pointer to the parent QGraphicsItem (default is nullptr)
     */
    Enemy(QGraphicsItem *parent = nullptr);

    /*!
     * \brief Destructor for the Enemy class.
     * 
     * This destructor is called when an Enemy object is destroyed.
     */
    ~Enemy();

    /*!
     * \brief Sets the sprite for the Enemy based on its type and health.
     * 
     * This function loads and sets the appropriate sprite for the Enemy object depending 
     * on its type (`Student`, `Professor`, or `TA`) and health level. Different sprites are 
     * used for different health values.
     */
    void setSprite();

    /*!
     * \brief Sets the health of the Enemy.
     * 
     * This function updates the health attribute of the Enemy object.
     * 
     * \param health The new health value to be assigned.
     */
    void setHealth(int);

    /*!
     * \brief Sets the speed of the Enemy.
     * 
     * This function updates the speed attribute of the Enemy object.
     * 
     * \param speed The new speed value to be assigned.
     */    
    void setSpeed(int);

    /*!
     * \brief Sets the damage of the Enemy.
     * 
     * This function updates the damage attribute of the Enemy object.
     * 
     * \param damage The new damage value to be assigned.
     */
    void setDamage(int);
    
    /*!
     * \brief Sets the reward value of the Enemy.
     * 
     * This function updates the reward value attribute of the Enemy object.
     * 
     * \param reward The new reward value to be assigned.
     */
    void setReward(int);

    /*!
     * \brief Sets the type of the Enemy.
     * 
     * This function updates the type attribute of the Enemy object.
     * 
     * \param type The new type value to be assigned.
     */
    void setType(QString);

    /*!
     * \brief Gets the current health of the Enemy.
     * 
     * This function returns the current health value of the Enemy object.
     * 
     * \return int The current health of the Enemy.
     */
    int getHealth();

    /*!
     * \brief Gets the current speed of the Enemy.
     * 
     * This function returns the current speed value of the Enemy object.
     * 
     * \return int The current speed of the Enemy.
     */
    int getSpeed();

    /*!
     * \brief Gets the current damage value of the Enemy.
     * 
     * This function returns the current damage value of the Enemy object.
     * 
     * \return int The current damage of the Enemy.
     */
    int getDamage();

    /*!
     * \brief Gets the current reward value of the Enemy.
     * 
     * This function returns the current reward value of the Enemy object.
     * 
     * \return int The current reward value of the Enemy.
     */
    int getReward();

    /*!
     * \brief Gets the current health of the Enemy.
     * 
     * This function returns the current health value of the Enemy object.
     * 
     * \return int The current health of the Enemy.
     */
    QString getType();

    /*!
     * \brief Reduces the Enemy's health by a specified amount.
     * 
     * This function decreases the Enemy's health by the given damage value. If the health drops to 0 or below, the Enemy is removed from the scene, and the `enemyDied` signal is emitted. Otherwise, the sprite is updated to reflect the new health status.
     * 
     * \param damage The amount of health to subtract from the Enemy.
     */
    void takeDamage(int);

    bool isDead() const { return health <= 0; }

    /*!
     * \brief Returns the bounding rectangle of the Enemy.
     * 
     * This function defines the area that encloses the Enemy object. It is used by the Qt graphics system for rendering and collision detection.
     * 
     * \return QRectF The bounding rectangle with a fixed size of 30x30.
     */
    QRectF boundingRect() const override;

signals:
    /*!
     * \brief Signal emitted when the Enemy dies.
     * 
     * This function defines the process that takes place when the an enemy dies.
     * 
     * \param enemy Pointer to the Enemy object that died.
     */
    void enemyDied(Enemy* enemy);

private:
    int health;
    int speed;
    int damage;
    int reward;
    QString type;
    QString sprite;
    QPixmap pix;
};

#endif // ENEMY_H
