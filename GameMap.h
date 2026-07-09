/*!
 * \brief The GameMap class represents the map of the board.
 * 
 * This class manages the game map grid, tower placements on the board, as well as an 
 * enemy path for the game. Grid coordinates are used with (0,0) representing the top left 
 * corner of the board.
 * 
 * \author Kyle Chen
 */

#ifndef GAMEMAP_H
#define GAMEMAP_H

#include <QGraphicsScene>
#include <QGraphicsRectItem>
#include <QVector>
#include <QPair>
#include <QPoint>
#include <QVector>
#include <QTimer>
#include "enemy.h"


class GameMap : public QObject
{
    Q_OBJECT

public:
    // Grid dimensions
    static const int GRID_WIDTH = 20;
    static const int GRID_HEIGHT = 15;

    /*!
     * \brief Constructor for GameMap
     * 
     * This constructor constructs a GameMap with a specific scene and cell size.
     * 
     * \param scene The QGraphicsScene where the map will be rendered.
     * \param cellSize Size of each grid cell in pixels.
     */
    GameMap(QGraphicsScene* scene, int cellSize);

    /*!
     * \brief Destructor for the GameMap class.
     * 
     * This destructor is called when the GameMap object is destroyed.
     */
    ~GameMap();

    /*!
     * \brief Initializes the visual representation of the game grid.
     * 
     * This function draws grid cells for the entire map, colours enemy path cells dark gray,
     * colours tower placement areas green, draws black grid lines, and marks start and end points of the enemy path.
     */
    void initializeGrid();

    /*!
     * \brief Checks if a given position is valid for tower placement.
     * 
     * This function checks if a given position is valid for tower placement. A valid tower position must
     * be within the grid bounds and not be on the enemy path.
     * 
     * \param x X-coordinate of the potential tower position.
     * \param y Y-coordinate of the potential tower position
     */
    bool isValidTowerPosition(int x, int y);

    // Get cell size
    int getCellSize() const { return cellSize; }

    /*!
     * \brief Retrieves the grid value at a specific position.
     * 
     * This function returns what type of region the coordinates belong to.
     * 
     * \param x X-coordinate of the grid position.
     * \param y Y-coordinate of the grid position.
     * \return int The state of the grid position (0 for tower, 1 for enemy path, -1 for out of bounds).
     */
    int getGridValue(int x, int y) const;

    /*!
     * \brief Marks the start and end points on the game grid.
     * 
     * This function visually highlights start point in blue and end point in red.
     */
    void markStartAndEndPoints();

    void definePath();
    QPoint getPathStartPosition() const;
    QPoint getPathEndPosition() const;
    QPair<int, int> getStartPosition() const { return startPosition; }
    QPair<int, int> getEndPosition() const { return endPosition; }
    void startEnemyMovement(Enemy* enemy);
    int getGridWidth() const { return GRID_WIDTH; }
    int getGridHeight() const { return GRID_HEIGHT; }

signals:
    void enemyReachedEnd(Enemy* enemy);

private:
    QGraphicsScene* scene;
    int cellSize;

    // Game map grid
    // 0 = Tower placement area, 1 = Enemy track/path
    int mapGrid[GRID_HEIGHT][GRID_WIDTH];

    // Start and end positions
    QPair<int, int> startPosition;
    QPair<int, int> endPosition;


    /*!
     * \brief Sets up the default map grid layout.
     * 
     * This function creates a predefined grid where 0 represents a tower placement spot and 
     * 1 represents the enemy path. The method initializes the mapGrid member with a predefined 
     * 20x15 grid layout. 
     */
    void setupDefaultMap();

    QVector<QPoint> pathPoints;
    QMap<Enemy*, int> enemyPathIndices;
    QTimer* movementTimer;

    void moveEnemies();
};

#endif // GAMEMAP_H
