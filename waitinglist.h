#ifndef WAITINGLIST_H
#define WAITINGLIST_H

#include <QWidget>
#include <QString>

namespace Ui {
class waitinglist;
}

struct Student
{
    int id;
    QString name;
    int bookID;
    QString book;
};

class WaitingList : public QWidget
{
    Q_OBJECT

public:
    explicit WaitingList(QWidget *parent = nullptr);
    ~WaitingList();

public slots:
    void processReturnedBook(int bookID);

private slots:
    void addToQueue();
    void removeFromQueue();

private:
    Ui::waitinglist *ui;

    Student queue[100];

    int front;
    int rear;
    int total;

    bool isEmpty();
    bool isFull();

    void enqueue(int id, QString name, int bookID, QString book);
    void displayQueue();
};

#endif