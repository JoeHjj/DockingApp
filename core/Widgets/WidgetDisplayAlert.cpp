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

#include "WidgetDisplayAlert.h"
#include <QMessageBox>

namespace BasicWidgets
{
    WidgetDisplayAlert::WidgetDisplayAlert(QWidget* parent)
        : QWidget(parent)
        , index_(-1)
        , alertId_(-1)
        , m_hasColorCode(true)
    {
        setupUi(this);

        this->show();
        this->setObjectName("WidgetDisplayAlert");
        frame->setStyleSheet("background-color: rgba(0,110,0,150)");

        connect(pushButton_close, &QPushButton::clicked,
                this, [=] {
                    emit closeAlert(index_);
                });

        setLevelAlert(MEDIUM);

        this->adjustPosition();

        this->setAttribute(Qt::WA_Hover, true);
        pushButtonAlertCriticity->setVisible(!m_hasColorCode);
        pushButtonHelp->setVisible(!m_hasColorCode);
    }

    WidgetDisplayAlert::~WidgetDisplayAlert() = default;

    int WidgetDisplayAlert::alertId() const
    {
        return alertId_;
    }

    void WidgetDisplayAlert::setAlertId(int id)
    {
        alertId_ = id;
    }

    void WidgetDisplayAlert::setInfo(QString info)
    {
        info_ = info;
        if (info_.isEmpty())
            pushButtonHelp->setVisible(false);
        else
            pushButtonHelp->setVisible(true);
    }

    void WidgetDisplayAlert::enterEvent(QEnterEvent* event)
    {
        this->setColorHoverAlert();
        QWidget::enterEvent(event);
    }

    bool WidgetDisplayAlert::hasColorCode() const
    {
        return m_hasColorCode;
    }

    void WidgetDisplayAlert::setHasColorCode(bool hasColorCode)
    {
        m_hasColorCode = hasColorCode;
        pushButtonAlertCriticity->setVisible(!hasColorCode);
        frame->setStyleSheet("background-color: rgba(0,110,0,150)");
        setColorAlert();
    }

    void WidgetDisplayAlert::leaveEvent(QEvent* event)
    {
        this->setLevelAlert(level_);
        QWidget::leaveEvent(event);
    }

    int WidgetDisplayAlert::index() const
    {
        return index_;
    }

    void WidgetDisplayAlert::setIndex(int idx)
    {
        index_ = idx;
    }

    void WidgetDisplayAlert::setAlertMessage(QString str)
    {
        label_alertName->setText(str);
        label_alertName->setToolTip(str);
        message_ = str;
    }

    QString WidgetDisplayAlert::alertMessage() const
    {
        return message_;
    }

    void WidgetDisplayAlert::adjustPosition()
    {
        if (!parentWidget())
        {
            return;
        }

        this->setGeometry(20 /*- this->qApp->activeWindow()->width()/4.0 +1*/,
                          (parentWidget()->height() - 33 /*- qApp->activeWindow()->height()/4*/ - ((height() + 2) * (index_ + 1)) - height() / 2),
                          300, this->height());

        this->update();
    }

    LevelAlert WidgetDisplayAlert::levelAlert() const
    {
        return level_;
    }

    void WidgetDisplayAlert::setLevelAlert(LevelAlert level)
    {
        level_ = level;
        this->setColorAlert();
    }

    void WidgetDisplayAlert::setColorHoverAlert()
    {
        if (!m_hasColorCode)
            return;
        if (level_ == MEDIUM)
        {
            frame->setStyleSheet(" background-color: rgba(206,90,0,150); color:rgb(110,110,110);");
        }
        else if (level_ == LOW)
        {
            frame->setStyleSheet(" background-color: rgba(225,185,0,150); color:rgb(110,110,110);");
        }
        else if (level_ == SUPERLOW)
        {
            frame->setStyleSheet(" background-color: rgba(22,184,0,150); color:rgb(110,110,110);");
        }
        else if (level_ == HIGHWITHOUTFLASH)
        {
            frame->setStyleSheet(" background-color: rgba(225,0,0,150); color:rgb(110,110,110);");
        }
        else
        {
            frame->setStyleSheet(" background-color: rgba(225,0,0,150); color:rgb(110,110,110);"); // HIGH
        }
    }

    void WidgetDisplayAlert::setColorAlert()
    {
        if (level_ == MEDIUM)
        {
            if (m_hasColorCode)
                frame->setStyleSheet(" background-color: rgba(236,120,0,150); color:white;");
            else
                pushButtonAlertCriticity->setIcon(QIcon(":/icons/resources/icons/warning.png"));
        }
        else if (level_ == LOW)
        {
            if (m_hasColorCode)
                frame->setStyleSheet(" background-color: rgba(255, 215, 0,150); color:white;");
            else
                pushButtonAlertCriticity->setIcon(QIcon(":/icons/resources/icons/informations.png"));
        }
        else if (level_ == SUPERLOW)
        {
            if (m_hasColorCode)
                frame->setStyleSheet(" background-color: rgba(0, 255, 0,150); color:white;");
            else
                pushButtonAlertCriticity->setIcon(QIcon(":/icons/resources/icons/informations.png"));
        }
        else
        {
            if (m_hasColorCode)
                frame->setStyleSheet(" background-color: rgba(255,0,0,150); color:white;");
            else
                pushButtonAlertCriticity->setIcon(QIcon(":/icons/resources/icons/error.png"));
        }
    }

    void WidgetDisplayAlert::on_pushButtonHelp_clicked()
    {
        QMessageBox::information(this, "Info", info_);
    }

} // namespace BasicWidgets
