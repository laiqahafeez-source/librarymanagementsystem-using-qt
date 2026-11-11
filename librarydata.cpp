
#include "librarydata.h"

Book *head = nullptr;

IssueRecord issueStack[MAX_ISSUES];
int top = -1;

HistoryRecord historyLog[MAX_HISTORY];
int historyTop = -1;

// Hardcoded Books
void insertHardcodedBooks()
{
    if (head != nullptr)
        return;
    Book *b1 = new Book{101, "C++ Programming", "Oxford", "Bjarne Stroustrup", 5, 0, nullptr};
    Book *b2 = new Book{102, "Data Structures", "Pearson", "Mark Allen Weiss", 3, 0, nullptr};
    Book *b3 = new Book{103, "Database Systems", "McGraw Hill", "Ramez Elmasri", 4, 0, nullptr};
    Book *b4 = new Book{104, "Clean Code", "Prentice Hall", "Robert C. Martin", 6, 0, nullptr};
    Book *b5 = new Book{105, "The C++ Programming Language", "Addison-Wesley", "Bjarne Stroustrup", 3, 0, nullptr};
    Book *b6 = new Book{106, "Introduction to Algorithms", "MIT Press", "Thomas H. Cormen", 5, 0, nullptr};
    Book *b7 = new Book{107, "Operating System Concepts", "Wiley", "Abraham Silberschatz", 4, 0, nullptr};
    Book *b8 = new Book{108, "Computer Networks", "Pearson", "Andrew S. Tanenbaum", 3, 0, nullptr};
    Book *b9 = new Book{109, "Artificial Intelligence", "Pearson", "Stuart Russell", 5, 0, nullptr};
    Book *b10 = new Book{110, "Software Engineering", "McGraw Hill", "Ian Sommerville", 4, 0, nullptr};
    Book *b11 = new Book{111, "Computer Organization", "McGraw Hill", "Carl Hamacher", 2, 0, nullptr};
    Book *b12 = new Book{112, "Java Programming", "Oracle Press", "Herbert Schildt", 5, 0, nullptr};
    Book *b13 = new Book{113, "Python Programming", "No Starch Press", "Eric Matthes", 6, 0, nullptr};
    Book *b14 = new Book{114, "Web Development", "O'Reilly Media", "Jon Duckett", 4, 0, nullptr};
    Book *b15 = new Book{115, "Computer Architecture", "Morgan Kaufmann", "John L. Hennessy", 3, 0, nullptr};
    Book *b16 = new Book{116, "Discrete Mathematics", "McGraw Hill", "Kenneth Rosen", 5, 0, nullptr};
    Book *b17 = new Book{117, "Digital Logic Design", "Pearson", "M. Morris Mano", 4, 0, nullptr};
    Book *b18 = new Book{118, "Data Communication", "Pearson", "Behrouz Forouzan", 3, 0, nullptr};
    Book *b19 = new Book{119, "Programming Fundamentals", "Oxford", "Tony Gaddis", 5, 0, nullptr};
    Book *b20 = new Book{120, "Computer Graphics", "Pearson", "Donald Hearn", 2, 0, nullptr};


    head = b1;
    b1->next = b2;
    b2->next = b3;
    b3->next = b4;
    b4->next = b5;
    b5->next = b6;
    b6->next = b7;
    b7->next = b8;
    b8->next = b9;
    b9->next = b10;
    b10->next = b11;
    b11->next = b12;
    b12->next = b13;
    b13->next = b14;
    b14->next = b15;
    b15->next = b16;
    b16->next = b17;
    b17->next = b18;
    b18->next = b19;
    b19->next = b20;
    b20->next = nullptr;
}

// Total Books
int countTotalBooks()
{
    int sum = 0;

    for (Book *p = head; p != nullptr; p = p->next)
        sum += p->quantity;

    return sum;
}

// Issued Books
int countIssuedBooks()
{
    int c = 0;

    for (int i = 0; i <= top; i++)
        if (!issueStack[i].returned)
            c++;

    return c;
}

// Returned Books
int countReturnedBooks()
{
    int c = 0;

    for (int i = 0; i <= top; i++)
        if (issueStack[i].returned)
            c++;

    return c;
}

// Available Books
int countAvailableBooks()
{
    int available = countTotalBooks() - countIssuedBooks();

    return available < 0 ? 0 : available;
}

// Popular Books
int countPopularBooks()
{
    int c = 0;

    for (Book *p = head; p != nullptr; p = p->next)
        if (p->timesIssued >= 3)
            c++;

    return c;
}

// Overdue Books
int countOverdueBooks()
{
    int c = 0;
    QDate today = QDate::currentDate();

    for (int i = 0; i <= top; i++)
        if (!issueStack[i].returned && issueStack[i].dueDate < today)
            c++;

    return c;
}

// Return Book
bool returnBook(int studentID, int bookID)
{
    for (int i = 0; i <= top; i++)
    {
        if (issueStack[i].studentID == studentID &&
            issueStack[i].bookID == bookID &&
            !issueStack[i].returned)
        {
            issueStack[i].returned = true;
            return true;
        }
    }

    return false;
}

// PUSH: Add action to History
void addHistory(const QString &student, const QString &book,
                const QString &action)
{
    if (historyTop == MAX_HISTORY - 1)
    {
        for (int i = 1; i <= historyTop; i++)
            historyLog[i - 1] = historyLog[i];

        historyTop--;
    }

    historyTop++;

    historyLog[historyTop].studentName = student;
    historyLog[historyTop].bookName = book;
    historyLog[historyTop].action = action;
}

// POP: Undo Last History
bool undoLastHistory(QString &student, QString &book, QString &action)
{
    if (historyTop < 0)
        return false;

    student = historyLog[historyTop].studentName;
    book = historyLog[historyTop].bookName;
    action = historyLog[historyTop].action;

    if (action == "Issued" && top >= 0)
    {
        int bookID = issueStack[top].bookID;

        for (Book *p = head; p != nullptr; p = p->next)
        {
            if (p->id == bookID)
            {
                if (p->timesIssued > 0)
                    p->timesIssued--;

                break;
            }
        }

        top--;
    }
    else if (action == "Returned")
    {
        for (int i = top; i >= 0; i--)
        {
            if (issueStack[i].studentName == student &&
                issueStack[i].bookName == book &&
                issueStack[i].returned)
            {
                issueStack[i].returned = false;
                break;
            }
        }
    }

    historyTop--;

    return true;
}
