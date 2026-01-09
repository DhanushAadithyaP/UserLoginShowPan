#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QPixmap>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->label_4->hide();   // PAN hidden at start

    connect(ui->createButton, &QPushButton::clicked,
            this, &MainWindow::signup);

    connect(ui->loginButton, &QPushButton::clicked,
            this, &MainWindow::login);
}

MainWindow::~MainWindow()
{
    delete ui;
}

// SIGNUP FIRST
void MainWindow::signup()
{
    storedUsername = ui->lineEdit->text();
    storedPassword = ui->lineEdit_2->text();

    if (storedUsername.isEmpty() || storedPassword.isEmpty()) {
        QMessageBox::warning(this, "Error",
                             "Username and password cannot be empty");
        return;
    }

    isSignedUp = true;   // ✅ mark signup done

    QMessageBox::information(this, "Success",
                             "Signup successful. Now login.");
}

// LOGIN ONLY AFTER SIGNUP
void MainWindow::login()
{
    if (!isSignedUp) {
        QMessageBox::warning(this, "Error",
                             "Please signup before login");
        return;
    }

    QString user = ui->lineEdit->text();
    QString pass = ui->lineEdit_2->text();

    if (user == storedUsername && pass == storedPassword) {

        QPixmap pan("D:/Dhanush Documents/dhanush aadithya Pan.jpg");

        if (!pan.isNull()) {
            ui->label_4->setPixmap(
                pan.scaled(ui->label_4->size(),
                           Qt::KeepAspectRatio,
                           Qt::SmoothTransformation)
                );
            ui->label_4->show();   // ✅ ONLY here
        }

    } else {
        QMessageBox::warning(this, "Error",
                             "Invalid username or password");
    }
}
