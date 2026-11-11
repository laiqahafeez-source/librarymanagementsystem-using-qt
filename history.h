#ifndef HISTORY_H
#define HISTORY_H

#include <QWidget>
#include <QString>
#include <QShowEvent>

namespace Ui {
class History;
}

class History : public QWidget
{
    Q_OBJECT

public:
    explicit History(QWidget *parent = nullptr);
    ~History();

protected:
    void showEvent(QShowEvent *event) override;   // form khulte hi naya data

private slots:
    void showAllRecords();
    void showIssuedRecords();
    void showReturnedRecords();
    void searchRecords();

private:
    Ui::History *ui;

    QString currentFilter;

    void displayRecords(QString filter, QString search);
};

#endif // HISTORY_H