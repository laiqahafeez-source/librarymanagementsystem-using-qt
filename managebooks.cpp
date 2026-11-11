
#include "managebooks.h"
#include "ui_managebooks.h"
#include "librarydata.h"

#include <QMessageBox>
#include <QPushButton>
#include <QDialog>
#include <QTextEdit>
#include <QVBoxLayout>

ManageBooks::ManageBooks(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ManageBooks)
{
    ui->setupUi(this);

    insertHardcodedBooks();

    connect(ui->addbtn, &QPushButton::clicked,
            this, &ManageBooks::addBook);

    connect(ui->deletebtn, &QPushButton::clicked,
            this, &ManageBooks::deleteBook);

    connect(ui->viewbtn, &QPushButton::clicked,
            this, &ManageBooks::viewBooks);
}

ManageBooks::~ManageBooks()
{
    delete ui;
}

// ADD BOOK
void ManageBooks::addBook()
{
    int id = ui->bookidline->text().toInt();
    QString name = ui->booknameline->text();
    QString publisher = ui->publisherline->text();
    QString author = ui->authorline->text();
    int quantity = ui->quantityline->text().toInt();

    if (id <= 0 || name.isEmpty() || publisher.isEmpty()
        || author.isEmpty() || quantity <= 0)
    {
        QMessageBox::warning(this, "Error",
                             "Please enter all book details.");
        return;
    }

    Book *temp = head;

    while (temp != nullptr)
    {
        if (temp->id == id)
        {
            QMessageBox::warning(this, "Error",
                                 "Book ID already exists.");
            return;
        }

        temp = temp->next;
    }

    Book *newBook = new Book;

    newBook->id = id;
    newBook->name = name;
    newBook->publisher = publisher;
    newBook->author = author;
    newBook->quantity = quantity;
    newBook->timesIssued = 0;
    newBook->next = nullptr;

    if (head == nullptr)
    {
        head = newBook;
    }
    else
    {
        temp = head;

        while (temp->next != nullptr)
        {
            temp = temp->next;
        }

        temp->next = newBook;
    }

    QMessageBox::information(this, "Success",
                             "Book added successfully.");

    ui->bookidline->clear();
    ui->booknameline->clear();
    ui->publisherline->clear();
    ui->authorline->clear();
    ui->quantityline->clear();

    emit booksChanged();
}

// DELETE BOOK
void ManageBooks::deleteBook()
{
    int id = ui->bookidline->text().toInt();

    if (id <= 0)
    {
        QMessageBox::warning(this, "Error",
                             "Enter Book ID.");
        return;
    }

    Book *temp = head;
    Book *prev = nullptr;

    while (temp != nullptr && temp->id != id)
    {
        prev = temp;
        temp = temp->next;
    }

    if (temp == nullptr)
    {
        QMessageBox::warning(this, "Error",
                             "Book not found.");
        return;
    }

    if (prev == nullptr)
    {
        head = temp->next;
    }
    else
    {
        prev->next = temp->next;
    }

    delete temp;

    QMessageBox::information(this, "Success",
                             "Book deleted successfully.");

    ui->bookidline->clear();

    emit booksChanged();
}

// VIEW BOOKS
void ManageBooks::viewBooks()
{
    if (head == nullptr)
    {
        QMessageBox::information(this, "Books",
                                 "No books available.");
        return;
    }

    QString details;
    Book *temp = head;

    while (temp != nullptr)
    {
        details += "Book ID: " + QString::number(temp->id) + "\n";
        details += "Book Name: " + temp->name + "\n";
        details += "Publisher: " + temp->publisher + "\n";
        details += "Author: " + temp->author + "\n";
        details += "Quantity: " + QString::number(temp->quantity) + "\n";
        details += "--------------------------\n";

        temp = temp->next;
    }

    QDialog dialog(this);
    dialog.setWindowTitle("All Books");
    dialog.resize(500, 600);

    QTextEdit *textEdit = new QTextEdit(&dialog);
    textEdit->setReadOnly(true);
    textEdit->setPlainText(details);

    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    layout->addWidget(textEdit);

    dialog.exec();
}
