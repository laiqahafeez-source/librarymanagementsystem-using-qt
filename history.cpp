#include "history.h"
#include "ui_history.h"
#include "librarydata.h"

#include <QTableWidgetItem>
#include <QHeaderView>
#include <QMessageBox>
#include <QPushButton>
#include <QLineEdit>
#include <QAbstractItemView>


// CONSTRUCTOR

History::History(QWidget *parent)
    : QWidget(parent),
    ui(new Ui::History),
    currentFilter("All")
{
    ui->setupUi(this);

    // TABLE SETTINGS

    ui->historyTable->setColumnCount(3);

    ui->historyTable->setHorizontalHeaderLabels(
        {"Student Name", "Book Name", "Action"}
        );

    ui->historyTable->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
        );

    ui->historyTable->verticalHeader()->setVisible(false);

    ui->historyTable->setEditTriggers(
        QAbstractItemView::NoEditTriggers
        );

    // BUTTON CONNECTIONS

    connect(ui->pushButton, &QPushButton::clicked,
            this, &History::showAllRecords);

    connect(ui->pushButton_2, &QPushButton::clicked,
            this, &History::showIssuedRecords);

    connect(ui->pushButton_3, &QPushButton::clicked,
            this, &History::showReturnedRecords);


    // SEARCH CONNECTION

    connect(ui->searchInput, &QLineEdit::textChanged,
            this, &History::searchRecords);
}


// DESTRUCTOR

History::~History()
{
    delete ui;
}


// FORM KHULTE HI TABLE BHARO

void History::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);
    displayRecords(currentFilter, ui->searchInput->text());
}


// DISPLAY RECORDS

void History::displayRecords(QString filter, QString search)
{
    ui->historyTable->setRowCount(0);

    for (int i = historyTop; i >= 0; i--)
    {
        bool filterMatch = (filter == "All" ||
                            historyLog[i].action == filter);

        bool searchMatch =
            historyLog[i].studentName.contains(search, Qt::CaseInsensitive) ||
            historyLog[i].bookName.contains(search, Qt::CaseInsensitive);

        if (filterMatch && searchMatch)
        {
            int row = ui->historyTable->rowCount();

            ui->historyTable->insertRow(row);

            ui->historyTable->setItem(
                row, 0, new QTableWidgetItem(historyLog[i].studentName));
            ui->historyTable->setItem(
                row, 1, new QTableWidgetItem(historyLog[i].bookName));
            ui->historyTable->setItem(
                row, 2, new QTableWidgetItem(historyLog[i].action));
        }
    }
}


// ALL RECORDS

void History::showAllRecords()
{
    currentFilter = "All";
    displayRecords(currentFilter, ui->searchInput->text());
}


// ISSUED RECORDS

void History::showIssuedRecords()
{
    currentFilter = "Issued";
    displayRecords(currentFilter, ui->searchInput->text());
}


// RETURNED RECORDS

void History::showReturnedRecords()
{
    currentFilter = "Returned";
    displayRecords(currentFilter, ui->searchInput->text());
}


// SEARCH RECORDS

void History::searchRecords()
{
    displayRecords(currentFilter, ui->searchInput->text());
}



