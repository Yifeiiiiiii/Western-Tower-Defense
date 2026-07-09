/*!
 * \brief Implementation of the PlayerHealth class.
 * 
 * This file contains the implementation of the PlayerHealth class, which manages 
 * the player's health display and updates its status based on in-game events.
 * 
 * \author Kyle Chen
 */

#include "playerhealth.h"
#include <QString>
#include <QColor>

/*!
 * \brief Constructs a PlayerHealth object.
 * 
 * Initializes the player's health display with a specified initial health value, as well 
 * as sets the default font and text color.
 * 
 * \param initialHealth The starting health of the player.
 * \param parent Parent QGraphicsItem.
 */
PlayerHealth::PlayerHealth(int initialHealth, QGraphicsItem* parent)
    : QGraphicsTextItem(parent), health(initialHealth)
{
    // Set initial font and color
    setFont(QFont("Arial", 10, QFont::Bold));
    setDefaultTextColor(Qt::green);
    updateDisplay();
}

/*!
 * \brief Decreases the player's health.
 * 
 * This function reduces the player's health by the specified amount and updates the display.
 * It also changes the text color based on remaining health levels.
 * 
 * \param amount The amount to decrease the player's health by.
 */
void PlayerHealth::decrease(int amount) {
    health -= amount;

    // Change color based on health
    if (health <= 20) {
        setDefaultTextColor(Qt::red);
    } else if (health <= 50) {
        setDefaultTextColor(QColor(255, 165, 0)); // Orange
    }

    updateDisplay();
}

/*!
 * \brief Increases the player's health.
 * 
 * This function increases the player's health by the specified amount and updates the display.
 * It also resets the text color if health is above a threshold.
 * 
 * \param amount The amount to increase the player's health by.
 */
void PlayerHealth::increase(int amount) {
    health += amount;

    // Reset color if health improves
    if (health > 50) {
        setDefaultTextColor(Qt::green);
    }

    updateDisplay();
}

/*!
 * \brief Updates the health display text.
 * 
 * This function updates the on-screen text to reflect the current health value.
 */
void PlayerHealth::updateDisplay() {
    setPlainText(QString("Health: %1").arg(health));
}

/*!
 * \brief Retrieves the current health value.
 * 
 * This function returns the current health value of the player.
 * 
 * \return int The current health of the player.
 */
int PlayerHealth::getCurrentHealth() const {
    return health;
}

/*!
 * \brief Checks if the game is over.
 * 
 * Determines if the player's health has reached zero or below.
 * 
 * \return bool True if the player's health is 0 or less, otherwise false.
 */
bool PlayerHealth::isGameOver() const {
    return health <= 0;
}
