#ifndef ISSUEBOOK_H
#define ISSUEBOOK_H

#include <QWidget>

namespace Ui {
class issuebtn;
}

class issuebtn : public QWidget
{
    Q_OBJECT

public:
    explicit issuebtn(QWidget *parent = nullptr);
    ~issuebtn();

signals:
    void recordAdded();

private slots:
    void issueBook();

private:
    Ui::issuebtn *ui;
};

#endif // ISSUEBOOK_H