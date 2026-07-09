/*!
 * \brief Entry point for the Tower Defense game.
 * 
 * This file initializes the Qt application and launches the main window.
 * 
 * \author Kyle Chen
 */

#include "mainwindow.h"
#include <QApplication>

/*!
 * \brief The main entry point of the application.
 * 
 * Initializes a QApplication instance and creates the MainWindow object, 
 * displaying it to the user. The event loop starts with `a.exec()`.
 * 
 * \param argc The number of command-line arguments.
 * \param argv The array of command-line arguments.
 * \return The exit status of the application.
 */
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return a.exec();
}
