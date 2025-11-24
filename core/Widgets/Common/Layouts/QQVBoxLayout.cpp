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

#include "QQVBoxLayout.h"
#include "QQHBoxLayout.h"

#include <QDebug>
#include <QWidget>

namespace BasicWidgets
{

    QQVBoxLayout::QQVBoxLayout(QWidget* parent)
        : QVBoxLayout(parent)
        , m_friendLayout(nullptr)
        , m_friendHLayout(nullptr)
    {
        setContentsMargins(0, 0, 0, 0);
    }

    // -----------------------------------------------------------------------------
    // Basic child-management helpers
    // -----------------------------------------------------------------------------

    int QQVBoxLayout::childrensCount()
    {
        return m_childrens.size();
    }

    int QQVBoxLayout::getWidgetIndex(QWidget* widget)
    {
        if (!m_childrens.values().contains(widget))
            return -1;

        return m_childrens.key(widget);
    }

    QWidget* QQVBoxLayout::widgetAt(int index)
    {
        return m_childrens.value(index);
    }

    void QQVBoxLayout::addWidget(QWidget* widget)
    {
        const int index = m_childrens.size();
        QVBoxLayout::insertWidget(index, widget);
        m_childrens.insert(index, widget);
    }

    void QQVBoxLayout::removeWidget(QWidget* widget)
    {
        QVBoxLayout::removeWidget(widget);
        m_childrens.remove(m_childrens.key(widget));
    }

    void QQVBoxLayout::removeWidgetFromChildrens(QWidget* widget)
    {
        m_childrens.remove(m_childrens.key(widget));
    }

    void QQVBoxLayout::insertWidget(int index, QWidget* widget, int stretch, Qt::Alignment alignment)
    {
        QVBoxLayout::removeWidget(widget);
        m_childrens.insert(index, widget);
        QVBoxLayout::insertWidget(index, widget, stretch, alignment);
    }

    // -----------------------------------------------------------------------------
    // Swapping widgets across layouts
    // -----------------------------------------------------------------------------

    void QQVBoxLayout::swapWidgetsBetweenLayouts(QWidget* widget1, QWidget* widget2)
    {
        if (widget1 == widget2 || (m_friendLayout == nullptr && m_friendHLayout == nullptr))
            return;

        int pos1 = getWidgetIndex(widget1);
        int pos2 = -1;

        if (m_friendLayout != nullptr)
            pos2 = m_friendLayout->getWidgetIndex(widget2);

        // Flags for where each widget resides
        bool w1IsInThisLayout = false;
        bool w1IsInVFriendLayout = false;
        bool w1IsInHFriendLayout = false;

        bool w2IsInThisLayout = false;
        bool w2IsInVFriendLayout = false;
        bool w2IsInHFriendLayout = false;

        findWidgetInLayouts(widget1, w1IsInThisLayout, w1IsInVFriendLayout, w1IsInHFriendLayout);

        if (w1IsInVFriendLayout && m_friendLayout != nullptr)
            pos1 = m_friendLayout->getWidgetIndex(widget1);
        else if (w1IsInHFriendLayout && m_friendHLayout != nullptr)
            pos1 = m_friendHLayout->getWidgetIndex(widget1);

        findWidgetInLayouts(widget2, w2IsInThisLayout, w2IsInVFriendLayout, w2IsInHFriendLayout);

        if (w2IsInThisLayout)
            pos2 = getWidgetIndex(widget2);
        else if (w2IsInHFriendLayout && m_friendHLayout != nullptr)
            pos2 = m_friendHLayout->getWidgetIndex(widget2);

        if (pos1 < 0 || pos2 < 0)
            return;

        // Handle all swap cases

        // This layout with V-Friend layout
        if (w1IsInThisLayout && w2IsInVFriendLayout && m_friendLayout != nullptr)
        {
            m_friendLayout->insertWidget(pos2, widget1);
            insertWidget(pos1, widget2);
            return;
        }

        if (w2IsInThisLayout && w1IsInVFriendLayout && m_friendLayout != nullptr)
        {
            insertWidget(pos2, widget1);
            m_friendLayout->insertWidget(pos1, widget2);
            return;
        }

        // This layout with H-Friend layout
        if (w1IsInThisLayout && w2IsInHFriendLayout && m_friendHLayout != nullptr)
        {
            m_friendHLayout->insertWidget(pos2, widget1);
            insertWidget(pos1, widget2);
            return;
        }

        if (w2IsInThisLayout && w1IsInHFriendLayout && m_friendHLayout != nullptr)
        {
            insertWidget(pos2, widget1);
            m_friendHLayout->insertWidget(pos1, widget2);
            return;
        }

        // V-Friend with H-Friend
        if (w1IsInVFriendLayout && w2IsInHFriendLayout && m_friendLayout != nullptr && m_friendHLayout != nullptr)
        {
            m_friendHLayout->insertWidget(pos2, widget1);
            m_friendLayout->insertWidget(pos1, widget2);
            return;
        }

        if (w2IsInVFriendLayout && w1IsInHFriendLayout && m_friendLayout != nullptr && m_friendHLayout != nullptr)
        {
            m_friendLayout->insertWidget(pos2, widget1);
            m_friendHLayout->insertWidget(pos1, widget2);
            return;
        }

        // H-Friend with H-Friend
        if (w1IsInHFriendLayout && w2IsInHFriendLayout && m_friendHLayout != nullptr)
        {
            m_friendHLayout->insertWidget(pos2, widget1);
            m_friendHLayout->insertWidget(pos1, widget2);
            return;
        }

        // V-Friend with V-Friend
        if (w1IsInVFriendLayout && w2IsInVFriendLayout && m_friendLayout != nullptr)
        {
            m_friendLayout->insertWidget(pos2, widget1);
            m_friendLayout->insertWidget(pos1, widget2);
            return;
        }

        // Same layout (this)
        if (w1IsInThisLayout && w2IsInThisLayout)
        {
            insertWidget(pos2, widget1);
            insertWidget(pos1, widget2);
        }
    }

    // -----------------------------------------------------------------------------
    // Simple in-layout swap
    // -----------------------------------------------------------------------------

    void QQVBoxLayout::swapWidgets(QWidget* widget1, QWidget* widget2)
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

    void QQVBoxLayout::setFriendLayout(QQVBoxLayout* friendLayout)
    {
        m_friendLayout = friendLayout;
    }

    void QQVBoxLayout::setFriendHLayout(QQHBoxLayout* friendHLayout)
    {
        m_friendHLayout = friendHLayout;
    }

    QMap<int, QWidget*> QQVBoxLayout::getChildrens() const
    {
        return m_childrens;
    }

    // -----------------------------------------------------------------------------
    // Helper: determine where a widget lives
    // -----------------------------------------------------------------------------

    void QQVBoxLayout::findWidgetInLayouts(QWidget* widget,
                                           bool& isInThisLayout,
                                           bool& isInVFriendLayout,
                                           bool& isInHFriendLayout)
    {
        isInThisLayout = false;
        isInVFriendLayout = false;
        isInHFriendLayout = false;

        if (getWidgetIndex(widget) > -1)
            isInThisLayout = true;
        else if (m_friendLayout != nullptr && m_friendLayout->getWidgetIndex(widget) > -1)
            isInVFriendLayout = true;
        else if (m_friendHLayout != nullptr && m_friendHLayout->getWidgetIndex(widget) > -1)
            isInHFriendLayout = true;
    }

} // namespace BasicWidgets
