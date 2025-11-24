/*
    MIT License

    Copyright (c) 2025 Joseph Al Hajjar

    Permission is hereby granted, free of charge, to any person obtaining a copy
    of this software and associated documentation files (the "Software"), to deal
    in the Software without restriction, including without limitation the rights
    to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
    copies of the Software, and to permit persons to whom the Software is
    furnished to do so, subject to the following conditions:

    The above copyright notice and this permission notice shall be included in
    all copies or substantial portions of the Software.

    THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
    IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
    FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
    AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
    LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
    OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
    THE SOFTWARE.
*/

#include "MainWidget.h"

MainWidget::MainWidget(QWidget* parent)
    : QWidget(parent)
{
    title = new QLabel("First visual plugin", this);
    title->setStyleSheet("background-color:green;");

    QFont font;
    font.setBold(true);
    font.setPixelSize(28);
    title->setFont(font);
    title->setAlignment(Qt::AlignCenter);
    setLayout(new QVBoxLayout);

    layout()->setContentsMargins(0, 0, 0, 0);
    setCursor(Qt::ArrowCursor);
    layout()->addWidget(title);

    pushButton = new QPushButton("button 1");
    layout()->addWidget(pushButton);
    pushButton2 = new QPushButton("button 2");
    layout()->addWidget(pushButton2);
    pushButton3 = new QPushButton("button 3");
    layout()->addWidget(pushButton3);
    pushButton4 = new QPushButton("button 4");
    layout()->addWidget(pushButton4);

    pushButton->setCheckable(true);
    pushButton2->setCheckable(true);
    pushButton3->setCheckable(true);
    pushButton4->setCheckable(true);

    connect(pushButton, &QPushButton::toggled, this, [&](bool checked) {
        emit pushButtonClicked(checked, 1);
    });
    connect(pushButton2, &QPushButton::toggled, this, [&](bool checked) {
        emit pushButtonClicked(checked, 2);
    });
    connect(pushButton3, &QPushButton::toggled, this, [&](bool checked) {
        emit pushButtonClicked(checked, 3);
    });
    connect(pushButton4, &QPushButton::toggled, this, [&](bool checked) {
        emit pushButtonClicked(checked, 4);
    });
}

MainWidget::~MainWidget() = default;

void
MainWidget::onPushButtonClicked(bool checked, int index)
{
    switch (index)
    {
        case 1:
            pushButton->setChecked(checked);
            break;
        case 2:
            pushButton2->setChecked(checked);
            break;
        case 3:
            pushButton3->setChecked(checked);
            break;
        case 4:
            pushButton4->setChecked(checked);
            break;
    }
}
