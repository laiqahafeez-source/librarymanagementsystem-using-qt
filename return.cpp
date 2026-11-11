
#include "return.h"
#include "ui_return.h"
#include "librarydata.h"

#include <QMessageBox>

const int FINE_PER_DAY = 10;

ReturnBook::ReturnBook(QWidget *parent)
    : QDialog(parent),
    ui(new Ui::ReturnBook)
{
    ui->setupUi(this);
}

ReturnBook::~ReturnBook()
{
    delete ui;
}

void ReturnBook::on_returnButton_clicked()
{
    bool okBook, okStudent;

    int bookID = ui->bookIDLineEdit->text().toInt(&okBook);
    int studentID = ui->studentIDLineEdit->text().toInt(&okStudent);

    if (ui->bookIDLineEdit->text().isEmpty() ||
        ui->studentIDLineEdit->text().isEmpty())
    {
        QMessageBox::warning(this, "Error",
                             "Please enter Book ID and Student ID.");
        return;
    }

    if (!okBook || !okStudent || bookID <= 0 || studentID <= 0)
    {
        QMessageBox::warning(this, "Error",
                             "Book ID and Student ID must be numbers.");
        return;
    }

    QString studentName;
    QString bookName;

    int lateDays = 0;
    int fine = 0;

    for (int i = 0; i <= top; i++)
    {
        if (issueStack[i].studentID == studentID &&
            issueStack[i].bookID == bookID &&
            !issueStack[i].returned)
        {
            studentName = issueStack[i].studentName;
            bookName = issueStack[i].bookName;

            lateDays = issueStack[i].dueDate.daysTo(QDate::currentDate());

            if (lateDays > 0)
                fine = lateDays * FINE_PER_DAY;
            else
                lateDays = 0;

            break;
        }
    }

    if (!returnBook(studentID, bookID))
    {
        QMessageBox::warning(this, "Error",
                             "No issued record found for this student and book.");
        return;
    }

    addHistory(studentName, bookName, "Returned");

    // Waiting List ko returned Book ID bhejo
    emit bookReturned(bookID);

    QString message = "Book returned successfully.";

    if (fine > 0)
    {
        message += "\nLate by " + QString::number(lateDays) + " day(s)."
                                                              "\nFine: Rs. " + QString::number(fine);
    }

    QMessageBox::information(this, "Return Book", message);

    ui->bookIDLineEdit->clear();
    ui->studentIDLineEdit->clear();

    emit recordChanged();
}

void ReturnBook::on_closeButton_clicked()
{
    this->close();
}
