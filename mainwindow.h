/*!
 * \brief Implementation of the MainWindow class for the Tower Defense game.
 * 
 * This class manages the main game window, initializes game components,
 * handles user interactions, and controls game logic such as tower placement,
 * wave spawning, and player health management.
 * 
 * \author Kyle Chen
 * \author Andy Hwang
 */

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QMouseEvent>
#include <QGraphicsProxyWidget>
#include <QPushButton>
#include <QTimer>
#include "GameMap.h"
#include "TowerShop.h"
#include "mainmenuscreen.h"
#include "instructionscreen.h"
#include "playerhealth.h"

// Forward declarations
class EnemySpawner;

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    /*!
     * \brief Constructs the MainWindow object and initializes UI components.
     * 
     * The constructor sets up the main window properties, creates the view,
     * initializes the game scene and UI components such as the main menu
     * and instruction screen, and connects necessary signals and slots.
     * 
     * \param parent Pointer to the parent QWidget (default is nullptr).
     */
    MainWindow(QWidget *parent = nullptr);

    /*!
     * \brief Destructor for MainWindow.
     * 
     * Cleans up dynamically allocated memory to prevent memory leaks.
     */
    ~MainWindow();

private slots:
    /*!
     * \brief Restarts the game.
     * 
     * Resets game elements and returns to the main menu.
     */
    void restartGame();

    /*!
     * \brief Displays the game scene and initializes game components.
     * 
     * This function sets up the game scene, initializes the tower shop,
     * buttons, player health, enemy spawner, and connects relevant signals.
     */
    void displayGame();

    /*!
     * \brief Displays the main menu scene.
     * 
     * Shows the main menu scene with the main menu screen object
     */
    void displayMenu();

    /*!
     * \brief Displays the instructions scene.
     * 
     * Shows the main menu scene with the instructions screen object
     */
    void displayInstructions();

    /*!
     * \brief Handles tower selection.
     * 
     * This function selects or deselects a tower based on user interaction and affordability.
     * 
     * \param tower Pointer to the selected Tower object.
     */
    void handleTowerSelection(Tower* towerType);

    /*!
     * \brief Starts a new enemy wave.
     * 
     * This function enables enemy spawning and disables the Start Wave button until the wave is completed.
     */
    void startWave();

    /*!
     * \brief Sets up the Start Wave button.
     * 
     * This function creates a QPushButton for starting waves, positions it in the game scene,
     * and connects it to the startWave function.
     */
    void setupStartWaveButton();

    /*!
     * \brief Sets up the Restart button.
     * 
     * This function creates a QPushButton for restarting the game, positions it in the game scene,
     * and connects it to the restartGame function.
     */
    void setupRestartButton();

    /*!
     * \brief Handles wave completion.
     * 
     * Enables the Start Wave button for the next wave.
     */
    void onWaveCompleted();

protected:
    /*!
     * \brief Handles mouse press events.
     * 
     * Detects where the user clicks and places a tower if a valid tower position is clicked.
     * 
     * \param event Pointer to the QMouseEvent instance.
     */
    void mousePressEvent(QMouseEvent *event) override;

    /*!
     * \brief Handles mouse move events.
     * 
     * Updates the ghost tower's position if a tower type is selected.
     * 
     * \param event Pointer to the QMouseEvent instance.
     */
    void mouseMoveEvent(QMouseEvent *event) override;

private:
    Ui::MainWindow *ui;
    QGraphicsView *view;
    QGraphicsScene *gameScene;
    GameMap *gameMap;
    MainMenuScreen *mainMenu;
    InstructionScreen *instructions;
    int cellSize;
    Tower* selectedTowerType;
    QGraphicsPixmapItem *ghostTower;
    QList<Tower*> towers;
    QTimer* gameUpdateTimer;
    TowerShop *towerShop;
    EnemySpawner* enemySpawner;
    QPushButton* startWaveButton;
    QPushButton* pauseButton;
    QPushButton* restartButton;
    bool gamePaused;

    /*!
     * \brief Updates the game state every timer tick.
     * 
     * This function iterates through all towers and updates their targeting based
     * on active enemies.
     */
    void updateGame();

    /*!
     * \brief Sets up the Pause button.
     * 
     * This function creates a QPushButton for pausing and resuming the game, positions it in the game scene,
     * and connects it to the togglePause function.
     */
    void setupPauseButton();

    /*!
     * \brief Toggles the game pause state.
     * 
     * This function pauses or resumes the game, updating the Pause button text and controlling
     * enemy spawning and tower actions accordingly.
     */
    void togglePause();

    /*!
     * \brief Creates a ghost version of the selected tower.
     * 
     * This function visually represents where a tower will be placed.
     * 
     * \param tower Pointer to the selected Tower object.
     */
    void createGhostTower(Tower* tower);

    /*!
     * \brief Updates the ghost tower's position.
     * 
     * Moves the ghost tower to follow the mouse cursor.
     * 
     * \param pos Position of the mouse cursor in the view.
     */
    void updateGhostTower(QPoint pos);

    /*!
     * \brief Removes the ghost tower from the scene.
     * 
     * Deletes the ghost tower off the screen
     */
    void removeGhostTower();

    /*!
     * \brief Places a tower at the specified grid location.
     * 
     * This function will place the tower at the location specified by the user
     * 
     * \param x X-coordinate of the grid.
     * \param y Y-coordinate of the grid.
     */
    void placeTower(int x, int y);

    PlayerHealth* playerHealth;

    /*!
     * \brief Sets up the player's health display.
     * 
     * This function initializes the PlayerHealth object and positions it within the game scene.
     */
    void setupPlayerHealth();

};
#endif // MAINWINDOW_H
