/*!
 * \brief This class is responsible for spawning enemies into the game.
 *
 * This class implements the functions required to spawn enemies into the map, as well as 
 * remove them from the map
 * 
 * \author Kyle Chen
 */

#ifndef ENEMYSPAWNER_H
#define ENEMYSPAWNER_H

#include <QObject>
#include <QTimer>
#include <QGraphicsScene>
#include "GameMap.h"
#include "enemy.h"
#include <QPropertyAnimation>
#include <QSequentialAnimationGroup>
#include <QPoint>
#include <QVector>
#include <QMessageBox>

class EnemySpawner : public QObject {
    Q_OBJECT
signals:
    void enemyReachedEnd(int damage);
    void waveCompleted();
    void enemyDefeated(int reward);

public:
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
    EnemySpawner(QGraphicsScene* scene, GameMap* gameMap, int cellSize);

    /*!
     * \brief Destructor for the EnemySpawner class.
     * 
     * Cleans up dynamically allocated resources by deleting the spawn timer.
     */
    ~EnemySpawner();

    /*!
     * \brief Completely resets the current wave and game state.
     * 
     * This function stops the enemy spawn timer, stops and deletes all active enemy movement animations,
     * clears the list of spawned enemies, resets wave-related variables to their initial state, and updates the enemy list display.
     */
    void resetWave();

    /*!
     * \brief Starts a new enemy wave in the game.
     * 
     * This function initializes a new wave by clearing previous animations,
     * removing any remaining enemies from the scene, and updating the wave number.
     * It scales the number of enemies based on the current wave and updates 
     * the enemy list display. If the player reaches wave 5, a message box 
     * notifies them that they have won the game.
     */
    void startWave();

    /*!
     * \brief Stops the current enemy wave and handles wave completion.
     * 
     * This function stops the enemy spawn timer and checks if all enemies have been defeated.
     * If no enemies remain, it displays a "Wave Complete" message in the scene,
     * which is removed after a few seconds. Additionally, it emits the `waveCompleted` signal.
     */
    void stopWave();

    /*!
     * \brief Pauses the current game state.
     * 
     * This function sets the game pause state to true, Stops the enemy spawn timer if it is active,
     * and pauses all currently running enemy movement animations.
     */
    void pauseGame();

    /*!
     * \brief Resumes the game from a paused state.
     * 
     * This function sets the game pause state to false, restarts the enemy spawn timer 
     * if there are remaining enemies to spawn, and resumes all previously paused enemy movement animations.
     */
    void resumeGame();

    /*!
     * \brief Collects money when an enemy is defeated.
     * 
     * This function retrieves the reward value from the defeated enemy 
     * and emits the `enemyDefeated` signal with the corresponding reward amount.
     * 
     * \param enemy Pointer to the defeated enemy whose reward is collected.
     */
    void collectMoney(Enemy* enemy);

    const QList<Enemy*>& getSpawnedEnemies() const { return spawnedEnemies; }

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
    void removeEnemy(Enemy* enemy);

private slots:
    void spawnEnemy();

private:
    QGraphicsScene* scene;
    GameMap* gameMap;
    QTimer* spawnTimer;
    int currentWave;
    int enemiesRemaining;
    int cellSize;
    QList<Enemy*> spawnedEnemies;
    QGraphicsTextItem* enemyListDisplay;
    void updateEnemyListDisplay();
    void setupEnemyPath(Enemy* enemy);
    bool isPaused;
    QMap<Enemy*, QVariantAnimation*> enemyAnimations;
};

#endif // ENEMYSPAWNER_H
