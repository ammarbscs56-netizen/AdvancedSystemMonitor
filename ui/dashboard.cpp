
#include "dashboard.h"

#include <QLabel>
#include <QVBoxLayout>

Dashboard::Dashboard(QWidget *parent)
    : QWidget(parent)
{
    QVBoxLayout *layout = new QVBoxLayout(this);

    QLabel *title = new QLabel("Dashboard");

    title->setStyleSheet(
        "font-size: 26px;"
        "font-weight: bold;"
    );

    QLabel *message = new QLabel(
        "System resource monitoring will appear here."
    );

    layout->addWidget(title);
    layout->addWidget(message);
    layout->addStretch();
}
    