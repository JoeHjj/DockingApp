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

#include "HorizontalDockingContainer.h"
#include "DraggableContainer.h"
#include "Globalg.h"
#include "Layouts/QQHBoxLayout.h"
#include "Layouts/QQVBoxLayout.h"

#include <QDebug>
#include <QMouseEvent>

namespace BasicWidgets
{
    HorizontalDockingContainer::HorizontalDockingContainer(QString objectName, QWidget* parent)
        : IDockingContainer(parent)
    {
        setObjectName(objectName);
        setWidgetResizable(true);

        m_mainLayout = new QQHBoxLayout();
        m_mainLayout->setContentsMargins(0, 0, 0, 0);
        m_mainLayout->setSpacing(3);

        m_friendLayout = nullptr;
        m_friendVLayout = nullptr;

        m_mainwidget = new QWidget(this);
        setWidget(m_mainwidget);
        m_mainwidget->setLayout(m_mainLayout);
        m_mainwidget->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Minimum);
    }

    void HorizontalDockingContainer::addWidget(QWidget* widget)
    {
        DraggableContainer* dragabbaleContainer = new DraggableContainer(widget->objectName() + "_draggable", this);
        dragabbaleContainer->getLayout()->setContentsMargins(0, 0, 0, 0);
        dragabbaleContainer->setContainer(this);
        dragabbaleContainer->getLayout()->addWidget(widget);
        m_mainLayout->addWidget(dragabbaleContainer);
    }

    void HorizontalDockingContainer::droped(QWidget* widget, QWidget* droppedWidget, QPoint pos)
    {
        bool isInThisLayout = false;
        bool droppedIsInThisLayout = false;
        bool isInHFriendLayout = false;
        bool isInVFriendLayout = false;

        m_mainLayout->findWidgetInLayouts(widget, isInThisLayout, isInHFriendLayout, isInVFriendLayout);
        m_mainLayout->findWidgetInLayouts(droppedWidget, droppedIsInThisLayout, isInHFriendLayout, isInVFriendLayout);

        if (!isInThisLayout || !droppedIsInThisLayout)
        {
            dropedInFriendContainer(widget, droppedWidget, pos);
            return;
        }
        m_mainLayout->swapWidgets(widget, droppedWidget);
    }

    void HorizontalDockingContainer::dropedInFriendContainer(QWidget* widget, QWidget* droppedWidget, QPoint /*pos*/)
    {
        m_mainLayout->swapWidgetsBetweenLayouts(widget, droppedWidget);
    }

    void HorizontalDockingContainer::mouseMovedEvent(QMouseEvent* event)
    {
        QWidget::mouseMoveEvent(event);
    }

    void HorizontalDockingContainer::swapWidgets(QWidget* widget1, QWidget* widget2)
    {
        m_mainLayout->swapWidgets(widget1, widget2);
    }

    void HorizontalDockingContainer::swapWidgetsBetweenContainers(QWidget* widget1, QWidget* widget2)
    {
        m_mainLayout->swapWidgetsBetweenLayouts(widget1, widget2);
    }

    void HorizontalDockingContainer::mousePressEvent(QMouseEvent* event)
    {
        dragStartPosition = event->pos();
    }

    void HorizontalDockingContainer::mouseMoveEvent(QMouseEvent* event)
    {
        QScrollArea::mouseMoveEvent(event);
    }

    void HorizontalDockingContainer::setFriendVLayout(QQVBoxLayout* friendVLayout)
    {
        m_friendVLayout = friendVLayout;
        m_mainLayout->setFriendVLayout(m_friendVLayout);
    }

    void HorizontalDockingContainer::setFriendLayout(QQHBoxLayout* value)
    {
        m_friendLayout = value;
        m_mainLayout->setFriendLayout(m_friendLayout);
    }

    QQHBoxLayout* HorizontalDockingContainer::getHLayout() const
    {
        return m_mainLayout;
    }
} // namespace BasicWidgets
