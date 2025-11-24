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

#include "RotatableCheckButton.h"

#include <QPainter>
#include <QStyleOptionButton>
#include <QStylePainter>

namespace BasicWidgets
{
    RotatableCheckButton::RotatableCheckButton(Orientation orientation,
                                               SideBarSide side,
                                               QWidget* parent,
                                               bool isCheckable)
        : QPushButton(parent)
        , m_brush(QColor("#b6b6b6"))
        , m_checkedBrush(QColor("#f8bf36"))
        , m_highlitedBrush(QColor("#c9af36"))
        , m_pen(QColor(110, 110, 110))
        , m_checkedPen(QColor("#e0a108"), 3)
        , m_highlitedPen(QColor(0, 0, 255), 5)
        , m_backgroundBorderOffset(15)
        , m_hasSpecialBorders(true)
        , m_font(font())
        , m_TextXOffset(10)
        , m_TextYOffset(0)
        , m_isFocused(false)
    {
        setCheckable(isCheckable);
        SetOrientation(orientation);
        SetSide(side);
        setStyleSheet("background-color: transparent;");
        m_font.setPointSize(10);
        setCursor(Qt::ClosedHandCursor);
    }

    RotatableCheckButton::RotatableCheckButton(QWidget* parent, bool isCheckable)
        : BasicWidgets::RotatableCheckButton(Horizontal, LeftSide, parent, isCheckable)
    {
    }

    RotatableCheckButton::RotatableCheckButton(const QString& text,
                                               Orientation orientation, SideBarSide side,
                                               QWidget* parent,
                                               bool isCheckable)
        : RotatableCheckButton(orientation, side, parent, isCheckable)
    {
        SetText(text);
    }

    RotatableCheckButton::RotatableCheckButton(const QIcon& icon,
                                               const QString& text,
                                               Orientation orientation,
                                               SideBarSide side,
                                               QWidget* parent,
                                               bool isCheckable)
        : RotatableCheckButton(text, orientation, side, parent, isCheckable)
    {
        setIcon(icon);
    }

    QSize RotatableCheckButton::sizeHint() const
    {
        QSize sh = QPushButton::sizeHint();

        if (m_orientation != Horizontal)
        {
            sh.transpose();
        }

        return sh;
    }

    void RotatableCheckButton::resizeEvent(QResizeEvent* /*e*/)
    {
        ComputePolygon();
    }

    void RotatableCheckButton::paintEvent(QPaintEvent*)
    {
        QStylePainter painter(this);
        painter.setFont(m_font);
        QStyleOptionButton option;
        initStyleOption(&option);
        painter.setRenderHint(QPainter::Antialiasing);

        if (m_isFocused)
        {
            painter.setBrush(m_highlitedBrush);
            painter.setPen(m_highlitedPen);
        }
        else if (isChecked())
        {
            painter.setBrush(m_checkedBrush);
            painter.setPen(m_checkedPen);
        }
        else
        {
            painter.setBrush(m_brush);
            painter.setPen(m_pen);
        }
        if (m_hasSpecialBorders)
        {
            painter.drawPolygon(m_polygon);
        }
        else
        {
            painter.drawRect(rect());
        }
        if (m_orientation == VerticalTopToBottom)
        {
            painter.rotate(90);
            painter.translate(0, -1 * width());
            option.rect = option.rect.transposed();
        }
        else if (m_orientation == VerticalBottomToTop)
        {
            painter.rotate(-90);
            painter.translate(-1 * height(), 0);
            option.rect = option.rect.transposed();
        }
        QRect rect(m_TextXOffset, m_TextYOffset, height(), width());
        painter.setBrush(m_textBrush);
        if (m_isFocused)
        {
            painter.setPen(m_highlitedPen);
        }
        else
        {
            painter.setPen(m_textPen);
        }
        painter.drawText(rect, m_text);
        painter.drawControl(QStyle::CE_PushButton, option);
    }

    void RotatableCheckButton::enterEvent(QEnterEvent*)
    {
        m_isFocused = true;
    }

    void RotatableCheckButton::leaveEvent(QEvent*)
    {
        m_isFocused = false;
    }

    void RotatableCheckButton::ComputePolygon()
    {
        m_polygon.clear();
        if (m_orientation == VerticalBottomToTop)
        {
            if (m_side == LeftSide)
            {
                m_polygon << QPoint{0, 0};
                m_polygon << QPoint{width(), m_backgroundBorderOffset};
            }
            else
            {
                m_polygon << QPoint{0, m_backgroundBorderOffset};
                m_polygon << QPoint{width(), 0};
            }
            m_polygon << QPoint{width(), height()};
            m_polygon << QPoint{0, height()};
        }
        else if (m_orientation == VerticalTopToBottom)
        {
            m_polygon << QPoint{0, 0};
            m_polygon << QPoint{width(), 0};

            if (m_side == LeftSide)
            {
                m_polygon << QPoint{width(), height()};
                m_polygon << QPoint{0, height() - m_backgroundBorderOffset};
            }
            else
            {
                m_polygon << QPoint{width(), height() - m_backgroundBorderOffset};
                m_polygon << QPoint{0, height()};
            }
        }
        else
        {
            m_polygon << QPoint{0, 0};
            m_polygon << QPoint{width(), 0};
            m_polygon << QPoint{width(), height()};
            m_polygon << QPoint{0, height()};
        }
    }

    void RotatableCheckButton::setHighlitedPen(const QPen& highlitedPen)
    {
        m_highlitedPen = highlitedPen;
    }

    void RotatableCheckButton::setHighlitedBrush(const QBrush& highlitedBrush)
    {
        m_highlitedBrush = highlitedBrush;
    }

    void RotatableCheckButton::SetSide(const SideBarSide& side)
    {
        m_side = side;
        ComputePolygon();
        update();
    }

    void RotatableCheckButton::SetTextPen(const QPen& textPen)
    {
        m_textPen = textPen;
        update();
    }

    void RotatableCheckButton::SetTextBrush(const QBrush& textBrush)
    {
        m_textBrush = textBrush;
        update();
    }

    void RotatableCheckButton::SetHasSpecialBorders(bool hasSpecialBorders)
    {
        m_hasSpecialBorders = hasSpecialBorders;
        update();
    }

    void RotatableCheckButton::SetFont(const QFont& font)
    {
        m_font = font;
        update();
    }

    void RotatableCheckButton::SetCheckedPen(const QPen& checkedPen)
    {
        m_checkedPen = checkedPen;
        update();
    }

    void RotatableCheckButton::SetCheckedBrush(const QBrush& checkedBrush)
    {
        m_checkedBrush = checkedBrush;
        update();
    }

    void RotatableCheckButton::SetBackgroundBorderOffset(int backgroundBorderOffset)
    {
        m_backgroundBorderOffset = backgroundBorderOffset;
        update();
    }

    void RotatableCheckButton::SetPen(const QPen& pen)
    {
        m_pen = pen;
        update();
    }

    void RotatableCheckButton::SetBrush(const QBrush& brush)
    {
        m_brush = brush;
        update();
    }

    Orientation RotatableCheckButton::GetOrientation() const
    {
        return m_orientation;
    }

    void RotatableCheckButton::SetOrientation(const Orientation& orientation)
    {
        m_orientation = orientation;
        if (m_orientation == Horizontal)
        {
            setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        }
        else
        {
            setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
        }
        update();
    }

    void RotatableCheckButton::PermuteDimention()
    {
        auto w = width();
        auto h = height();
        setFixedSize(h, w);
    }

    QString RotatableCheckButton::GetText() const
    {
        return m_text;
    }

    void RotatableCheckButton::SetText(const QString& text)
    {
        m_text = text;
        update();
    }

    void RotatableCheckButton::SetTextYOffset(int TextYOffset)
    {
        m_TextYOffset = TextYOffset;
        update();
    }

    void RotatableCheckButton::SetTextXOffset(int TextXOffset)
    {
        m_TextXOffset = TextXOffset;
        update();
    }
} // namespace BasicWidgets
