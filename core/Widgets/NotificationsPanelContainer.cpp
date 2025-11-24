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

#include "NotificationsPanelContainer.h"
#include "ElidedLabel.h"
#include "Globalg.h"

#include <QLabel>
#include <QMoveEvent>
#include <Sysinfoapi.h>

namespace BasicWidgets
{
    NotificationsPanelContainer::NotificationsPanelContainer(QWidget* parent)
        : IDockingContainer(parent)
    {
        setWindowFlags(Qt::SubWindow);
        m_block = false;
        m_notificationPanelContainerLayout = new QVBoxLayout;

        setContentsWidgetLayout(m_notificationPanelContainerLayout);
        setWindowFlags(Qt::Window | Qt::CustomizeWindowHint | Qt::WindowStaysOnTopHint);
        setStyleSheet("background-color: rgb(110,110,110);color:white;");
        m_notificationPanelContainerLayout->setAlignment(Qt::AlignTop);
    }

    void NotificationsPanelContainer::addNotification(QString msg, int level)
    {
        QFont font;
        font.setBold(true);
        font.setPointSize(8);
        SYSTEMTIME sysTime;
        GetLocalTime(&sysTime);
        auto timestamp = QString("[%1:%2:%3.%4] ").arg(sysTime.wHour).arg(sysTime.wMinute).arg(sysTime.wSecond).arg(sysTime.wMilliseconds);

        auto label = new ElidedLabel(timestamp + msg);

        label->setToolTip(msg);
        label->setFont(font);
        label->setIsAlertLabel(true);
        label->setLevel(level);

        label->setFixedHeight(20);
        label->setFixedWidth(250);
        m_notificationPanelContainerLayout->addWidget(label);
    }

    void NotificationsPanelContainer::moveEvent(QMoveEvent* ev)
    {
        if (ev->pos() != m_fixedPos && !m_block)
        {
            move(m_fixedPos);
        }
    }

    void NotificationsPanelContainer::setBlock(bool block)
    {
        m_block = block;
    }

    void NotificationsPanelContainer::setFixedPos(const QPoint& fixedPos)
    {
        m_fixedPos = fixedPos;
    }
} // namespace BasicWidgets
