/*!
 * \brief Implements the main menu screen for the Tower Defense game.
 * 
 * The MainMenuScreen class creates a QGraphicsScene containing the title card 
 * and three buttons: Start Game, Instructions, and Exit. It emits signals to 
 * navigate between different screens and to exit the game.
 * 
 * \author Andy Hwang
 */

#include "mainmenuscreen.h"
#include <QGraphicsProxyWidget>
#include <QApplication>

/*!
 * \brief Constructs the MainMenuScreen.
 * 
 * Initializes the main menu UI with a title card and buttons for starting the game, 
 * viewing instructions, and exiting the application. Each button triggers a corresponding 
 * signal when clicked.
 * 
 * \param parent The parent QObject (default is nullptr).
 */
MainMenuScreen::MainMenuScreen(QObject *parent) : QGraphicsScene(parent) {
    setSceneRect(0, 0, 800, 650);

    // Load and add the title card image
    QPixmap titleCard(":/mainMenu/titleCard.png"); // Use resource path in assets.qrc
    QGraphicsPixmapItem *titleItem = new QGraphicsPixmapItem(titleCard);

    // Set Start Button
    QPushButton *startButton = new QPushButton("Start Game");
    startButton->setFixedSize(250, 50);
    startButton->setAttribute(Qt::WA_TranslucentBackground);
    startButton->setStyleSheet("background-color: #E6D6FF;"
                               "color: #100029;"
                               "border-style: outset;"
                               "border-width: 1px;"
                               "border-radius: 2px;"
                               "border-color: #C099FF;");

    // Set Instructions Button
    QPushButton *instructionsButton = new QPushButton("Instructions");
    instructionsButton->setFixedSize(250, 50);
    instructionsButton->setAttribute(Qt::WA_TranslucentBackground);
    instructionsButton->setStyleSheet("background-color: #E6D6FF;"
                               "color: #100029;"
                               "border-style: outset;"
                               "border-width: 1px;"
                               "border-radius: 2px;"
                               "border-color: #C099FF;");


    // Set Exit Button
    QPushButton *exitButton = new QPushButton("Exit");
    exitButton->setFixedSize(250, 50);
    exitButton->setAttribute(Qt::WA_TranslucentBackground);
    exitButton->setStyleSheet("background-color: #E6D6FF;"
                                      "color: #100029;"
                                      "border-style: outset;"
                                      "border-width: 1px;"
                                      "border-radius: 2px;"
                                      "border-color: #C099FF;");

    addItem(titleItem); // Add the image to the scene
    QGraphicsProxyWidget *startProxy = addWidget(startButton);
    QGraphicsProxyWidget *instructionsProxy = addWidget(instructionsButton);
    QGraphicsProxyWidget *exitProxy = addWidget(exitButton);


    titleItem->setPos(10, 50); // Position the image
    startProxy->setPos(500, 250);
    instructionsProxy->setPos(500,310);
    exitProxy->setPos(500, 370);

    connect(startButton, &QPushButton::clicked, this, &MainMenuScreen::startGameSignal);
    connect(instructionsButton, &QPushButton::clicked, this, &MainMenuScreen::openInstructionsSignal);
    connect(exitButton, &QPushButton::clicked, qApp, &QApplication::quit);
}

/*!
 * \brief Destructor for the MainMenuScreen class.
 * 
 * This destructor is called when the MainMenuScreen object is destroyed.
 */
MainMenuScreen::~MainMenuScreen()
{

}
