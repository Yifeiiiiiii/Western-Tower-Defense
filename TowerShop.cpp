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

#include "TowerShop.h"
#include "towerCanadaGoose.h"
#include "towerGreyGoose.h"
#include "towerWhiteGoose.h"
#include "tower.h"
#include <QBrush>
#include <QPen>
#include <QGraphicsSceneMouseEvent>

/*!
 * \brief Represents a button in the tower shop UI.
 * 
 * Each button corresponds to a specific tower type. The button displays a sprite of the tower
 * and reacts to hover and mouse press events. When the button is clicked, it notifies the
 * TowerShop that the user has selected the corresponding tower.
 */
class ShopTowerButton : public QGraphicsRectItem {
public:
    /*!
     * \brief Constructor for ShopTowerButton
     * 
     * This constructor initializes a ShopTowerButton for a specific tower. 
     * 
     * \param towerType The tower associated with this button.
     * \param shop The TowerShop instance to notify when the button is pressed.
     */
    ShopTowerButton(Tower* towerType, TowerShop* shop)
        : towerType(towerType), shop(shop) {
        setAcceptHoverEvents(true);
    }

    /*!
     * \brief Sets the sprite image for the tower button.
     * 
     * This function puts the correct sprite image to display for the button.
     * 
     * \param pixmap The image representing the tower sprite.
     */
    void setTowerSprite(const QPixmap& pixmap) {
        //if (spriteItem) {
        //    delete spriteItem;
        //}

        spriteItem = new QGraphicsPixmapItem(pixmap, this);

        // Scale and center the sprite within the button
        QRectF rect = this->rect();
        float scale = qMin(rect.width() / pixmap.width(), rect.height() / pixmap.height()) * 0.8;
        spriteItem->setScale(scale);
        spriteItem->setPos(
            (rect.width() - pixmap.width() * scale) / 2,
            (rect.height() - pixmap.height() * scale) / 2
            );
    }

protected:
    /*!
     * \brief Handles mouse press event when the button is clicked.
     * 
     * Emits a signal to notify the shop that a tower has been selected.
     * 
     * \param event The mouse press event.
     */
    void mousePressEvent(QGraphicsSceneMouseEvent* event) override {
        emit shop->towerSelected(towerType);
        QGraphicsRectItem::mousePressEvent(event);
    }

    /*!
     * \brief Handles hover enter event when the mouse hovers over the button.
     * 
     * Changes the button's brush color to indicate it is being hovered over.
     * 
     * \param event The hover enter event.
     */
    void hoverEnterEvent(QGraphicsSceneHoverEvent* event) override {
        setBrush(QBrush(Qt::lightGray));
        QGraphicsRectItem::hoverEnterEvent(event);
    }

    /*!
     * \brief Handles hover leave event when the mouse leaves the button.
     * 
     * Resets the button's brush color.
     * 
     * \param event The hover leave event.
     */
    void hoverLeaveEvent(QGraphicsSceneHoverEvent* event) override {
        setBrush(QBrush(Qt::transparent));
        QGraphicsRectItem::hoverLeaveEvent(event);
    }

private:
    Tower* towerType;
    TowerShop* shop;
    QGraphicsPixmapItem* spriteItem;

};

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
TowerShop::TowerShop(QGraphicsScene* scene, int x, int y, int width, int height)
    : scene(scene), x(x), y(y), width(width), height(height), money(300)
{
    setupTowerTypes();
}

/*!
 * @brief Destructor for the TowerShop class.
 *
 * This function cleans up dynamically allocated Tower objects when the shop is destroyed.
 */
TowerShop::~TowerShop()
{
    // Scene will clean up the items
    for (Tower* tower : towers) {
        delete tower;
    }
}

/*!
 * @brief Sets up the available tower types for purchase.
 *
 * This function creates instances of different tower types and adds them to the towers list.
 */
void TowerShop::setupTowerTypes()
{
    Tower* greyGoose = new towerGreyGoose();
    Tower* whiteGoose = new towerWhiteGoose();
    Tower* canadaGoose = new towerCanadaGoose();

    towers.append(greyGoose);
    towers.append(whiteGoose);
    towers.append(canadaGoose);
}

/*!
 * @brief Initializes the shop UI elements.
 *
 * Creates the shop panel, tower selection buttons, and updates the money display.
 */
void TowerShop::initialize()
{
    createShopPanel();
    createTowerButtons();
    updateMoneyDisplay();
}

/*!
 * @brief Creates the main panel for the tower shop.
 *
 * Sets up the appearance of the shop's panel, including the title and money display.
 */
void TowerShop::createShopPanel()
{
    // Create main panel
    panel = scene->addRect(x, y, width, height);
    panel->setBrush(QBrush(QColor(200, 200, 200, 200)));
    panel->setPen(QPen(Qt::black, 2));

    // Add title
    QFont titleFont("Arial", 12, QFont::Bold);
    titleText = scene->addText("Tower Shop", titleFont);
    titleText->setPos(x + 12, y + 10);

    // Add money display
    QFont moneyFont("Arial", 12);
    moneyText = scene->addText("", moneyFont);
    moneyText->setPos(x + 10, y + 40);
}

/*!
 * @brief Creates buttons for each available tower type in the shop.
 *
 * For each tower, a button is created with an image of the tower, its name, and its cost.
 */
void TowerShop::createTowerButtons()
{
    const int buttonSize = 60;
    const int margin = 25;  // Increased margin for more spacing
    const int labelMargin = 1;  // Additional margin for label
    const int startY = y + 65;

    for (int i = 0; i < towers.size(); ++i) {
        Tower* tower = towers[i];
        // Create tower button
        ShopTowerButton* button = new ShopTowerButton(tower, this);
        button->setRect(0, 0, buttonSize, buttonSize);
        button->setPos(x + width/2 - buttonSize/2, startY + i * (buttonSize + margin + labelMargin));
        button->setBrush(QBrush(Qt::transparent));
        button->setPen(QPen(Qt::black, 1));
        button->setTowerSprite(tower->getSprite());
        scene->addItem(button);
        towerButtons.append(button);

        // Add tower name and cost on the same line
        QFont labelFont("Arial", 9);
        int cost = tower->getCost();
        QString labelText = tower->getType() + " $" + QString::number(cost);
        QGraphicsTextItem* label = scene->addText(labelText, labelFont);

        // Position label below the button with more padding
        label->setPos(x + width/2 - label->boundingRect().width()/2,
                      startY + i * (buttonSize + margin + labelMargin) + buttonSize + labelMargin);
        towerLabels.append(label);
    }

}

/*!
 * @brief Updates the display of the player's money.
 *
 * Refreshes the money text displayed in the shop UI.
 */
void TowerShop::updateMoneyDisplay()
{
    moneyText->setPlainText("Money: $" + QString::number(money));
}

/*!
 * @brief Sets the amount of money in the shop.
 *
 * Updates the current money value and the money display in the shop UI.
 * 
 * \param value The new money value to be displayed.
 */
void TowerShop::setMoney(int value)
{
    money = value;
    updateMoneyDisplay();
}

/*!
 * @brief Adds a specified amount of money to the shop.
 *
 * Increases the money balance by the given value and updates the display.
 * 
 * \param value The amount of money to add.
 */
void TowerShop::addMoney(int value) {
    money = money + value;
    updateMoneyDisplay();
}

/*!
 * @brief Checks if the player can afford a specific tower.
 *
 * Determines if the player has enough money to purchase a specified tower.
 * 
 * \param towerType The type of tower to check for affordability.
 * \return bool True if the player can afford the tower, false otherwise.
 */
bool TowerShop::canAfford(Tower* towerType) const
{
    if (towerType != nullptr) {
        return money >= towerType->getCost();;
    }
    return false;
}
