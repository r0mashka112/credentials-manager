#pragma once

#include <QPushButton>

class RevealButton : public QPushButton
{
    Q_OBJECT

public:
    explicit RevealButton(QWidget *parent = nullptr);

signals:
    void clicked();
};