/*!
 * \brief Implements the main menu screen for the Tower Defense game.
 * 
 * The MainMenuScreen class creates a QGraphicsScene containing the title card 
 * and three buttons: Start Game, Instructions, and Exit. It emits signals to 
 * navigate between different screens and to exit the game.
 * 
 * \author Andy Hwang
 */

#ifndef MAINMENUSCREEN_H
#define MAINMENUSCREEN_H

#include <QGraphicsScene>
#include <QPushButton>

class MainMenuScreen : public QGraphicsScene {
    Q_OBJECT

public:
    /*!
     * \brief Constructs the MainMenuScreen.
     * 
     * Initializes the main menu UI with a title card and buttons for starting the game, 
     * viewing instructions, and exiting the application. Each button triggers a corresponding 
     * signal when clicked.
     * 
     * \param parent The parent QObject (default is nullptr).
     */
    explicit MainMenuScreen(QObject *parent = nullptr);

    /*!
     * \brief Destructor for the MainMenuScreen class.
     * 
     * This destructor is called when the MainMenuScreen object is destroyed.
     */
    ~MainMenuScreen();

signals:
    void startGameSignal();
    void openInstructionsSignal();
};

#endif // MAINMENUSCREEN_H
