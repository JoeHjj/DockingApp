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

#include "QQGridLayout.h"
#include <QDebug>
#include <QWidget>

namespace BasicWidgets
{
    QQGridLayout::QQGridLayout(QWidget* parent)
        : QGridLayout(parent)
        , m_maxColumns(2)
    {
        setContentsMargins(0, 0, 0, 0);
    }

    Pos QQGridLayout::gridPosition(QWidget* widget)
    {
        int index = indexOf(widget);
        if (index < 0)
        {
            return {};
        }
        int n;
        Pos pos;
        QGridLayout::getItemPosition(index, &pos.row, &pos.col, &n, &n);
        return pos;
    }

    void QQGridLayout::swapWidgets(QWidget* widget1, QWidget* widget2)
    {
        if (widget1 == widget2)
            return;

        auto pos1 = gridPosition(widget1);
        auto pos2 = gridPosition(widget2);

        if (!pos1.isValid() || !pos2.isValid())
        {
            return;
        }

        removeWidget(widget1);
        removeWidget(widget2);
        addWidget(widget1, pos2.row, pos2.col);
        addWidget(widget2, pos1.row, pos1.col);
    }

    void QQGridLayout::addWidget(QWidget* widget, Pos pos)
    {
        m_childrens.push_back(widget);
        QGridLayout::addWidget(widget, pos.row, pos.col, 1, 1);
    }

    void QQGridLayout::addWidget(QWidget* widget, int row, int col)
    {
        m_childrens.push_back(widget);
        QGridLayout::addWidget(widget, row, col, 1, 1);
    }

    void QQGridLayout::addWidget(QWidget* widget)
    {
        if (m_maxColumns < 0)
        {
            return; // cant decide where to add it
        }

        if (m_maxColumns > 0)
        {
            int row = rowCount() - 1;
            int col = 0;

            while (itemAtPosition(row, col) != nullptr)
            {
                if (col < m_maxColumns - 1)
                {
                    col++;
                }
                else
                {
                    col = 0;
                    row++;
                }
            }
            m_childrens.push_back(widget);
            QGridLayout::addWidget(widget, row, col, 1, 1);
        }
    }

    void QQGridLayout::removeWidget(QWidget* widget)
    {
        m_childrens.removeOne(widget);
        QGridLayout::removeWidget(widget);
    }

    int QQGridLayout::maxColumns() const
    {
        return m_maxColumns;
    }

    void QQGridLayout::setMaxColumns(int maxColumns)
    {
        m_maxColumns = maxColumns;
        if (m_maxColumns < 1)
        {
            m_maxColumns = 1;
        }
    }

    QWidget* QQGridLayout::itemAtPosition(int row, int column)
    {
        auto item = QGridLayout::itemAtPosition(row, column);
        if (item == nullptr)
        {
            return nullptr;
        }
        return item->widget();
    }

    QVector<QWidget*> QQGridLayout::getChildrens() const
    {
        return m_childrens;
    }

    void QQGridLayout::getItemPosition(QWidget* widget, int& row, int& col)
    {
        auto p = gridPosition(widget);
        row = p.row;
        col = p.col;
    }
} // namespace BasicWidgets
