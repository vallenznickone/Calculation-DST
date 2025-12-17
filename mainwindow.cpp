#include "mainwindow.h"
#include <QMessageBox> // Required for the popup message box

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    // 1. Setup the Central Widget
    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    setWindowTitle("Physics Calculator: S-D-T");
    resize(400, 350); // Slightly taller to fit the new button

    // 2. Initialize UI Elements
    calculationType = new QComboBox();
    calculationType->addItem("Calculate Distance (d = s * t)");
    calculationType->addItem("Calculate Speed (s = d / t)");
    calculationType->addItem("Calculate Time (t = d / s)");

    label1 = new QLabel("Speed (m/s):");
    input1 = new QLineEdit();

    label2 = new QLabel("Time (s):");
    input2 = new QLineEdit();

    calcButton = new QPushButton("Calculate");

    // Initialize the new Pseudocode button
    pseudoCodeButton = new QPushButton("Show Pseudocode");
    pseudoCodeButton->setStyleSheet("background-color: #e1e1e1; color: black;"); // Optional styling

    resultLabel = new QLabel("Result will appear here");
    resultLabel->setStyleSheet("font-weight: bold; font-size: 14px; color: blue;");

    // 3. Setup Layout
    mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->addWidget(new QLabel("Select Calculation Type:"));
    mainLayout->addWidget(calculationType);
    mainLayout->addSpacing(10);
    mainLayout->addWidget(label1);
    mainLayout->addWidget(input1);
    mainLayout->addWidget(label2);
    mainLayout->addWidget(input2);
    mainLayout->addSpacing(20);
    mainLayout->addWidget(calcButton);
    mainLayout->addWidget(pseudoCodeButton); // Add the new button to layout
    mainLayout->addWidget(resultLabel);
    mainLayout->addStretch(); // Push everything to the top

    // 4. Connect Signals and Slots
    connect(calcButton, &QPushButton::clicked, this, &MainWindow::handleCalculation);

    // Connect the new button to the showPseudoCode function
    connect(pseudoCodeButton, &QPushButton::clicked, this, &MainWindow::showPseudoCode);

    connect(calculationType, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::updateInputLabels);

    // Initialize labels for the default selection
    updateInputLabels();
}

MainWindow::~MainWindow()
{
}

void MainWindow::updateInputLabels()
{
    // Clear inputs when switching modes to avoid confusion
    input1->clear();
    input2->clear();
    resultLabel->setText("Result will appear here");

    int index = calculationType->currentIndex();

    if (index == 0) {
        // Calculate Distance
        label1->setText("Enter Speed (km/h or m/s):");
        label2->setText("Enter Time (hours or seconds):");
    }
    else if (index == 1) {
        // Calculate Speed
        label1->setText("Enter Distance (km or meters):");
        label2->setText("Enter Time (hours or seconds):");
    }
    else if (index == 2) {
        // Calculate Time
        label1->setText("Enter Distance (km or meters):");
        label2->setText("Enter Speed (km/h or m/s):");
    }
}

void MainWindow::handleCalculation()
{
    bool ok1, ok2;
    double val1 = input1->text().toDouble(&ok1);
    double val2 = input2->text().toDouble(&ok2);

    // Validation
    if (!ok1 || !ok2) {
        QMessageBox::warning(this, "Input Error", "Please enter valid numbers in both fields.");
        return;
    }

    double result = 0.0;
    QString unit = "";
    int index = calculationType->currentIndex();

    // Logic based on formulas
    if (index == 0) {
        // Distance = Speed * Time
        result = val1 * val2;
        unit = "units";
    }
    else if (index == 1) {
        // Speed = Distance / Time
        if (val2 == 0) {
            QMessageBox::warning(this, "Math Error", "Time cannot be zero.");
            return;
        }
        result = val1 / val2;
        unit = "units/time";
    }
    else if (index == 2) {
        // Time = Distance / Speed
        if (val2 == 0) {
            QMessageBox::warning(this, "Math Error", "Speed cannot be zero.");
            return;
        }
        result = val1 / val2;
        unit = "time units";
    }

    resultLabel->setText("Result: " + QString::number(result) + " " + unit);
}

void MainWindow::showPseudoCode()
{
    QString codeText = "";
    int index = calculationType->currentIndex();

    if (index == 0) { // Distance Pseudocode
        codeText = "ALGORITHM CalculateDistance\n"
                   "  INPUT speed\n"
                   "  INPUT time\n"
                   "  SET distance = speed * time\n"
                   "  OUTPUT distance\n"
                   "END ALGORITHM";
    }
    else if (index == 1) { // Speed Pseudocode
        codeText = "ALGORITHM CalculateSpeed\n"
                   "  INPUT distance\n"
                   "  INPUT time\n"
                   "  IF time IS 0 THEN\n"
                   "    OUTPUT 'Error: Time cannot be zero'\n"
                   "  ELSE\n"
                   "    SET speed = distance / time\n"
                   "    OUTPUT speed\n"
                   "  END IF\n"
                   "END ALGORITHM";
    }
    else if (index == 2) { // Time Pseudocode
        codeText = "ALGORITHM CalculateTime\n"
                   "  INPUT distance\n"
                   "  INPUT speed\n"
                   "  IF speed IS 0 THEN\n"
                   "    OUTPUT 'Error: Speed cannot be zero'\n"
                   "  ELSE\n"
                   "    SET time = distance / speed\n"
                   "    OUTPUT time\n"
                   "  END IF\n"
                   "END ALGORITHM";
    }

    // Show the Message Box
    QMessageBox::information(this, "Pseudocode Logic", codeText);
}
