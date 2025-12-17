#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QComboBox>
#include <QVBoxLayout>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // Slot to handle the calculation when the button is clicked
    void handleCalculation();
    // Slot to update input labels when the dropdown selection changes
    void updateInputLabels();
    // Slot to show pseudocode in a message box
    void showPseudoCode();

private:
    // --- UI Elements ---
    QWidget *centralWidget;      // The main container
    QVBoxLayout *mainLayout;     // The layout to stack items vertically

    QComboBox *calculationType;  // Dropdown to choose what to solve for

    QLabel *label1;              // Label for first input
    QLineEdit *input1;           // First input box

    QLabel *label2;              // Label for second input
    QLineEdit *input2;           // Second input box

    QPushButton *calcButton;     // The button to trigger math
    QPushButton *pseudoCodeButton; // The new button for pseudocode
    QLabel *resultLabel;         // Where we show the answer
};

#endif // MAINWINDOW_H
