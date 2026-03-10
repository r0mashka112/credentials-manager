#include "./RevealButton.h"

RevealButton::RevealButton(QWidget *parent)
    : QPushButton(parent)
{
    setText("👁");
    setFixedSize(24, 24);
    setCursor(Qt::PointingHandCursor);

    connect(this, &QPushButton::clicked, this, &RevealButton::clicked);
}