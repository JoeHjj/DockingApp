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

#pragma once

#include "IDockingContainer.h"

namespace BasicWidgets
{
    class QQGridLayout;
    class GridDockingContainer : public IDockingContainer
    {
        Q_OBJECT

    public:
        explicit GridDockingContainer(QString objectName, QWidget* parent = nullptr);
        ~GridDockingContainer() override = default;
        void swapWidgets(QWidget* widget1, QWidget* widget2);
        void swapWidgetsBetweenContainers(QWidget* widget1, QWidget* widget2);

        QQGridLayout* getGridLayout() const;
        void addWidget(QWidget* widget);
        void droped(QWidget* widget, QWidget* droppedWidget, QPoint pos) override;
        void dropedInFriendContainer(QWidget* widget, QWidget* droppedWidget, QPoint pos);
        void mouseMovedEvent(QMouseEvent* event);
        void setFriendLayout(QQGridLayout* value);

    protected:
        void getRowCol(const QPoint& position, int& row, int& col);
        void mousePressEvent(QMouseEvent* event) override;
        void mouseMoveEvent(QMouseEvent* event) override;

    private:
        QQGridLayout* gridLayout;
        QQGridLayout* friendGridLayout;
        QPoint dragStartPosition;
        QWidget* m_mainwidget;
        QVBoxLayout* m_mainLayout;
    };
} // namespace BasicWidgets
