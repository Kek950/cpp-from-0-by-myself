#include <QtWidgets/QApplication>
#include <QPushButton>
#include <QLabel>
#include <QFile>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QString>
#include "core.h"
#include <QStyle>
#include <vector>
#include <QDebug>
#include <QDir>
#include <QHBoxLayout>

void loadStyleSheet(QApplication &app, const QString &resourcePath) {
    QFile file(resourcePath);
    if (file.open(QFile::ReadOnly)) {
        QString styleSheet = QLatin1String(file.readAll());
        app.setStyleSheet(styleSheet);
        qDebug() << "Loaded stylesheet from resources:" << resourcePath;
    } else {
        qDebug() << "Failed to load stylesheet from resources:" << resourcePath;
    }
}

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    loadStyleSheet(app, ":/styles/light.qss");

    QWidget window;
    window.setWindowTitle("Tic-Tac-Toe AI");
    window.resize(400, 450);

    QVBoxLayout *mainLayout = new QVBoxLayout(&window);

    QLabel *statusLabel = new QLabel("Your turn (X)");
    statusLabel->setAlignment(Qt::AlignCenter);
    

    QGridLayout *grid = new QGridLayout();
    grid->setSpacing(5);
    grid->setContentsMargins(0, 0, 0, 0);

    Board board;
    QPushButton *buttons[3][3];
    bool isPlayerTurn = true; 

    auto renderBoard = [&]() {
        for (int row = 0; row < 3; ++row) {
            for (int col = 0; col < 3; ++col) {
                char cell = board.getCell(row, col);
                buttons[row][col]->setText(cell == '\0' ? "" : QString(cell));
                buttons[row][col]->setEnabled(cell == '\0');
                buttons[row][col]->setProperty("winningCell", false);
                buttons[row][col]->style()->unpolish(buttons[row][col]);
                buttons[row][col]->style()->polish(buttons[row][col]);
            }
        }
    };
    
    auto updateStatus = [&]() {
        char winner = board.checkWinner();
        if (winner != '\0') {
            statusLabel->setText(QString("Winner: %1").arg(winner));
            std::vector<std::pair<int, int>> winningLine = board.getWinningCells();
            for (const auto& cell : winningLine) {
                buttons[cell.first][cell.second]->setProperty("winningCell", true);
                buttons[cell.first][cell.second]->style()->unpolish(buttons[cell.first][cell.second]);
                buttons[cell.first][cell.second]->style()->polish(buttons[cell.first][cell.second]);
            }
            for (int r = 0; r < 3; ++r)
                for (int c = 0; c < 3; ++c)
                    buttons[r][c]->setEnabled(false);
        } else if (!board.isMovesLeft()) {
            statusLabel->setText("It's a draw!");
            for (int r = 0; r < 3; ++r)
                for (int c = 0; c < 3; ++c)
                    buttons[r][c]->setEnabled(false);
        } else {
            if (isPlayerTurn) {
                statusLabel->setText("Your turn (X)");
            } else {
                statusLabel->setText("AI's turn (O)");
            }
        }
    };
    
    auto aiMove = [&]() {
        if (board.isMovesLeft() && board.checkWinner() == '\0') {
            std::pair<int, int> ai_best_move = board.findBestMove();
            board.makeMove(ai_best_move.first, ai_best_move.second, 'O');
            renderBoard();
            isPlayerTurn = true;
            updateStatus();
        }
    };

    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 3; ++col) {
            QPushButton *button = new QPushButton();
            button->setMaximumSize(300, 300);
            button->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding); 

            buttons[row][col] = button;

            QObject::connect(button, &QPushButton::clicked, [&, row, col]() {
                if (board.getCell(row, col) == '\0') {
                    board.makeMove(row, col, 'X');
                    renderBoard();
                    updateStatus();
                    aiMove();
                }
            });

            grid->addWidget(button, row, col);
        }
    }

    QHBoxLayout *controlLayout = new QHBoxLayout();

    QPushButton *restartButton = new QPushButton("Restart");
    restartButton->setObjectName("controlButtons");
    QObject::connect(restartButton, &QPushButton::clicked, [&]() {
        board.reset();
        renderBoard();
        isPlayerTurn = true; 
        updateStatus();
    });

    QPushButton *toggleButton = new QPushButton("Toggle Night Mode");
    toggleButton->setObjectName("controlButtons");
    bool isNightMode = false;
    QObject::connect(toggleButton, &QPushButton::clicked, [&]() mutable {
        isNightMode = !isNightMode;
        if (isNightMode) {
            loadStyleSheet(app, ":/styles/dark.qss");
        } else {
            loadStyleSheet(app, ":/styles/light.qss");
        }
    });


    QHBoxLayout *startLayout = new QHBoxLayout();
    QPushButton *playerStartsButton = new QPushButton("You First");
    QPushButton *aiStartsButton = new QPushButton("AI First");
    playerStartsButton->setObjectName("controlButtons");
    aiStartsButton->setObjectName("controlButtons");

    QObject::connect(playerStartsButton, &QPushButton::clicked, [&]() {
        board.reset();
        renderBoard();
        isPlayerTurn = true;
        updateStatus();
    });

    QObject::connect(aiStartsButton, &QPushButton::clicked, [&]() {
        board.reset();
        renderBoard();
        isPlayerTurn = false;
        aiMove(); 
    });

    startLayout->addWidget(playerStartsButton);
    startLayout->addWidget(aiStartsButton);

    controlLayout->addWidget(restartButton);
    controlLayout->addWidget(toggleButton);

    mainLayout->addWidget(statusLabel, 0, Qt::AlignCenter);
    mainLayout->addLayout(grid);
    mainLayout->addLayout(startLayout);
    mainLayout->addLayout(controlLayout);
    
    window.show();

    return app.exec();
}