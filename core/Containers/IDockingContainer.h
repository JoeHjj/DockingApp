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

#include <QScrollArea>
#include <QVBoxLayout>

namespace BasicWidgets
{
    class IDockingContainer : public QScrollArea
    {
    public:
        explicit IDockingContainer(QWidget* parent = nullptr)
            : QScrollArea(parent)
        {
            m_contentsWidget = new QWidget;
            m_contentsWidget->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Minimum);
            setWidgetResizable(true);
            setWidget(m_contentsWidget);
        }
        virtual void droped(QWidget* /*widget*/, QWidget* /*droppedWidget*/, QPoint /*pos*/) {}

        void setContentsWidgetLayout(QLayout* layout)
        {
            m_contentsWidget->setLayout(layout);
        }

        ~IDockingContainer() override = default;

    protected:
        QWidget* m_contentsWidget;
    };
} // namespace BasicWidgets
