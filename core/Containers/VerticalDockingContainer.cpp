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

#include "VerticalDockingContainer.h"
#include "DraggableContainer.h"
#include "Globalg.h"
#include "Layouts/QQHBoxLayout.h"
#include "Layouts/QQVBoxLayout.h"

#include <QDebug>
#include <QMouseEvent>

namespace BasicWidgets
{
    VerticalDockingContainer::VerticalDockingContainer(QString objectName, QWidget* parent)
        : IDockingContainer(parent)
    {
        setObjectName(objectName);
        setWidgetResizable(true);
        m_mainLayout = new QQVBoxLayout();
        m_mainLayout->setContentsMargins(0, 0, 0, 0);
        m_mainLayout->setSpacing(3);

        m_friendLayout = nullptr;
        m_friendHLayout = nullptr;

        m_mainwidget = new QWidget(this);
        setWidget(m_mainwidget);
        m_mainwidget->setLayout(m_mainLayout);
        m_mainwidget->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Minimum);
    }

    void VerticalDockingContainer::addWidget(QWidget* widget)
    {
        DraggableContainer* dragabbaleContainer = new DraggableContainer(widget->objectName() + "_draggable", this);
        dragabbaleContainer->getLayout()->setContentsMargins(0, 0, 0, 0);
        dragabbaleContainer->setContainer(this);
        dragabbaleContainer->getLayout()->addWidget(widget);
        m_mainLayout->addWidget(dragabbaleContainer);
    }

    void VerticalDockingContainer::droped(QWidget* widget, QWidget* droppedWidget, QPoint pos)
    {
        if ((m_mainLayout->getWidgetIndex(widget) < 0 || m_mainLayout->getWidgetIndex(droppedWidget) < 0) &&
            (m_friendLayout != nullptr || m_friendHLayout != nullptr))
        {
            dropedInFriendContainer(widget, droppedWidget, pos);
            return;
        }
        m_mainLayout->swapWidgets(widget, droppedWidget);
    }

    void VerticalDockingContainer::dropedInFriendContainer(QWidget* widget, QWidget* droppedWidget, QPoint /*pos*/)
    {
        m_mainLayout->swapWidgetsBetweenLayouts(widget, droppedWidget);
    }

    void VerticalDockingContainer::swapWidgets(QWidget* widget1, QWidget* widget2)
    {
        m_mainLayout->swapWidgets(widget1, widget2);
    }

    void VerticalDockingContainer::swapWidgetsBetweenContainers(QWidget* widget1, QWidget* widget2)
    {
        m_mainLayout->swapWidgetsBetweenLayouts(widget1, widget2);
    }

    void VerticalDockingContainer::setFriendLayout(QQVBoxLayout* value)
    {
        m_friendLayout = value;
        m_mainLayout->setFriendLayout(m_friendLayout);
    }

    void VerticalDockingContainer::setFriendHLayout(QQHBoxLayout* value)
    {
        m_friendHLayout = value;
        m_mainLayout->setFriendHLayout(m_friendHLayout);
    }

    QQVBoxLayout* VerticalDockingContainer::getVLayout() const
    {
        return m_mainLayout;
    }
} // namespace BasicWidgets
