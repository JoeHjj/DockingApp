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

#include "GridDockingContainer.h"
#include "DraggableContainer.h"
#include "Globalg.h"
#include "Layouts/QQGridLayout.h"
#include "Layouts/QQHBoxLayout.h"

#include <QDebug>
#include <QMouseEvent>

namespace BasicWidgets
{

    GridDockingContainer::GridDockingContainer(QString objectName, QWidget* parent)
        : IDockingContainer(parent)
    {
        setObjectName(objectName);
        setWidgetResizable(true);

        gridLayout = new QQGridLayout();
        friendGridLayout = nullptr;

        gridLayout->setContentsMargins(0, 0, 0, 0);
        gridLayout->setSpacing(3);

        m_mainwidget = new QWidget(this);
        setWidget(m_mainwidget);
        m_mainwidget->setLayout(gridLayout);
        m_mainwidget->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Minimum);
    }

    void GridDockingContainer::addWidget(QWidget* widget)
    {
        DraggableContainer* dragabbaleContainer = new DraggableContainer(widget->objectName() + "_draggable", this);
        dragabbaleContainer->getLayout()->addWidget(widget);
        dragabbaleContainer->getLayout()->setContentsMargins(0, 0, 0, 0);
        dragabbaleContainer->setContainer(this);

        gridLayout->addWidget(dragabbaleContainer);
    }

    void GridDockingContainer::droped(QWidget* widget, QWidget* droppedWidget, QPoint pos)
    {
        if ((!gridLayout->getChildrens().contains(widget) || !gridLayout->getChildrens().contains(droppedWidget)) &&
            friendGridLayout != nullptr)
        {
            dropedInFriendContainer(widget, droppedWidget, pos);
            return;
        }

        gridLayout->swapWidgets(widget, droppedWidget);
    }

    void GridDockingContainer::dropedInFriendContainer(QWidget* widget, QWidget* droppedWidget, QPoint /*pos*/)
    {
        swapWidgetsBetweenContainers(widget, droppedWidget);
    }

    void GridDockingContainer::mouseMovedEvent(QMouseEvent* event)
    {
        QWidget::mouseMoveEvent(event);
    }

    void GridDockingContainer::swapWidgets(QWidget* widget1, QWidget* widget2)
    {
        gridLayout->swapWidgets(widget1, widget2);
    }

    void GridDockingContainer::swapWidgetsBetweenContainers(QWidget* widget1, QWidget* widget2)
    {
        auto pos1 = gridLayout->gridPosition(widget1);
        auto pos2 = friendGridLayout->gridPosition(widget2);

        bool swaped = false;

        if (!pos1.isValid())
        {
            pos1 = friendGridLayout->gridPosition(widget1);
            pos2 = gridLayout->gridPosition(widget2);
            swaped = true;
        }

        if (!pos1.isValid() || !pos2.isValid())
        {
            return;
        }

        if (swaped)
        {
            auto index1 = gridLayout->indexOf(widget2);
            auto index2 = friendGridLayout->indexOf(widget1);

            auto item1 = gridLayout->takeAt(index1);
            auto item2 = friendGridLayout->takeAt(index2);

            if (item1 != nullptr)
            {
                delete item1;
            }

            if (item2 != nullptr)
            {
                delete item2;
            }

            friendGridLayout->removeWidget(widget1);
            gridLayout->removeWidget(widget2);

            gridLayout->addWidget(widget1, pos1.row, pos1.col);
            friendGridLayout->addWidget(widget2, pos2.row, pos2.col);
        }
        else
        {
            auto index1 = gridLayout->indexOf(widget1);
            auto index2 = friendGridLayout->indexOf(widget2);

            auto item1 = gridLayout->takeAt(index1);
            auto item2 = friendGridLayout->takeAt(index2);

            if (item1 != nullptr)
            {
                delete item1;
            }

            if (item2 != nullptr)
            {
                delete item2;
            }

            gridLayout->removeWidget(widget1);
            friendGridLayout->removeWidget(widget2);

            friendGridLayout->addWidget(widget1, pos2.row, pos2.col);
            gridLayout->addWidget(widget2, pos1.row, pos1.col);
        }
    }

    void GridDockingContainer::mousePressEvent(QMouseEvent* event)
    {
        dragStartPosition = event->pos();
    }

    void GridDockingContainer::mouseMoveEvent(QMouseEvent* event)
    {
        QScrollArea::mouseMoveEvent(event);
    }

    void GridDockingContainer::setFriendLayout(QQGridLayout* value)
    {
        if (value->maxColumns() != gridLayout->maxColumns())
            return;

        friendGridLayout = value;
    }

    QQGridLayout* GridDockingContainer::getGridLayout() const
    {
        return gridLayout;
    }

} // namespace BasicWidgets
