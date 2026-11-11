#include "Recommendation.h"
#include "ui_Recommendation.h"

#include <QPushButton>
#include <QListWidget>

Recommendation::Recommendation(QWidget *parent)
    : QWidget(parent),
    ui(new Ui::Recommendation)
{
    ui->setupUi(this);

    loadBooks();

    connect(ui->recommendButton, &QPushButton::clicked,
            this, &Recommendation::recommendBooks);

    connect(ui->clearButton, &QPushButton::clicked,
            this, &Recommendation::clearRecommendations);
}

Recommendation::~Recommendation()
{
    delete ui;
}

// form har baar khulne par combo box naye sire se bharo
void Recommendation::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);
    loadBooks();
    ui->recommendationList->clear();
}

// linked list se saari books combo box mein
void Recommendation::loadBooks()
{
    ui->bookComboBox->clear();

    for (Book *p = head; p != nullptr; p = p->next)
        ui->bookComboBox->addItem(p->name, p->id);   // naam dikhao, id piche rakho
}

// do books related hain agar author ya publisher same ho
bool Recommendation::isRelated(Book *a, Book *b)
{
    if (a == b)
        return false;

    return a->author.compare(b->author, Qt::CaseInsensitive) == 0 ||
           a->publisher.compare(b->publisher, Qt::CaseInsensitive) == 0;
}

// kya yeh book queue mein pehle se hai (visited check)
bool Recommendation::inQueue(BFSNode *first, Book *b)
{
    for (BFSNode *n = first; n != nullptr; n = n->next)
        if (n->book == b)
            return true;
    return false;
}

void Recommendation::BFS(Book *start)
{
    // queue ka pehla node: start book
    BFSNode *first = new BFSNode{start, 0, nullptr};
    BFSNode *last = first;
    BFSNode *front = first;      // jis node ko ab process karna hai

    while (front != nullptr)
    {
        // linked list ki saari books mein se related dhoondo
        for (Book *p = head; p != nullptr; p = p->next)
        {
            if (isRelated(front->book, p) && !inQueue(first, p))
            {
                BFSNode *n = new BFSNode{p, front->level + 1, nullptr};
                last->next = n;
                last = n;

                QString tag = (n->level == 1) ? "Highly related: "
                                              : "Also related: ";
                ui->recommendationList->addItem(tag + p->name);
            }
        }

        front = front->next;
    }

    // queue ka memory free karo
    while (first != nullptr)
    {
        BFSNode *temp = first;
        first = first->next;
        delete temp;
    }
}

void Recommendation::recommendBooks()
{
    ui->recommendationList->clear();

    if (head == nullptr)
    {
        ui->recommendationList->addItem(
            "No books available. Add books in Manage Books first.");
        return;
    }

    if (ui->bookComboBox->currentIndex() < 0)
        return;

    int selectedID = ui->bookComboBox->currentData().toInt();

    Book *start = nullptr;
    for (Book *p = head; p != nullptr; p = p->next)
    {
        if (p->id == selectedID)
        {
            start = p;
            break;
        }
    }

    if (start == nullptr)
        return;

    BFS(start);

    if (ui->recommendationList->count() == 0)
    {
        ui->recommendationList->addItem("No recommendations available.");
    }
}

void Recommendation::clearRecommendations()
{
    ui->recommendationList->clear();
}