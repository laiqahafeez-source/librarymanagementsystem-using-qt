#ifndef RECOMMENDATION_H
#define RECOMMENDATION_H

#include <QWidget>
#include <QString>
#include <QShowEvent>
#include "librarydata.h"

namespace Ui {
class Recommendation;
}

// BFS ki queue ka node (linked list)
struct BFSNode
{
    Book *book;
    int level;
    BFSNode *next;
};

class Recommendation : public QWidget
{
    Q_OBJECT

public:
    explicit Recommendation(QWidget *parent = nullptr);
    ~Recommendation();

protected:
    void showEvent(QShowEvent *event) override;   // form khulte hi books refresh

private slots:
    void recommendBooks();
    void clearRecommendations();

private:
    Ui::Recommendation *ui;

    void loadBooks();
    bool isRelated(Book *a, Book *b);
    bool inQueue(BFSNode *first, Book *b);
    void BFS(Book *start);
};

#endif // RECOMMENDATION_H