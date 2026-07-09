/*!
 * \brief The Tower class represents a tower in the game.
 * 
 * This class manages tower attributes, sprite rendering, attack mechanics, 
 * and enemy targeting for a tower defense game.
 * 
 * \author Michael Gao
 */

#ifndef TOWER_H
#define TOWER_H

#include <QString>
#include <QImage>
#include <QLabel>
#include <QPixmap>
#include <QtWidgets/qgraphicsitem.h>
#include "enemy.h"

class Tower : public QObject, public QGraphicsPixmapItem
{
public:
    /*!
     * \brief Constructor for tower
     * 
     * This constructor initializes a Tower object as a QGraphicsPixmapItem. The parent 
     * parameter allows the tower to be part of a QGraphicsScene hierarchy.
     * 
     * \param parent A pointer to the parent QGraphicsItem (default is nullptr)
     */
    Tower(QGraphicsItem *parent = nullptr);
    
    /*!
     * \brief Gets the current attack speed of the Tower.
     * 
     * This function returns the current attack speed value of the Tower object.
     * 
     * \return double The current attack speed of the Tower.
     */
    double getAtkSpeed();

    /*!
     * \brief Gets the current attack range of the Tower.
     * 
     * This function returns the current attack range value of the Tower object.
     * 
     * \return int The current attack range of the Tower.
     */
    int getAtkRange();

    /*!
     * \brief Gets the current damage of the Tower.
     * 
     * This function returns the current damage value of the Tower object.
     * 
     * \return int The current damage of the Tower.
     */
    int getDamage();

    /*!
     * \brief Gets the current coordinate position of the Tower.
     * 
     * This function returns the current position in terms of coordinates of the Tower object.
     * 
     * \return int The current x coordinate of the Tower.
     * \return int The current y coordinate of the Tower.
     */
    int getPos();

    /*!
     * \brief Gets the current cost of the Tower.
     * 
     * This function returns the current cost value of the Tower object.
     * 
     * \return int The current cost of the Tower.
     */
    int getCost();

    /*!
     * \brief Sets the position of the Tower.
     * 
     * This function updates the position attribute of the Tower object.
     * 
     * \param x X-coordinate of the tower
     * \param y Y-coordinate of the tower
     */
    void setPosition(int,int);

    /*!
     * \brief Pause the tower's attack.
     * 
     * Stops the tower from attacking and disables its attack timer.
     */
    void pauseTower();

    /*!
     * \brief Resume the tower's attack.
     * 
     * Restarts the tower's attack if there's a current target.
     */
    void resumeTower();

    /*!
     * \brief Gets the current attack timer of the Tower.
     * 
     * This function returns the current attack timer value of the Tower object.
     * 
     * \return QTimer* The current attack timer of the Tower.
     */ 
    QTimer* getAttackTimer() const;

    /*!
     * \brief Gets the current type of the Tower.
     * 
     * This function returns the current type value of the Tower object.
     * 
     * \return QString The current type of the Tower.
     */
    QString getType();

    /*!
     * \brief Gets the current sprite of the Tower.
     * 
     * This function returns the current sprite of the Tower object.
     * 
     * \return QPixmap The current sprite of the Tower.
     */
    QPixmap getSprite();

    /*!
     * \brief Check for and target enemies within attack range
     * 
     * This function iterates over all enemies and calculates their distance from the tower. 
     * If an enemy is within the tower's attack range and is closer than any previous target, 
     * it becomes the new target. If the current target moves out of range, it is cleared.
     * 
     * \param enemies List of enemies in the game
     */
    void checkForEnemies(const QList<Enemy*>& enemies);

    /*!
     * \brief Attacks the current target enemy.
     * 
     * If the tower has a current target and the target is within range, this function applies 
     * the tower's damage to the enemy. If the enemy's health drops to zero or below, the 
     * target is cleared.
     */
    void attackEnemy();

    /*!
     * \brief Sets the attack timer for the tower.
     * 
     * This function sets the timer that controls the tower's attack speed. If an existing timer 
     * is already set, it will be stopped and deleted before assigning the new one.
     * 
     * \param timer The new QTimer to be used for the tower's attack timing.
     */
    void setAttackTimer(QTimer* timer);

    /*!
     * @brief Destructor for the Tower class.
     *
     * This function is called when a tower is sold or removed from the board. 
     */
    ~Tower();

protected:
    /*!
     * \brief Sets the sprite for the Tower based on its type.
     *
     * This function loads and sets the appropriate sprite for the Enemy object depending 
     * on its type (`White`, `Grey`, or `Canada`).
     */
    void setSprite();

    /*!
     * \brief Sets the attack speed of the Tower.
     * 
     * This function updates the attack speed attribute of the Tower object.
     * 
     * \param speed The new attack speed value to be assigned.
     */
    void setAtkSpeed(double);

    /*!
     * \brief Sets the attack range of the Tower.
     * 
     * This function updates the attack range attribute of the Tower object.
     * 
     * \param range The new attack range value to be assigned.
     */
    void setAtkRange(int);

    /*!
     * \brief Sets the damage of the Tower.
     * 
     * This function updates the damage attribute of the Tower object.
     * 
     * \param damage The new damage value to be assigned.
     */
    void setDamage(int);

    /*!
     * \brief Sets the type of the Tower.
     * 
     * This function updates the type attribute of the Tower object.
     * 
     * \param type The new type value to be assigned.
     */
    void setType(QString);

    /*!
     * \brief Sets the cost of the Tower.
     * 
     * This function updates the cost attribute of the Tower object.
     * 
     * \param cost The new cost value to be assigned.
     */
    void setCost(int);

    QTimer* attackTimer;
    Enemy* currentTarget;


private:
    double atkSpeed;
    int damage;
    int x, y;
    int cost;
    int atkRange;
    QString type;
    QString sprite;
    QPixmap pix;
    bool isPaused;
};

#endif // TOWER_H
