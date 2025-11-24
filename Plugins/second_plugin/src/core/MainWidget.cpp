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
    title = new QLabel("Second visual plugin", this);
    title->setStyleSheet("background-color:yellow;");
    setLayout(new QVBoxLayout);

    layout()->setContentsMargins(0, 0, 0, 0);
    setCursor(Qt::ArrowCursor);
    QFont font;
    font.setBold(true);
    font.setPixelSize(28);
    title->setFont(font);
    title->setAlignment(Qt::AlignCenter);
    layout()->addWidget(title);

    pushButton = new QPushButton("B 1");
    layout()->addWidget(pushButton);
    pushButton2 = new QPushButton("B 2");
    layout()->addWidget(pushButton2);
    pushButton3 = new QPushButton("B 3");
    layout()->addWidget(pushButton3);
    pushButton4 = new QPushButton("B 4");
    layout()->addWidget(pushButton4);

    pushButtonAlert = new QPushButton("Alert");
    layout()->addWidget(pushButtonAlert);

    pushButtonProgressAlert = new QPushButton("Progress bar alert");
    layout()->addWidget(pushButtonProgressAlert);

    pushButton->setCheckable(true);
    pushButton2->setCheckable(true);
    pushButton3->setCheckable(true);
    pushButton4->setCheckable(true);
    pushButtonProgressAlert->setCheckable(true);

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

    connect(pushButtonAlert, &QPushButton::clicked, this, [&]() {
        emit sgnOngoingAlert(__func__, true, 0, "error prompt by plugin", "");
        emit sgnOngoingAlert("__func__", true, 3, "error 3 prompt with a very very very long text", "");
        emit sgnOngoingAlert("__func2__", true, 1, "error 4 prompt with a very very very long text", "This alert is shown when plugin prompt a message\n or when window prompt an error ");
        emit sgnOngoingAlert("__func3__", true, 4, "error 5 prompt with a very very very long text", "This alert is shown when plugin prompt a message\n or when window prompt an error ");
        emit sgnOngoingAlert("__func4__", true, 4, "error 6 prompt with a very very very long text", "This alert is shown when plugin prompt a message\n or when window prompt an error ");
        emit sgnOngoingAlert("__func5__", true, 2, "error 7 prompt with a very very very long text", "This alert is shown when plugin prompt a message\n or when window prompt an error ");
    });

    testTimer.setInterval(100);

    connect(pushButtonProgressAlert, &QPushButton::toggled, this, [&](bool checked) {
        showProgress = checked;
        checked ? testTimer.start() : testTimer.stop();
    });
    connect(&testTimer, &QTimer::timeout, this, [=] {
        static int i = 0;
        static int j = 50;
        static int k = 80;

        emit sgnProgressBarAlert(__func__, showProgress, i, "updating progress bar");

        emit sgnProgressBarAlert("title", showProgress, j, "second progress bar");

        emit sgnProgressBarAlert("more", showProgress, k, " another job in progress");

        j++;
        i++;
        k++;
        if (i > 100)
            i = 0;
        if (j > 100)
            j = 0;
        if (k > 100)
            k = 0;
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
