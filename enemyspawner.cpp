/*!
 * \brief This class is responsible for spawning enemies into the game.
 *
 * This class implements the functions required to spawn enemies into the map, as well as 
 * remove them from the map
 * 
 * \author Kyle Chen
 */

#include "enemyspawner.h"
#include "enemyStudent.h"
#include "enemyProfessor.h"
#include "enemyTA.h"
#include <QGraphicsProxyWidget>
#include <QPropertyAnimation>
#include <QRandomGenerator>
#include <QQueue>
#include <QMessageBox>

/*!
 * \brief Constructs an enemySpawner object
 *
 * This class handles spawning enemies in waves on a given game map. It initializes the 
 * enemy spawning timer and creates an enemy list display.
 * 
 * \param scene Pointer to the QGraphicsScene where enemies will be spawned.
 * \param gameMap Pointer to the GameMap object representing the game grid.
 * \param cellSize The size of each grid cell in pixels.
 */
EnemySpawner::EnemySpawner(QGraphicsScene* scene, GameMap* gameMap, int cellSize)
    : scene(scene),
    gameMap(gameMap),
    currentWave(0),
    enemiesRemaining(0),
    cellSize(cellSize),
    isPaused(false)
{
     // Initialize and connect the spawn timer
    spawnTimer = new QTimer(this);
    connect(spawnTimer, &QTimer::timeout, this, &EnemySpawner::spawnEnemy);

    // Create enemy list display
    enemyListDisplay = scene->addText("No enemies spawned yet");
    enemyListDisplay->setPos(gameMap->getGridWidth() * cellSize + 200, 10);
    enemyListDisplay->setTextWidth(170);
    enemyListDisplay->setDefaultTextColor(Qt::white);
}

/*!
 * \brief Updates the enemy list display with the current wave's enemy status.

 * This function dynamically updates a styled HTML-based display, providing 
 * real-time information on spawned enemies, their types, and health values.
 *  
 * \param scene Pointer to the QGraphicsScene where enemies will be spawned.
 * \param gameMap Pointer to the GameMap object representing the game grid.
 * \param cellSize The size of each grid cell in pixels.
 */
void EnemySpawner::updateEnemyListDisplay()
{
    // Create a styled HTML-based display for dark background
    QString displayText = QString(
        "<div style='background-color:#2c2c2c; color:#e0e0e0; padding:10px; border-radius:5px; font-family:Arial,sans-serif;'>"
        "<h3 style='color:#f0f0f0; margin:0 0 10px 0; border-bottom:1px solid #444; padding-bottom:5px;'>"
        "Wave %1 Enemy Status</h3>").arg(currentWave);

    if (spawnedEnemies.isEmpty()) {
        displayText += "<p style='color:#888; font-style:italic;'>No enemies have spawned yet</p>";
    } else {
        displayText += "<table style='width:100%; border-collapse:collapse;'>"
                       "<tr style='background-color:#3c3c3c;'>"
                       "<th style='padding:5px; text-align:left; color:#f0f0f0;'>No.</th>"
                       "<th style='padding:5px; text-align:left; color:#f0f0f0;'>Type</th>"
                       "<th style='padding:5px; text-align:right; color:#f0f0f0;'>Health</th>"
                       "</tr>";

        int count = 1;
        for (Enemy* enemy : spawnedEnemies) {
            // Color-code health
            QString healthColor;
            int health = enemy->getHealth();
            if (health > 70) healthColor = "#4CAF50";  // Green
            else if (health > 30) healthColor = "#FFC107";  // Amber
            else healthColor = "#F44336";  // Red

            displayText += QString(
                "<tr style='border-bottom:1px solid #444;'>"
                "<td style='padding:3px;'>%1</td>"
                "<td style='padding:3px;'>%2</td>"
                "<td style='padding:3px; text-align:right; color:%3;'>%4</td>"
                "</tr>")
                .arg(count++)
                .arg(enemy->getType())
                .arg(healthColor)
                .arg(health);
        }
        displayText += "</table>";
    }

    // Remaining enemies section
    displayText += QString(
        "<div style='margin-top:10px; font-size:0.9em; color:#999;'>"
        "Enemies to Spawn: <strong style='color:#f0f0f0;'>%1</strong>"
        "</div></div>")
        .arg(qMax(0, enemiesRemaining - 1));  // Ensure non-negative

    enemyListDisplay->setHtml(displayText);
}

/*!
 * \brief Destructor for the EnemySpawner class.
 * 
 * Cleans up dynamically allocated resources by deleting the spawn timer.
 */
EnemySpawner::~EnemySpawner()
{
    delete spawnTimer;
}

/*!
 * \brief Starts a new enemy wave in the game.
 * 
 * This function initializes a new wave by clearing previous animations,
 * removing any remaining enemies from the scene, and updating the wave number.
 * It scales the number of enemies based on the current wave and updates 
 * the enemy list display. If the player reaches wave 5, a message box 
 * notifies them that they have won the game.
 */
void EnemySpawner::startWave()
{
    // They have reached the final round and have officially won the game
    if (currentWave == 5) {
        QMessageBox::information(qobject_cast<QWidget*>(this), "You Win!", "You won! Feel free to keep playing or restart the game!");
    }

    // Clear any existing animations first
    for (auto it = enemyAnimations.begin(); it != enemyAnimations.end(); ) {
        QVariantAnimation* animation = it.value();
        if (animation) {
            animation->stop();
            delete animation;
        }
        it = enemyAnimations.erase(it);
    }

    currentWave++;

    // Clear any remaining enemies from previous wave
    for (Enemy* enemy : spawnedEnemies) {
        if (enemy) {
            scene->removeItem(enemy); // Directly remove from QGraphicsScene
            delete enemy;
        }
    }
    spawnedEnemies.clear();

    // Reset pause state
    isPaused = false;

    // Scale the number of enemies based on the wave number
    enemiesRemaining = 4 + (currentWave * 3);

    // Update display
    updateEnemyListDisplay();

    // Ensure timer is stopped before starting the next round
    if (spawnTimer->isActive()) {
        spawnTimer->stop();
    }

    // Start spawning an enemy every second
    spawnTimer->start(1000);
}

/*!
 * \brief Stops the current enemy wave and handles wave completion.
 * 
 * This function stops the enemy spawn timer and checks if all enemies have been defeated.
 * If no enemies remain, it displays a "Wave Complete" message in the scene,
 * which is removed after a few seconds. Additionally, it emits the `waveCompleted` signal.
 */
void EnemySpawner::stopWave()
{
    spawnTimer->stop();

    // Checks to see if the wave has been defeated successfully
    if (spawnedEnemies.isEmpty() && enemiesRemaining == 0) {
        QGraphicsTextItem* waveCompleteText = scene->addText("Wave " + QString::number(currentWave) + " Complete!");
        waveCompleteText->setPos(gameMap->getGridWidth() * cellSize / 2 - 50, gameMap->getGridHeight() * cellSize / 2);
        waveCompleteText->setDefaultTextColor(Qt::black);

        // Remove the text after a few seconds
        QTimer::singleShot(3000, [waveCompleteText, this]() {
            scene->removeItem(waveCompleteText);
            delete waveCompleteText;
        });

        // Emit wave completed signal
        emit waveCompleted();
    }
}

/*!
 * \brief Spawns a new enemy and adds it to the game scene.
 * 
 * This function creates a new enemy of a random type (TA, Professor, or Student),
 * places it at the designated start position on the game map, and initializes 
 * its movement along the predefined path. It also updates the enemy list display 
 * and decrements the count of remaining enemies for the current wave.
 * If no enemies remain to be spawned, the function calls `stopWave()` to end the wave.
 */
void EnemySpawner::spawnEnemy()
{
    // Checks to see if there are any remaining enemies to spawn for the round
    if (enemiesRemaining <= 0) {
        stopWave();
        return;
    }

    // Create a new enemy (using the existing Enemy subclasses)
    Enemy* enemy = nullptr;

    // Randomly selects between a TA, Professor, and Student enemy
    int enemyType = QRandomGenerator::global()->bounded(3); 
    switch(enemyType) {
    case 0:
        enemy = new enemyTA();
        break;
    case 1:
        enemy = new enemyProfessor();
        break;
    case 2:
        enemy = new enemyStudent();
        break;
    }

    spawnedEnemies.append(enemy);

    updateEnemyListDisplay();

    // Place at start position - Use getter method instead of direct access
    QPair<int, int> startPos = gameMap->getStartPosition();
    QPointF startPosPoint(startPos.first * cellSize, startPos.second * cellSize);

    scene->addItem(enemy);
    enemy->setPos(startPosPoint);
    enemy->setZValue(2); // Above grid but below towers

    // Initialize movement along the path
    setupEnemyPath(enemy);

    enemiesRemaining--;

    // Connect with enemyDied signal
    connect(enemy, &Enemy::enemyDied, this, [this, enemy]() {
        removeEnemy(enemy);
        collectMoney(enemy);
    });
}

/*!
 * \brief Collects money when an enemy is defeated.
 * 
 * This function retrieves the reward value from the defeated enemy 
 * and emits the `enemyDefeated` signal with the corresponding reward amount.
 * 
 * \param enemy Pointer to the defeated enemy whose reward is collected.
 */
void EnemySpawner::collectMoney(Enemy* enemy) {
    int reward = enemy->getReward();
    emit enemyDefeated(reward);
}

/*!
 * \brief Removes an enemy from the game scene and cleans up related resources.
 * 
 * This function stops and removes any animation associated with the enemy,
 * removes the enemy from the list of spawned enemies, deletes its parent widget 
 * from the scene, and updates the enemy list display. If all enemies have been
 * removed and none remain, the wave is stopped.
 * 
 * \param enemy Pointer to the enemy to be removed.
 */
void EnemySpawner::removeEnemy(Enemy* enemy) {

    // Stop and remove the animation associated with this enemy
    if (enemyAnimations.contains(enemy)) {
        QVariantAnimation* animation = enemyAnimations[enemy];
        animation->stop();
        enemyAnimations.remove(enemy);
        animation->deleteLater();
    }

    // Remove from spawned enemies
    spawnedEnemies.removeOne(enemy);

    // Remove from scene
    scene->removeItem(enemy->parentWidget());
    delete enemy->parentWidget(); // Deletes the proxy widget

    updateEnemyListDisplay();

    // Stops the wave if there are no more enemies spawned on the map
    if (spawnedEnemies.isEmpty() && enemiesRemaining == 0) {
        stopWave();
    }
}

/*!
 * \brief Sets up a path for an enemy to traverse from start to end position.
 * 
 * This function retrieves start and end positions from the game map, performs a 
 * Breadth-First Search to find a valid path, constructs a smooth movement path for the enemy,
 * and creates a QVariantAnimation to animate the enemy's movement.
 * 
 * \param enemy Pointer to the Enemy object whose path is being set up.
 */
void EnemySpawner::setupEnemyPath(Enemy* enemy)
{
    // Get the enemy's start and end positions
    QPair<int, int> startPos = gameMap->getStartPosition();
    QPair<int, int> endPos = gameMap->getEndPosition();

    // BFS to find the path from start to end
    QQueue<QPair<int, int>> queue;
    QMap<QPair<int, int>, QPair<int, int>> cameFrom;
    queue.enqueue(startPos);
    cameFrom[startPos] = startPos;

    // Directions signifying up, down, left, right
    QVector<QPair<int, int>> directions = { {1, 0}, {-1, 0}, {0, 1}, {0, -1} };

    while (!queue.isEmpty()) {
        QPair<int, int> current = queue.dequeue();
        if (current == endPos) break;

        // Looks through the 4 directions to see where the path continues
        for (const auto& dir : directions) {
            QPair<int, int> next = { current.first + dir.first, current.second + dir.second };

            if (!cameFrom.contains(next) && gameMap->getGridValue(next.first, next.second) == 1) {
                queue.enqueue(next);
                cameFrom[next] = current;
            }
        }
    }

    // Construct the path
    QVector<QPointF> path;
    QPair<int, int> current = endPos;

    while (current != startPos) {
        path.prepend(QPointF(current.first * cellSize, current.second * cellSize));
        current = cameFrom[current];
    }

    path.prepend(QPointF(startPos.first * cellSize, startPos.second * cellSize));

    // Warning if the path constructed is not valid
    if (path.size() < 2) {
        qWarning() << "No valid path found!";
        return;
    }

    // Create an animation for enemy movement
    QVariantAnimation* animation = new QVariantAnimation(this);
    animation->setDuration(path.size() * 800/(enemy->getSpeed())); // Adjust speed (500ms per move)
    animation->setEasingCurve(QEasingCurve::Linear);
    animation->setStartValue(0);
    animation->setEndValue(path.size() - 1);
    animation->setKeyValues({});

    // Create smooth interpolation between path points
    for (int i = 0; i < path.size(); ++i) {
        animation->setKeyValueAt(double(i) / (path.size() - 1), path[i]);
    }

    // Store the animation in the enemyAnimations map
    enemyAnimations[enemy] = animation;

    connect(animation, &QVariantAnimation::valueChanged, this, [enemy](const QVariant& value) {
        enemy->setPos(value.toPointF());
    });

    connect(animation, &QVariantAnimation::finished, this, [this, enemy]() {
        emit enemyReachedEnd(enemy->getDamage());

        // Remove the animation from enemyAnimations map
        if (enemyAnimations.contains(enemy)) {
            QVariantAnimation* animation = enemyAnimations[enemy];
            enemyAnimations.remove(enemy);
            animation->deleteLater();
        }
        spawnedEnemies.removeOne(enemy);

        // Schedule deletion of enemy
        enemy->deleteLater();

        QGraphicsProxyWidget* proxy = qobject_cast<QGraphicsProxyWidget*>(enemy->parent());
        if (proxy) {
            scene->removeItem(proxy);
            delete proxy;
        }
        // Delete the enemy
        delete enemy;

        // Check if all enemies are gone
        updateEnemyListDisplay();


        if (spawnedEnemies.isEmpty() && enemiesRemaining == 0) {
            stopWave();
        }
    });

    if (isPaused) {
        animation->start();
        animation->pause();
    } else {
        animation->start();
    }
}

/*!
 * \brief Pauses the current game state.
 * 
 * This function sets the game pause state to true, Stops the enemy spawn timer if it is active,
 * and pauses all currently running enemy movement animations.
 */
void EnemySpawner::pauseGame() {
    isPaused = true;

    // Pause the spawn timer
    if (spawnTimer->isActive()) {
        spawnTimer->stop();
    }

    // Pause all active animations
    for (auto it = enemyAnimations.begin(); it != enemyAnimations.end(); ++it) {
        QVariantAnimation* animation = it.value();
        if (animation && animation->state() == QAbstractAnimation::Running) {
            animation->pause();
        }
    }
}

/*!
 * \brief Resumes the game from a paused state.
 * 
 * This function sets the game pause state to false, restarts the enemy spawn timer 
 * if there are remaining enemies to spawn, and resumes all previously paused enemy movement animations.
 */
void EnemySpawner::resumeGame() {
    isPaused = false;

    // Resume the spawn timer if enemies still need to spawn
    if (enemiesRemaining > 0) {
        spawnTimer->start(1500);
    }

    // Resume all active animations
    for (auto it = enemyAnimations.begin(); it != enemyAnimations.end(); ++it) {
        QVariantAnimation* animation = it.value();
        if (animation && animation->state() == QAbstractAnimation::Paused) {
            animation->resume();
        }
    }
}

/*!
 * \brief Completely resets the current wave and game state.
 * 
 * This function stops the enemy spawn timer, stops and deletes all active enemy movement animations,
 * clears the list of spawned enemies, resets wave-related variables to their initial state, and updates the enemy list display.
 */
void EnemySpawner::resetWave()
{
    // Stop the spawn timer
    spawnTimer->stop();

    //Stop all animations
    for (auto it = enemyAnimations.begin(); it != enemyAnimations.end(); ) {
        QVariantAnimation* animation = it.value();
        if (animation) {
            animation->stop();
            delete animation;
        }
        it = enemyAnimations.erase(it);
    }
    spawnedEnemies.clear();

    // Reset wave-related variables
    currentWave = 0;
    enemiesRemaining = 0;
    isPaused = false;

    // Update the display
    updateEnemyListDisplay();
}
