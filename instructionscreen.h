/*!
 * \brief Displays the instruction screen for the game.
 * 
 * The InstructionScreen class displays an instruction screen explaining
 * the game's mechanics, objectives, and UI components. It also provides 
 * a return button to navigate back to the main menu.
 * 
 * \author Andy Hwang
 */

 #ifndef INSTRUCTIONSCREEN_H
#define INSTRUCTIONSCREEN_H

#include <QGraphicsScene>
#include <QPushButton>

class InstructionScreen : public QGraphicsScene {
    Q_OBJECT

public:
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
    explicit InstructionScreen(QObject *parent = nullptr);

    /*!
     * \brief Destructor for the instructionScreen class.
     * 
     * This destructor is called when the instructionScreen object is destroyed.
     */
    ~InstructionScreen();

signals:
    void mainMenuSignal();
};

#endif // INSTRUCTIONSCREEN_H
