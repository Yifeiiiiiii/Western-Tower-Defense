/*!
 * \brief Implementation of the TowerShop class and ShopTowerButton widget.
 * 
 * This file implements the TowerShop class, which manages the UI for the tower shop in the game, 
 * including tower selection, player money, and shop interactions. It also includes the ShopTowerButton 
 * class, which handles the appearance and behavior of buttons for selecting different tower types.
 * 
 * The TowerShop class allows the player to select towers, view their money balance, and interact with 
 * the shop interface, while the ShopTowerButton class manages individual tower selection buttons.
 * 
 * \author Kyle Chen
 */

#ifndef TOWERSHOP_H
#define TOWERSHOP_H

#include <QGraphicsScene>
#include <QGraphicsRectItem>
#include <QGraphicsTextItem>
#include <QVector>
#include <QObject>
#include <QPair>
#include <QFont>
#include "tower.h"

class Tower; // Forward declaration

class TowerShop : public QObject
{
    Q_OBJECT

public:
    /*!
     * \brief Constructs a TowerShop instance.
     * 
     * Initializes the shop with a given scene, position, size, and starting money.
     * 
     * \param scene The QGraphicsScene where the shop will be displayed.
     * \param x The x-coordinate of the shop's position.
     * \param y The y-coordinate of the shop's position.
     * \param width The width of the shop's display area.
     * \param height The height of the shop's display area.
     */
    TowerShop(QGraphicsScene* scene, int x, int y, int width, int height);

    /*!
     * @brief Destructor for the TowerShop class.
     *
     * This function cleans up dynamically allocated Tower objects when the shop is destroyed.
     */
    ~TowerShop();

    /*!
     * @brief Initializes the shop UI elements.
     *
     * Creates the shop panel, tower selection buttons, and updates the money display.
     */
    void initialize();

    /*!
     * @brief Updates the display of the player's money.
     *
     * Refreshes the money text displayed in the shop UI.
     */
    void updateMoneyDisplay();


    int getMoney() const { return money; }

    /*!
     * @brief Sets the amount of money in the shop.
     *
     * Updates the current money value and the money display in the shop UI.
     * 
     * \param value The new money value to be displayed.
     */
    void setMoney(int value);

    /*!
     * @brief Checks if the player can afford a specific tower.
     *
     * Determines if the player has enough money to purchase a specified tower.
     * 
     * \param towerType The type of tower to check for affordability.
     * \return bool True if the player can afford the tower, false otherwise.
     */
    bool canAfford(Tower* towerType) const;

    /*!
     * @brief Adds a specified amount of money to the shop.
     *
     * Increases the money balance by the given value and updates the display.
     * 
     * \param value The amount of money to add.
     */
    void addMoney(int value);

signals:
    void towerSelected(Tower* tower);

private:
    QGraphicsScene* scene;
    int x, y, width, height;
    int money;

    QGraphicsRectItem* panel;
    QGraphicsTextItem* titleText;
    QGraphicsTextItem* moneyText;
    QVector<QGraphicsRectItem*> towerButtons;
    QVector<QGraphicsTextItem*> towerLabels;
    QVector<Tower*> towers;

    /*!
     * @brief Sets up the available tower types for purchase.
     *
     * This function creates instances of different tower types and adds them to the towers list.
     */
    void setupTowerTypes();

    /*!
     * @brief Creates the main panel for the tower shop.
     *
     * Sets up the appearance of the shop's panel, including the title and money display.
     */
    void createShopPanel();

    /*!
     * @brief Creates buttons for each available tower type in the shop.
     *
     * For each tower, a button is created with an image of the tower, its name, and its cost.
     */
    void createTowerButtons();
};

#endif // TOWERSHOP_H
