/*!
 * \brief Displays the instruction screen for the game.
 * 
 * The InstructionScreen class displays an instruction screen explaining
 * the game's mechanics, objectives, and UI components. It also provides 
 * a return button to navigate back to the main menu.
 * 
 * \author Andy Hwang
 */

#include "instructionscreen.h"
#include <QGraphicsProxyWidget>
#include <QApplication>
#include <QTextBrowser>

/*!
 * \brief Constructs the instruction screen scene.
 * 
 * This constructor initializes the instruction screen, which includes a title image,
 * a QTextBrowser displaying game instructions, and a return button allowing users to 
 * navigate back to the main menu. The UI elements are positioned within the scene, and 
 * clicking the return button emits a signal to return to the main menu.
 * 
 * \param parent The parent QObject (default is nullptr).
 */
InstructionScreen::InstructionScreen(QObject *parent) : QGraphicsScene(parent) {
    setSceneRect(0, 0, 800, 650);

    // Instructions Title Card
    QPixmap titleCard(":/instructions/instructionsTitle.png"); // Use resource path in assets.qrc
    QGraphicsPixmapItem *titleItem = new QGraphicsPixmapItem(titleCard);
    addItem(titleItem);

    // Set Instructions
    QTextBrowser *instructionsText = new QTextBrowser;
    instructionsText->setHtml(
        "<p>You are a goose tasked to defend Western University from the dangerous invaders.</p>"
        "<p>Use your arsenal of towers to protect your school!</p>"
        "<p>There are various components to this game including:</p>"
        "<ul>"
        "<li>The Map: Where the gameplay takes place</li>"
        "<li>The Path: The route that enemies will follow to get to Western University</li>"
        "<li>The Shop: Where you can use your currency to buy and upgrade towers</li>"
        "<li>The Hub: Where you can see your health, money, and what round you're on</li>"
        "</ul>"
        "<p>You'll start the game with a certain amount of money. Use this money to purchase towers to kill enemies that come your way! When you kill enemies, you'll get more money to buy more towers to defend against the hourds of evil.</p>"
        "<p>Have fun and do your university proud!</p>"
        );
    instructionsText->setFixedSize(500,400);

    QGraphicsProxyWidget *textProxy = addWidget(instructionsText);

    // Set Return Button
    QPushButton *returnButton = new QPushButton("Return to Menu");
    returnButton->setFixedSize(200, 35);
    returnButton->setAttribute(Qt::WA_TranslucentBackground);
    returnButton->setStyleSheet("background-color: #E6D6FF;"
                              "color: #100029;"
                              "border-style: outset;"
                              "border-width: 1px;"
                              "border-radius: 2px;"
                              "border-color: #C099FF;");

    QGraphicsProxyWidget *returnProxy = addWidget(returnButton);

    titleItem->setPos(85,60);
    textProxy->setPos(150,200);
    returnProxy->setPos(300, 500);

    connect(returnButton, &QPushButton::clicked, this, &InstructionScreen::mainMenuSignal);
}

/*!
 * \brief Destructor for the instructionScreen class.
 * 
 * This destructor is called when the instructionScreen object is destroyed.
 */
InstructionScreen::~InstructionScreen()
{

}
