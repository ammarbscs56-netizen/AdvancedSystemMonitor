
#include "process_page.h"

#include <QLabel>
#include <QVBoxLayout>

ProcessPage::ProcessPage(QWidget *parent)
    : QWidget(parent)
{
    QVBoxLayout *layout = new QVBoxLayout(this);

    QLabel *title = new QLabel("Running Processes");

    title->setStyleSheet(
        "font-size: 26px;"
        "font-weight: bold;"
    );

    QLabel *message = new QLabel(
        "Running process information will appear here."
    );

    layout->addWidget(title);
    layout->addWidget(message);
    layout->addStretch();
}