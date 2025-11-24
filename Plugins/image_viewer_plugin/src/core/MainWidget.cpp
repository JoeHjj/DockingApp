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
#include <QDebug>
#include <QPainter>
#include <QPen>

MainWidget::MainWidget(QWidget* parent)
    : QWidget(parent)
{
    title = new QLabel(this);
    title->setStyleSheet("background-color:black;");
    title->setScaledContents(true);
    setLayout(new QVBoxLayout);
    layout()->setContentsMargins(0, 0, 0, 0);
    title->setAlignment(Qt::AlignCenter);

    layout()->addWidget(title);

    title->setPixmap(QPixmap(":/Image.jpg"));
}

MainWidget::~MainWidget() = default;

void
MainWidget::paintEvent(QPaintEvent* event)
{
    QPainter painter(this);

    QPen pen(Qt::gray, contentsMargins().left());
    painter.setPen(pen);

    painter.drawRect(rect());
    QWidget::paintEvent(event);
}
