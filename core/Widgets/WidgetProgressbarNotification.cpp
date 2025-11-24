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

#include "WidgetProgressbarNotification.h"
#include <QMessageBox>

namespace BasicWidgets
{
    WidgetProgressbarNotification::WidgetProgressbarNotification(QWidget* parent)
        : QWidget(parent)
        , index_(-1)
        , alertId_(-1)
        , message_()
    {
        setupUi(this);

        this->show();
        this->setObjectName("WidgetProgressbarNotification");
        //    setStyleSheet(" background-color: rgba(255,0,0,150) ");
        //    labelTitle->setStyleSheet("background-color: rgba(255,255,255,0) ");
        setStyleSheet(" background-color: rgba(0,110,0,150) ");

        this->adjustPosition();
    }

    WidgetProgressbarNotification::~WidgetProgressbarNotification() = default;

    void WidgetProgressbarNotification::setValue(int value)
    {
        progressBar->setValue(value);
        this->adjustPosition();
    }

    int WidgetProgressbarNotification::alertId() const
    {
        return alertId_;
    }

    void WidgetProgressbarNotification::setAlertId(int id)
    {
        alertId_ = id;
    }

    int WidgetProgressbarNotification::index() const
    {
        return index_;
    }

    void WidgetProgressbarNotification::setIndex(int idx)
    {
        index_ = idx;
    }

    void WidgetProgressbarNotification::setAlertMessage(QString str)
    {
        labelTitle->setText(str);
        labelTitle->setToolTip(str);
        progressBar->setToolTip(str);
        message_ = str;
    }

    QString WidgetProgressbarNotification::alertMessage() const
    {
        return message_;
    }

    void WidgetProgressbarNotification::adjustPosition()
    {
        if (!parentWidget())
        {
            return;
        }

        this->setGeometry(/*parentWidget()->width() / 2 -*/ 320,
                          90 + (height() * (index_ + 1)) - height() / 2 + 7,
                          300,
                          this->height());
        this->update();
    }

} // namespace BasicWidgets
