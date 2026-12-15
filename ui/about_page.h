
#ifndef ABOUT_PAGE_H
#define ABOUT_PAGE_H

#include <QWidget>

class AboutPage : public QWidget
{
public:
    explicit AboutPage(QWidget *parent = nullptr);

private:
    void setupUi();
};

#endif
