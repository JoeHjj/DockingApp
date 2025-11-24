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

#include "QQHBoxLayout.h"
#include "QQVBoxLayout.h"

#include <QDebug>
#include <QWidget>

namespace BasicWidgets
{

    QQHBoxLayout::QQHBoxLayout(QWidget* parent)
        : QHBoxLayout(parent)
        , m_friendLayout(nullptr)
        , m_friendVLayout(nullptr)
    {
        setContentsMargins(0, 0, 0, 0);
    }

    // -----------------------------------------------------------------------------
    // Basic child-management helpers
    // -----------------------------------------------------------------------------

    int QQHBoxLayout::childrensCount()
    {
        return m_childrens.size();
    }

    int QQHBoxLayout::getWidgetIndex(QWidget* widget)
    {
        if (!m_childrens.values().contains(widget))
            return -1;

        return m_childrens.key(widget);
    }

    QWidget* QQHBoxLayout::widgetAt(int index)
    {
        return m_childrens.value(index);
    }

    void QQHBoxLayout::addWidget(QWidget* widget)
    {
        const int index = m_childrens.size();
        QHBoxLayout::insertWidget(index, widget);
        m_childrens.insert(index, widget);
    }

    void QQHBoxLayout::removeWidget(QWidget* widget)
    {
        QHBoxLayout::removeWidget(widget);
        m_childrens.remove(m_childrens.key(widget));
    }

    void QQHBoxLayout::removeWidgetFromChildrens(QWidget* widget)
    {
        m_childrens.remove(m_childrens.key(widget));
    }

    void QQHBoxLayout::insertWidget(int index,
                                    QWidget* widget,
                                    int stretch,
                                    Qt::Alignment alignment)
    {
        QHBoxLayout::removeWidget(widget);
        m_childrens.insert(index, widget);
        QHBoxLayout::insertWidget(index, widget, stretch, alignment);
    }

    // -----------------------------------------------------------------------------
    // Swapping widgets across layouts
    // -----------------------------------------------------------------------------

    void QQHBoxLayout::swapWidgetsBetweenLayouts(QWidget* widget1, QWidget* widget2)
    {
        if (widget1 == widget2)
            return;

        // No friend layouts, no cross-layout swap
        const bool noFriends = (m_friendLayout == nullptr && m_friendVLayout == nullptr);
        if (noFriends)
            return;

        int pos1 = getWidgetIndex(widget1);

        int pos2 = -1;
        if (m_friendLayout != nullptr)
            pos2 = m_friendLayout->getWidgetIndex(widget2);

        bool w1IsInThisLayout = false;
        bool w1IsInHFriendLayout = false;
        bool w1IsInVFriendLayout = false;

        bool w2IsInThisLayout = false;
        bool w2IsInHFriendLayout = false;
        bool w2IsInVFriendLayout = false;

        // Identify widget1
        findWidgetInLayouts(widget1,
                            w1IsInThisLayout,
                            w1IsInHFriendLayout,
                            w1IsInVFriendLayout);

        if (w1IsInHFriendLayout && m_friendLayout != nullptr)
        {
            pos1 = m_friendLayout->getWidgetIndex(widget1);
        }
        else if (w1IsInVFriendLayout && m_friendVLayout != nullptr)
        {
            pos1 = m_friendVLayout->getWidgetIndex(widget1);
        }

        // Identify widget2
        findWidgetInLayouts(widget2,
                            w2IsInThisLayout,
                            w2IsInHFriendLayout,
                            w2IsInVFriendLayout);

        if (w2IsInThisLayout)
        {
            pos2 = getWidgetIndex(widget2);
        }
        else if (w2IsInVFriendLayout && m_friendVLayout != nullptr)
        {
            pos2 = m_friendVLayout->getWidgetIndex(widget2);
        }

        if (pos1 < 0 || pos2 < 0)
            return;

        // This layout <-> Horizontal friend layout
        if (w1IsInThisLayout && w2IsInHFriendLayout && m_friendLayout != nullptr)
        {
            m_friendLayout->insertWidget(pos2, widget1);
            insertWidget(pos1, widget2);
            return;
        }

        if (w2IsInThisLayout && w1IsInHFriendLayout && m_friendLayout != nullptr)
        {
            insertWidget(pos2, widget1);
            m_friendLayout->insertWidget(pos1, widget2);
            return;
        }

        // This layout <-> Vertical friend layout
        if (w1IsInThisLayout && w2IsInVFriendLayout && m_friendVLayout != nullptr)
        {
            m_friendVLayout->insertWidget(pos2, widget1);
            insertWidget(pos1, widget2);
            return;
        }

        if (w2IsInThisLayout && w1IsInVFriendLayout && m_friendVLayout != nullptr)
        {
            insertWidget(pos2, widget1);
            m_friendVLayout->insertWidget(pos1, widget2);
            return;
        }

        // Horizontal friend <-> Vertical friend
        if (w1IsInHFriendLayout && w2IsInVFriendLayout &&
            m_friendLayout != nullptr && m_friendVLayout != nullptr)
        {
            m_friendVLayout->insertWidget(pos2, widget1);
            m_friendLayout->insertWidget(pos1, widget2);
            return;
        }

        if (w2IsInHFriendLayout && w1IsInVFriendLayout &&
            m_friendLayout != nullptr && m_friendVLayout != nullptr)
        {
            m_friendLayout->insertWidget(pos2, widget1);
            m_friendVLayout->insertWidget(pos1, widget2);
            return;
        }

        // Horizontal friend <-> Horizontal friend
        if (w1IsInHFriendLayout && w2IsInHFriendLayout && m_friendLayout != nullptr)
        {
            m_friendLayout->insertWidget(pos2, widget1);
            m_friendLayout->insertWidget(pos1, widget2);
            return;
        }

        // Vertical friend <-> Vertical friend
        if (w1IsInVFriendLayout && w2IsInVFriendLayout && m_friendVLayout != nullptr)
        {
            m_friendVLayout->insertWidget(pos2, widget1);
            m_friendVLayout->insertWidget(pos1, widget2);
            return;
        }

        // Same layout
        if (w1IsInThisLayout && w2IsInThisLayout)
        {
            insertWidget(pos2, widget1);
            insertWidget(pos1, widget2);
        }
    }

    // -----------------------------------------------------------------------------
    // Simple in-layout swap
    // -----------------------------------------------------------------------------

    void QQHBoxLayout::swapWidgets(QWidget* widget1, QWidget* widget2)
    {
        if (widget1 == widget2)
            return;

        int pos1 = getWidgetIndex(widget1);
        int pos2 = getWidgetIndex(widget2);

        if (pos1 < 0 || pos2 < 0)
            return;

        insertWidget(pos2, widget1);
        insertWidget(pos1, widget2);
    }

    // -----------------------------------------------------------------------------
    // Friend layouts
    // -----------------------------------------------------------------------------

    void QQHBoxLayout::setFriendLayout(QQHBoxLayout* friendLayout)
    {
        m_friendLayout = friendLayout;
    }

    void QQHBoxLayout::setFriendVLayout(QQVBoxLayout* friendVLayout)
    {
        m_friendVLayout = friendVLayout;
    }

    QMap<int, QWidget*> QQHBoxLayout::getChildrens() const
    {
        return m_childrens;
    }

    // -----------------------------------------------------------------------------
    // Helper: determine where a widget lives
    // -----------------------------------------------------------------------------

    void QQHBoxLayout::findWidgetInLayouts(QWidget* widget,
                                           bool& isInThisLayout,
                                           bool& isInHFriendLayout,
                                           bool& isInVFriendLayout)
    {
        isInThisLayout = false;
        isInHFriendLayout = false;
        isInVFriendLayout = false;

        if (getWidgetIndex(widget) > -1)
        {
            isInThisLayout = true;
        }
        else if (m_friendLayout != nullptr &&
                 m_friendLayout->getWidgetIndex(widget) > -1)
        {
            isInHFriendLayout = true;
        }
        else if (m_friendVLayout != nullptr &&
                 m_friendVLayout->getWidgetIndex(widget) > -1)
        {
            isInVFriendLayout = true;
        }
    }

} // namespace BasicWidgets
