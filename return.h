
#ifndef RETURNBOOK_H
#define RETURNBOOK_H

#include <QDialog>

namespace Ui {
class ReturnBook;
}

class ReturnBook : public QDialog
{
    Q_OBJECT

public:
    explicit ReturnBook(QWidget *parent = nullptr);
    ~ReturnBook();

signals:
    void recordChanged();
    void bookReturned(int bookID);

private slots:
    void on_returnButton_clicked();
    void on_closeButton_clicked();

private:
    Ui::ReturnBook *ui;
};

#endif // RETURNBOOK_H
