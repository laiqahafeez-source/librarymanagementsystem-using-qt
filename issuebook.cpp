#include "issuebook.h"
#include "ui_issuebook.h"
#include "librarydata.h"
#include <QMessageBox>

issuebtn::issuebtn(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::issuebtn)
{
    ui->setupUi(this);

    connect(ui->issuebtn_2, &QPushButton::clicked,
            this, &issuebtn::issueBook);
}

issuebtn::~issuebtn()
{
    delete ui;
}

void issuebtn::issueBook()
{
    bool okStudent, okBook;
    int studentID = ui->studentidline->text().toInt(&okStudent);
    int bookID = ui->bookidline->text().toInt(&okBook);
    QString studentName = ui->stdnameline->text().trimmed();
    QString bookName = ui->booknameline->text().trimmed();

    // 1. Khali fields check
    if (studentName.isEmpty() || bookName.isEmpty() ||
        ui->studentidline->text().isEmpty() || ui->bookidline->text().isEmpty())
    {
        QMessageBox::warning(this, "Error", "Please enter all information.");
        return;
    }

    // 2. ID numbers check
    if (!okStudent || !okBook || studentID <= 0 || bookID <= 0)
    {
        QMessageBox::warning(this, "Error",
                             "Student ID and Book ID must be numbers.");
        return;
    }

    // 3. Stack full check
    if (top == MAX_ISSUES - 1)
    {
        QMessageBox::warning(this, "Error", "Stack is full.");
        return;
    }

    // 4. Book linked list mein dhoondo
    Book *found = nullptr;
    for (Book *p = head; p != nullptr; p = p->next)
    {
        if (p->id == bookID)
        {
            found = p;
            break;
        }
    }

    if (found == nullptr)
    {
        QMessageBox::warning(this, "Error",
                             "Is ID ki koi book nahi mili.");
        return;
    }

    // 5. Abhi is book ki kitni copies bahar hain
    int currentlyIssued = 0;
    for (int i = 0; i <= top; i++)
    {
        if (issueStack[i].bookID == bookID && !issueStack[i].returned)
            currentlyIssued++;
    }

    int available = found->quantity - currentlyIssued;

    // 6. Copies khatam hain to issue nahi hogi
    if (available <= 0)
    {
        QMessageBox::warning(this, "Not Available",
                             "Is book ki saari copies issue ho chuki hain.\n"
                             "Student ko Waiting List mein add karein.");
        return;     // na issue hogi, na history mein "Issued" add hoga
    }

    // 7. Ab issue karo
    top++;
    issueStack[top].studentID = studentID;
    issueStack[top].studentName = studentName;
    issueStack[top].bookID = bookID;
    issueStack[top].bookName = found->name;     // sahi naam library data se
    issueStack[top].issueDate = QDate::currentDate();
    issueStack[top].dueDate = QDate::currentDate().addDays(14);
    issueStack[top].returned = false;

    addHistory(studentName, found->name, "Issued");

    // popular count badhao
    found->timesIssued++;

    QMessageBox::information(this, "Success",
                             "Book issue record added successfully.");

    ui->studentidline->clear();
    ui->stdnameline->clear();
    ui->bookidline->clear();
    ui->booknameline->clear();

    emit recordAdded();   // dashboard ko batao
}