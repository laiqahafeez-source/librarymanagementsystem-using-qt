#ifndef LIBRARYDATA_H
#define LIBRARYDATA_H

#include <QString>
#include <QDate>

struct Book
{
    int id;
    QString name;
    QString publisher;
    QString author;
    int quantity;
    int timesIssued;    // popular ke liye
    Book *next;
};

struct IssueRecord
{
    int studentID;
    QString studentName;
    int bookID;
    QString bookName;
    QDate issueDate;
    QDate dueDate;
    bool returned;
};

// History ka stack (issue/return ki har action yahan jaati hai)
struct HistoryRecord
{
    QString studentName;
    QString bookName;
    QString action;      // "Issued" ya "Returned"
};

const int MAX_ISSUES = 100;
const int MAX_HISTORY = 200;

extern Book *head;                       // books ki linked list
extern IssueRecord issueStack[MAX_ISSUES];
extern int top;

extern HistoryRecord historyLog[MAX_HISTORY];
extern int historyTop;

int countTotalBooks();
int countAvailableBooks();
int countPopularBooks();
int countOverdueBooks();
int countIssuedBooks();
int countReturnedBooks();
bool returnBook(int studentID, int bookID);

void addHistory(const QString &student, const QString &book, const QString &action);
bool undoLastHistory(QString &student, QString &book, QString &action);
void insertHardcodedBooks();

#endif // LIBRARYDATA_H