/*!
 * \brief The GameMap class represents the map of the board.
 * 
 * This class manages the game map grid, tower placements on the board, as well as an 
 * enemy path for the game. Grid coordinates are used with (0,0) representing the top left 
 * corner of the board.
 * 
 * \author Kyle Chen
 */

 #include "GameMap.h"
#include <QDebug>
#include <QGraphicsProxyWidget>

/*!
 * \brief Constructor for GameMap
 * 
 * This constructor constructs a GameMap with a specific scene and cell size.
 * 
 * \param scene The QGraphicsScene where the map will be rendered.
 * \param cellSize Size of each grid cell in pixels.
 */
GameMap::GameMap(QGraphicsScene* scene, int cellSize) : scene(scene), cellSize(cellSize)
{
    // Set default start and end positions
    startPosition = qMakePair(0, 6);
    endPosition = qMakePair(19, 6);

    // Setup the default map
    setupDefaultMap();
}

/*!
 * \brief Destructor for the GameMap class.
 * 
 * This destructor is called when the GameMap object is destroyed.
 */
GameMap::~GameMap()
{

}

/*!
 * \brief Sets up the default map grid layout.
 * 
 * This function creates a predefined grid where 0 represents a tower placement spot and 
 * 1 represents the enemy path. The method initializes the mapGrid member with a predefined 
 * 20x15 grid layout. 
 */
void GameMap::setupDefaultMap()
{
    // Define the map with 0 = tower spot, 1 = enemy path
    int initialMapGrid[GRID_HEIGHT][GRID_WIDTH] = {
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0},
        {1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 1, 1},
        {0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0},
        {0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0},
        {0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0},
        {0, 0, 0, 1, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 1, 1, 0, 0, 0, 0},
        {0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0},
        {0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
    };

    // Copy the initial grid to our class member
    for (int y = 0; y < GRID_HEIGHT; y++) {
        for (int x = 0; x < GRID_WIDTH; x++) {
            mapGrid[y][x] = initialMapGrid[y][x];
        }
    }

}

/*!
 * \brief Initializes the visual representation of the game grid.
 * 
 * This function draws grid cells for the entire map, colours enemy path cells dark gray,
 * colours tower placement areas green, draws black grid lines, and marks start and end points of the enemy path.
 */
void GameMap::initializeGrid()
{
    // Draw the grid cells
    for (int y = 0; y < GRID_HEIGHT; y++) {
        for (int x = 0; x < GRID_WIDTH; x++) {
            QGraphicsRectItem* cell = scene->addRect(
                x * cellSize, y * cellSize, cellSize, cellSize);

            // Checks to see if the spot is an enemy path
            if (mapGrid[y][x] == 1) {
                cell->setBrush(QBrush(Qt::darkGray));
            } else {
                // Tower placement area
                cell->setBrush(QBrush(Qt::green));
            }

            // Draw grid lines
            cell->setPen(QPen(Qt::black, 1));
        }
    }

    // Mark start and end points
    markStartAndEndPoints();
}

/*!
 * \brief Marks the start and end points on the game grid.
 * 
 * This function visually highlights start point in blue and end point in red.
 */
void GameMap::markStartAndEndPoints()
{
    // Mark start position
    QGraphicsRectItem* startCell = scene->addRect(
        startPosition.first * cellSize,
        startPosition.second * cellSize,
        cellSize, cellSize);
    startCell->setBrush(QBrush(Qt::blue));
    startCell->setZValue(1); // Draw above the grid

    // Mark end position
    QGraphicsRectItem* endCell = scene->addRect(
        endPosition.first * cellSize,
        endPosition.second * cellSize,
        cellSize, cellSize);
    endCell->setBrush(QBrush(Qt::red));
    endCell->setZValue(1); // Draw above the grid
}

/*!
 * \brief Checks if a given position is valid for tower placement.
 * 
 * This function checks if a given position is valid for tower placement. A valid tower position must
 * be within the grid bounds and not be on the enemy path.
 * 
 * \param x X-coordinate of the potential tower position.
 * \param y Y-coordinate of the potential tower position
 */
bool GameMap::isValidTowerPosition(int x, int y)
{
    // Check if within grid bounds
    if (x < 0 || x >= GRID_WIDTH || y < 0 || y >= GRID_HEIGHT)
        return false;

    // Check if position is not on the enemy track
    if (mapGrid[y][x] == 0) {
        mapGrid[y][x] = 2;
        return true;
    }
    else return false;
}

/*!
 * \brief Retrieves the grid value at a specific position.
 * 
 * This function returns what type of region the coordinates belong to.
 * 
 * \param x X-coordinate of the grid position.
 * \param y Y-coordinate of the grid position.
 * \return int The state of the grid position (0 for tower, 1 for enemy path, -1 for out of bounds).
 */
int GameMap::getGridValue(int x, int y) const
{
    // Check if within grid bounds
    if (x < 0 || x >= GRID_WIDTH || y < 0 || y >= GRID_HEIGHT)
        return -1;

    return mapGrid[y][x];
}
