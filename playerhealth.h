/*!
 * \brief Implementation of the PlayerHealth class.
 * 
 * This file contains the implementation of the PlayerHealth class, which manages 
 * the player's health display and updates its status based on in-game events.
 * 
 * \author Kyle Chen
 */

#ifndef PLAYERHEALTH_H
#define PLAYERHEALTH_H
#include <QGraphicsTextItem>
#include <QFont>

class PlayerHealth : public QGraphicsTextItem {
public:
    /*!
     * \brief Constructs a PlayerHealth object.
     * 
     * Initializes the player's health display with a specified initial health value, as well 
     * as sets the default font and text color.
     * 
     * \param initialHealth The starting health of the player.
     * \param parent Parent QGraphicsItem.
     */
    PlayerHealth(int initialHealth = 20, QGraphicsItem* parent = nullptr);

    /*!
     * \brief Decreases the player's health.
     * 
     * This function reduces the player's health by the specified amount and updates the display.
     * It also changes the text color based on remaining health levels.
     * 
     * \param amount The amount to decrease the player's health by.
     */
    void decrease(int amount);

    /*!
     * \brief Increases the player's health.
     * 
     * This function increases the player's health by the specified amount and updates the display.
     * It also resets the text color if health is above a threshold.
     * 
     * \param amount The amount to increase the player's health by.
     */
    void increase(int amount);

    /*!
     * \brief Retrieves the current health value.
     * 
     * This function returns the current health value of the player.
     * 
     * \return int The current health of the player.
     */
    int getCurrentHealth() const;

    /*!
     * \brief Checks if the game is over.
     * 
     * Determines if the player's health has reached zero or below.
     * 
     * \return bool True if the player's health is 0 or less, otherwise false.
     */
    bool isGameOver() const;

private:
    int health;

    /*!
     * \brief Updates the health display text.
     * 
     * This function updates the on-screen text to reflect the current health value.
     */
    void updateDisplay();
};
#endif
