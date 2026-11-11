#ifndef MANAGEBOOKS_H
#define MANAGEBOOKS_H

#include <QWidget>

namespace Ui {
class ManageBooks;
}

class ManageBooks : public QWidget
{
    Q_OBJECT

public:
    explicit ManageBooks(QWidget *parent = nullptr);
    ~ManageBooks();

signals:
    void booksChanged();   // book add/delete hone par dashboard ko batao

private:
    Ui::ManageBooks *ui;

    void addBook();
    void deleteBook();
    void viewBooks();
};

#endif // MANAGEBOOKS_H
