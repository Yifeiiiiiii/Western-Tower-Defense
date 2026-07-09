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

#include "mainwindow.h"
#include "enemyspawner.h"
#include "instructionscreen.h"
#include "towerCanadaGoose.h"
#include "towerGreyGoose.h"
#include "towerWhiteGoose.h"
#include <QDebug>
#include <QPushButton>
#include <QTimer>
#include <QGraphicsProxyWidget>
#include <QMessageBox>

/*!
 * \brief Constructs the MainWindow object and initializes UI components.
 * 
 * The constructor sets up the main window properties, creates the view,
 * initializes the game scene and UI components such as the main menu
 * and instruction screen, and connects necessary signals and slots.
 * 
 * \param parent Pointer to the parent QWidget (default is nullptr).
 */
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , selectedTowerType(nullptr)
    , ghostTower(nullptr)
    , towerShop(nullptr)
    , gamePaused(false)

{
    // Set window title and size
    setWindowTitle("Tower Defense Game");
    resize(1000, 1000);

    // Set cell size based on window size
    cellSize = 30;

    // Create and set view
    view = new QGraphicsView(this);

    // Set the view as central widget
    setCentralWidget(view);

    // Configure view
    view->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    view->setRenderHint(QPainter::Antialiasing);
    view->setSceneRect(0, 0, GameMap::GRID_WIDTH * cellSize + 200, GameMap::GRID_HEIGHT * cellSize);

    // Create and initialize the game scene
    gameScene = new QGraphicsScene(this);
    gameMap = new GameMap(gameScene, cellSize);
    gameMap->initializeGrid();

    // Create and initialize the main menu page
    mainMenu = new MainMenuScreen(this);

    // Create and initialize the instructions page
    instructions = new InstructionScreen(this);

    // Set initial scene in view
    view->setScene(mainMenu);

    // Connect signals
    connect(mainMenu, &MainMenuScreen::startGameSignal, this, &MainWindow::displayGame);
    connect(mainMenu, &MainMenuScreen::openInstructionsSignal, this, &MainWindow::displayInstructions);
    connect(instructions, &InstructionScreen::mainMenuSignal, this, &MainWindow::displayMenu);
}

/*!
 * \brief Displays the game scene and initializes game components.
 * 
 * This function sets up the game scene, initializes the tower shop,
 * buttons, player health, enemy spawner, and connects relevant signals.
 */
void MainWindow::displayGame() {
    view->setScene(gameScene);

    // Create tower shop
    int shopX = GameMap::GRID_WIDTH * cellSize + 10;
    int shopY = 10;
    int shopWidth = 180;
    int shopHeight = GameMap::GRID_HEIGHT * cellSize - 20;

    towerShop = new TowerShop(gameScene, shopX, shopY, shopWidth, shopHeight);
    towerShop->initialize();

    setupStartWaveButton();
    setupPauseButton();
    setupPlayerHealth();
    setupRestartButton();
    enemySpawner = new EnemySpawner(gameScene, gameMap, cellSize);

    // Connect tower selection signal
    connect(towerShop, &TowerShop::towerSelected, this, &MainWindow::handleTowerSelection);
    connect(enemySpawner, &EnemySpawner::enemyDefeated, towerShop, &TowerShop::addMoney);
    connect(enemySpawner, &EnemySpawner::enemyReachedEnd, this, [this](int damage) {
        playerHealth->decrease(damage);

        //Check users hp after each time HP is lost
        if (playerHealth->isGameOver()) {
            QMessageBox* gameOverMessage = new QMessageBox();
            gameOverMessage->setWindowTitle("Game Over");
            gameOverMessage->setText("You lost. Your defenses have been overwhelmed!");
            gameOverMessage->setStandardButtons(QMessageBox::Ok);
            gameOverMessage->exec();
            delete gameOverMessage;

            enemySpawner->resetWave();
            towers.clear();
            // Go back to main menu
            view->setScene(mainMenu);
            // Create a new game scene
            gameScene = new QGraphicsScene(this);
            // Recreate the game map
            gameMap = new GameMap(gameScene, cellSize);
            gameMap->initializeGrid();
        }
    });

    // Setup Game update timer
    gameUpdateTimer = new QTimer(this);
    connect(gameUpdateTimer, &QTimer::timeout, this, &MainWindow::updateGame);
    gameUpdateTimer->start(100);

    connect(enemySpawner, &EnemySpawner::waveCompleted, this, &MainWindow::onWaveCompleted);

    // Enable mouse tracking for the view
    view->setMouseTracking(true);
    setMouseTracking(true);
}

/*!
 * \brief Updates the game state every timer tick.
 * 
 * This function iterates through all towers and updates their targeting based
 * on active enemies.
 */
void MainWindow::updateGame() {
    // Get the current enemies from the spawner
    QList<Enemy*> activeEnemies = enemySpawner->getSpawnedEnemies();

    // Update each tower
    for (Tower* tower : towers) {
        tower->checkForEnemies(activeEnemies);
    }
}

/*!
 * \brief Sets up the player's health display.
 * 
 * This function initializes the PlayerHealth object and positions it within the game scene.
 */
void MainWindow::setupPlayerHealth() {
    playerHealth = new PlayerHealth();

    // Position the health display
    playerHealth->setPos(
        GameMap::GRID_WIDTH * cellSize + 120,
        20
        );

    gameScene->addItem(playerHealth);
}

/*!
 * \brief Sets up the Start Wave button.
 * 
 * This function creates a QPushButton for starting waves, positions it in the game scene,
 * and connects it to the startWave function.
 */
void MainWindow::setupStartWaveButton() {
    // Create a button for starting waves
    startWaveButton = new QPushButton("Start Wave");
    startWaveButton->setFixedSize(150, 22);

    // Add button to scene
    QGraphicsProxyWidget* buttonProxy = gameScene->addWidget(startWaveButton);
    buttonProxy->setPos(GameMap::GRID_WIDTH * cellSize + 15,
                        GameMap::GRID_HEIGHT * cellSize - 50);

    // Connect button to start wave function
    connect(startWaveButton, &QPushButton::clicked, this, &MainWindow::startWave);
}

/*!
 * \brief Displays the main menu scene.
 * 
 * Shows the main menu scene with the main menu screen object
 */
void MainWindow::displayMenu() {
    view->setScene(mainMenu);
}

/*!
 * \brief Displays the instructions scene.
 * 
 * Shows the main menu scene with the instructions screen object
 */
void MainWindow::displayInstructions() {
    view->setScene(instructions);
}

/*!
 * \brief Destructor for MainWindow.
 * 
 * Cleans up dynamically allocated memory to prevent memory leaks.
 */
MainWindow::~MainWindow()
{
    delete gameMap;
    delete towerShop;
    delete enemySpawner;
    delete playerHealth;
}

/*!
 * \brief Handles mouse press events.
 * 
 * Detects where the user clicks and places a tower if a valid tower position is clicked.
 * 
 * \param event Pointer to the QMouseEvent instance.
 */
void MainWindow::mousePressEvent(QMouseEvent *event)
{
    if (selectedTowerType != nullptr) {
        QPoint viewPos = view->mapFromGlobal(event->globalPosition().toPoint());
        QPointF scenePos = view->mapToScene(viewPos);

        // Convert to grid coordinates
        int gridX = static_cast<int>(scenePos.x()) / cellSize;
        int gridY = static_cast<int>(scenePos.y()) / cellSize;

        // Check if clicked on a valid tower position
        if (gameMap->isValidTowerPosition(gridX, gridY)) {
            placeTower(gridX, gridY);
        }
    }

    QMainWindow::mousePressEvent(event);
}

/*!
 * \brief Handles tower selection.
 * 
 * This function selects or deselects a tower based on user interaction and affordability.
 * 
 * \param tower Pointer to the selected Tower object.
 */
void MainWindow::handleTowerSelection(Tower* tower)
{
    if ((selectedTowerType != nullptr) && (tower->getType() == selectedTowerType->getType())) {
        // Deselect if clicking the same tower
        selectedTowerType = nullptr;
        removeGhostTower();
        qDebug() << "towerDeselected";
    } else if (towerShop->canAfford(tower)) {
        // Select new tower if affordable
        selectedTowerType = tower;
        createGhostTower(tower);
        qDebug() << "tower selected" << tower->getType();
    } else {
        // Show insufficient funds message (could add a status bar or message dialog)
        qDebug() << "Cannot afford this tower!";
    }
}

/*!
 * \brief Creates a ghost version of the selected tower.
 * 
 * This function visually represents where a tower will be placed.
 * 
 * \param tower Pointer to the selected Tower object.
 */
void MainWindow::createGhostTower(Tower* tower)
{
    // Remove existing ghost tower if any
    removeGhostTower(); 

    // Get the sprite from the tower object
    QPixmap towerSprite = tower->getSprite();

    // Create a QGraphicsPixmapItem instead of a QGraphicsRectItem
    ghostTower = gameScene->addPixmap(towerSprite);

    // Set properties to mimic ghost effect
    ghostTower->setOpacity(0.5);   // Make it semi-transparent
    ghostTower->setZValue(2);      // Ensure it is drawn above other elements

    // Optional: Scale to fit cell size if needed
    ghostTower->setScale(static_cast<double>(cellSize) / towerSprite.width());
}

/*!
 * \brief Updates the ghost tower's position.
 * 
 * Moves the ghost tower to follow the mouse cursor.
 * 
 * \param pos Position of the mouse cursor in the view.
 */
void MainWindow::updateGhostTower(QPoint pos)
{
    if (ghostTower) {
        QPointF scenePos = view->mapToScene(pos);
        int gridX = static_cast<int>(scenePos.x()) / cellSize;
        int gridY = static_cast<int>(scenePos.y()) / cellSize;

        ghostTower->setPos(gridX * cellSize, gridY * cellSize);

        // Change appearance based on valid placement
        if (gameMap->isValidTowerPosition(gridX, gridY)) {
            ghostTower->setOpacity(0.5);
        } else {
            ghostTower->setOpacity(0.3);
        }
    }
}

/*!
 * \brief Removes the ghost tower from the scene.
 * 
 * Deletes the ghost tower off the screen
 */
void MainWindow::removeGhostTower()
{
    if (ghostTower) {
        gameScene->removeItem(ghostTower);
        delete ghostTower;
        ghostTower = nullptr;
    }
}

/*!
 * \brief Places a tower at the specified grid location.
 * 
 * This function will place the tower at the location specified by the user
 * 
 * \param x X-coordinate of the grid.
 * \param y Y-coordinate of the grid.
 */
void MainWindow::placeTower(int x, int y)
{
    if (selectedTowerType != nullptr) {
        Tower* newTower;
        if (selectedTowerType->getType() == "Canada") {
            newTower = new towerCanadaGoose();
        } else if (selectedTowerType->getType() == "White") {
            newTower = new towerWhiteGoose();
        } else if (selectedTowerType->getType() == "Grey") {
            newTower = new towerGreyGoose();
        }

        // Setup tower attack timer
        newTower->setAttackTimer(new QTimer(newTower));
        connect(newTower->getAttackTimer(), &QTimer::timeout, newTower, &Tower::attackEnemy);

        if (gamePaused) {
            newTower->pauseTower();
        }

        // Update list of towers
        this->towers.append(newTower);

        // Scale the tower to fit the cell size
        QPixmap originalSprite = newTower->getSprite();
        double scaleFactor = static_cast<double>(cellSize) / qMax(originalSprite.width(), originalSprite.height());
        newTower->setScale(scaleFactor);
        newTower->setPosition(x * cellSize, y * cellSize);

        newTower->setZValue(1);  // Draw above the grid
        gameScene->addItem(newTower);

        // Deduct the cost
        towerShop->setMoney(towerShop->getMoney() - newTower->getCost());

        // Reset selection if can't afford another
        if (!towerShop->canAfford(selectedTowerType)) {
            selectedTowerType = nullptr;
            removeGhostTower();
        }
    }
}

/*!
 * \brief Sets up the Pause button.
 * 
 * This function creates a QPushButton for pausing and resuming the game, positions it in the game scene,
 * and connects it to the togglePause function.
 */
void MainWindow::setupPauseButton() {
    // Create a button for pausing the game
    pauseButton = new QPushButton("Pause");
    pauseButton->setFixedSize(150, 22);

    // Add button to scene
    QGraphicsProxyWidget* buttonProxy = gameScene->addWidget(pauseButton);
    buttonProxy->setPos(GameMap::GRID_WIDTH * cellSize + 15,
                        GameMap::GRID_HEIGHT * cellSize - 80); // Position above the start wave button

    // Connect button to toggle pause function
    connect(pauseButton, &QPushButton::clicked, this, &MainWindow::togglePause);
}

/*!
 * \brief Toggles the game pause state.
 * 
 * This function pauses or resumes the game, updating the Pause button text and controlling
 * enemy spawning and tower actions accordingly.
 */
void MainWindow::togglePause() {
    gamePaused = !gamePaused;

    if (gamePaused) {
        pauseButton->setText("Resume");
        enemySpawner->pauseGame();

        // Pause all towers
        for (Tower* tower : towers) {
            tower->pauseTower();
        }
    } else {
        pauseButton->setText("Pause");
        enemySpawner->resumeGame();

        // Resume all towers
        for (Tower* tower : towers) {
            tower->resumeTower();
        }
    }
}

/*!
 * \brief Handles mouse move events.
 * 
 * Updates the ghost tower's position if a tower type is selected.
 * 
 * \param event Pointer to the QMouseEvent instance.
 */
void MainWindow::mouseMoveEvent(QMouseEvent *event)
{
    qDebug() << "Mouse moved: " << event->pos();

    if (selectedTowerType != nullptr) {
        QPoint viewPos = view->mapFromGlobal(event->globalPosition().toPoint());
        updateGhostTower(viewPos);
    }

    QMainWindow::mouseMoveEvent(event);
}

/*!
 * \brief Restarts the game.
 * 
 * Resets game elements and returns to the main menu.
 */
void MainWindow::restartGame() {

    if (enemySpawner) {
        enemySpawner->resetWave();
    }
    towers.clear();

    // Go back to main menu
    view->setScene(mainMenu);
    // Create a new game scene
    gameScene = new QGraphicsScene(this);
    // Recreate the game map
    gameMap = new GameMap(gameScene, cellSize);
    gameMap->initializeGrid();
}

/*!
 * \brief Sets up the Restart button.
 * 
 * This function creates a QPushButton for restarting the game, positions it in the game scene,
 * and connects it to the restartGame function.
 */
void MainWindow::setupRestartButton() {
    // Create a button for restarting the game
    restartButton = new QPushButton("Restart Game");
    restartButton->setFixedSize(150, 22);

    // Add button to scene
    QGraphicsProxyWidget* buttonProxy = gameScene->addWidget(restartButton);
    buttonProxy->setPos(GameMap::GRID_WIDTH * cellSize + 15,
                        GameMap::GRID_HEIGHT * cellSize - 110);

    // Connect button to restart game function
    connect(restartButton, &QPushButton::clicked, this, &MainWindow::restartGame);
}

/*!
 * \brief Starts a new enemy wave.
 * 
 * This function enables enemy spawning and disables the Start Wave button until the wave is completed.
 */
void MainWindow::startWave() {
    if (startWaveButton->text() == "Start Next Wave" || startWaveButton->text() == "Start Wave") {
        gamePaused = false;
        pauseButton->setText("Pause");

        enemySpawner->startWave();
        startWaveButton->setText("Wave in Progress...");
        startWaveButton->setEnabled(false);
    }
}

/*!
 * \brief Handles wave completion.
 * 
 * Enables the Start Wave button for the next wave.
 */
void MainWindow::onWaveCompleted() {
    startWaveButton->setText("Start Next Wave");
    startWaveButton->setEnabled(true);
}

