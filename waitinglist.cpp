#include "waitinglist.h"
#include "ui_waitinglist.h"
#include "librarydata.h"

#include <QMessageBox>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QPushButton>
#include <QAbstractItemView>

WaitingList::WaitingList(QWidget *parent)
    : QWidget(parent),
    ui(new Ui::waitinglist)
{
    ui->setupUi(this);

    front = 0;
    rear = -1;
    total = 0;

    ui->waitingTable->setColumnCount(4);
    ui->waitingTable->setHorizontalHeaderLabels(
        {"Position", "Student ID", "Student Name", "Book Name"}
        );

    ui->waitingTable->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
        );

    ui->waitingTable->verticalHeader()->setVisible(false);
    ui->waitingTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

    connect(ui->addButton, &QPushButton::clicked,
            this, &WaitingList::addToQueue);

    connect(ui->removeButton, &QPushButton::clicked,
            this, &WaitingList::removeFromQueue);
}

bool WaitingList::isEmpty()
{
    return total == 0;
}

bool WaitingList::isFull()
{
    return total == 100;
}

void WaitingList::enqueue(int id, QString name, int bookID, QString book)
{
    rear = (rear + 1) % 100;

    queue[rear].id = id;
    queue[rear].name = name;
    queue[rear].bookID = bookID;
    queue[rear].book = book;

    total++;
}

void WaitingList::addToQueue()
{
    bool ok;
    int id = ui->studentidinput->text().toInt(&ok);

    QString name = ui->studentnameinput->text().trimmed();
    QString book = ui->bookinput->text().trimmed();

    if (ui->studentidinput->text().trimmed().isEmpty() ||
        name.isEmpty() || book.isEmpty())
    {
        QMessageBox::warning(this, "Warning",
                             "Enter Student ID, Name and Book Name!");
        return;
    }

    if (!ok || id <= 0)
    {
        QMessageBox::warning(this, "Warning",
                             "Enter a valid Student ID!");
        return;
    }

    if (isFull())
    {
        QMessageBox::warning(this, "Warning",
                             "Waiting List is Full!");
        return;
    }

    Book *temp = head;

    while (temp != nullptr)
    {
        if (temp->name.compare(book, Qt::CaseInsensitive) == 0)
        {
            int currentlyIssued = 0;

            for (int i = 0; i <= top; i++)
            {
                if (issueStack[i].bookID == temp->id &&
                    !issueStack[i].returned)
                {
                    currentlyIssued++;
                }
            }

            int available = temp->quantity - currentlyIssued;

            if (available > 0)
            {
                QMessageBox::information(
                    this, "Book Available",
                    "This book is available. Please issue it directly!"
                    );
                return;
            }

            enqueue(id, name, temp->id, temp->name);
            displayQueue();

            ui->studentidinput->clear();
            ui->studentnameinput->clear();
            ui->bookinput->clear();

            QMessageBox::information(
                this, "Success",
                "Student Added to Waiting List!"
                );

            return;
        }

        temp = temp->next;
    }

    QMessageBox::warning(this, "Not Found",
                         "Book does not exist in Library!");
}

void WaitingList::removeFromQueue()
{
    if (isEmpty())
    {
        QMessageBox::warning(this, "Warning",
                             "Waiting List is Empty!");
        return;
    }

    QString name = queue[front].name;

    front = (front + 1) % 100;
    total--;

    if (total == 0)
    {
        front = 0;
        rear = -1;
    }

    displayQueue();

    QMessageBox::information(
        this, "Removed",
        name + " removed from Waiting List!"
        );
}

void WaitingList::processReturnedBook(int bookID)
{
    if (isEmpty())
        return;

    int matchPosition = -1;

    // Queue mein is Book ID ka pehla waiting student find karo
    for (int i = 0; i < total; i++)
    {
        int index = (front + i) % 100;

        if (queue[index].bookID == bookID)
        {
            matchPosition = i;
            break;
        }
    }

    if (matchPosition == -1)
        return;

    if (top == MAX_ISSUES - 1)
    {
        QMessageBox::warning(
            this, "Stack Full",
            "Book returned, but automatic issue is not possible because Issue Stack is full. Student remains in Waiting List."
            );
        return;
    }

    int index = (front + matchPosition) % 100;

    // Book ka record find karo
    Book *temp = head;

    while (temp != nullptr && temp->id != bookID)
        temp = temp->next;

    if (temp == nullptr)
        return;

    // Waiting student ki information
    int studentID = queue[index].id;
    QString studentName = queue[index].name;
    QString bookName = temp->name;

    // Automatically book issue karo
    top++;

    issueStack[top].studentID = studentID;
    issueStack[top].studentName = studentName;
    issueStack[top].bookID = bookID;
    issueStack[top].bookName = bookName;
    issueStack[top].issueDate = QDate::currentDate();
    issueStack[top].dueDate = QDate::currentDate().addDays(14);
    issueStack[top].returned = false;

    temp->timesIssued++;

    addHistory(studentName, bookName, "Issued");

    // Matching student ko queue se remove karo
    // Baqi students ka FIFO order maintain rahega
    for (int i = matchPosition; i < total - 1; i++)
    {
        int current = (front + i) % 100;
        int next = (front + i + 1) % 100;

        queue[current] = queue[next];
    }

    rear = (rear - 1 + 100) % 100;
    total--;

    if (total == 0)
    {
        front = 0;
        rear = -1;
    }

    displayQueue();

    QMessageBox::information(
        this, "Automatic Issue",
        studentName + " has been automatically issued " +
            bookName + "!\nDue Date: " +
            QDate::currentDate().addDays(14).toString("dd-MM-yyyy")
        );
}

void WaitingList::displayQueue()
{
    ui->waitingTable->setRowCount(total);

    for (int i = 0; i < total; i++)
    {
        int index = (front + i) % 100;

        ui->waitingTable->setItem(
            i, 0,
            new QTableWidgetItem(QString::number(i + 1))
            );

        ui->waitingTable->setItem(
            i, 1,
            new QTableWidgetItem(QString::number(queue[index].id))
            );

        ui->waitingTable->setItem(
            i, 2,
            new QTableWidgetItem(queue[index].name)
            );

        ui->waitingTable->setItem(
            i, 3,
            new QTableWidgetItem(queue[index].book)
            );
    }
}

WaitingList::~WaitingList()
{
    delete ui;
}