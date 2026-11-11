
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "issuebook.h"
#include "managebooks.h"
#include "waitinglist.h"
#include "librarydata.h"
#include "recommendation.h"
#include "return.h"
#include "history.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ManageBooks *manage = new ManageBooks();

    connect(ui->managebtn, &QPushButton::clicked, this, [=]() {
        manage->show();
    });

    connect(manage, &ManageBooks::booksChanged,
            this, &MainWindow::refreshDashboard);

    Recommendation *recForm = new Recommendation();

    connect(ui->recommendbtn, &QPushButton::clicked, this, [=]() {
        recForm->show();
    });

    // Waiting List
    WaitingList *waitForm = new WaitingList();

    connect(ui->waitinglistbtn, &QPushButton::clicked, this, [=]() {
        waitForm->show();
    });

    // Return Book
    connect(ui->returnbtn, &QPushButton::clicked, this, [this, waitForm]()
            {
                ReturnBook obj(this);

                connect(&obj, &ReturnBook::bookReturned,
                        waitForm, &WaitingList::processReturnedBook);

                obj.exec();

                refreshDashboard();
            });

    // Issue Book
    issuebtn *issueForm = new issuebtn();

    connect(ui->issuebtn, &QPushButton::clicked, this, [=]() {
        issueForm->show();
    });

    connect(issueForm, &issuebtn::recordAdded,
            this, &MainWindow::refreshDashboard);

    // History
    History *historyForm = new History();

    connect(ui->historybtn, &QPushButton::clicked, this, [=]() {
        historyForm->show();
    });

    refreshDashboard();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::refreshDashboard()
{
    ui->totalbooklbl->setText(QString::number(countTotalBooks()));
    ui->availablelbl->setText(QString::number(countAvailableBooks()));
    ui->popularlbl->setText(QString::number(countPopularBooks()));
    ui->overduelbl->setText(QString::number(countOverdueBooks()));
    ui->issuelbl->setText(QString::number(countIssuedBooks()));
    ui->returnlbl->setText(QString::number(countReturnedBooks()));
}
