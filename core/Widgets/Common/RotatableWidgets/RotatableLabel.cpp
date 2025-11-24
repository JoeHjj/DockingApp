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

#include "RotatableLabel.h"

#include <QDebug>
#include <QPainter>
#include <QResizeEvent>

namespace BasicWidgets
{
    RotatableLabel::RotatableLabel(Orientation orientation, QWidget* parent)
        : QWidget(parent)
        , m_brush{}
        , m_pen{}
        , m_backgroundBrush(QColor(160, 160, 160, 128))
        , m_backgroundPen(QColor(110, 110, 110), 3)
        , m_hasBackground(true)
        , m_font(font())
        , m_TextXOffset(5)
        , m_TextYOffset(0)
    {
        m_font.setPointSize(10);
        SetOrientation(orientation);
    }

    RotatableLabel::RotatableLabel(const QString& text, Orientation orientation, QWidget* parent)
        : RotatableLabel(orientation, parent)
    {
        m_text = text;
        update();
    }

    QSize RotatableLabel::sizeHint() const
    {
        QSize sh = QWidget::sizeHint();

        if (m_orientation != Horizontal)
        {
            sh.transpose();
        }

        return sh;
    }

    void RotatableLabel::resizeEvent(QResizeEvent* e)
    {
        emit SizeChanged(e->size());
        update();
        QWidget::resizeEvent(e);
    }

    void RotatableLabel::paintEvent(QPaintEvent*)
    {
        QPainter painter(this);

        painter.setBrush(m_backgroundBrush);
        painter.setPen(m_backgroundPen);
        painter.setRenderHint(QPainter::Antialiasing);
        // painter.setRenderHint(QPainter::HighQualityAntialiasing);
        // painter.setRenderHint(QPainter::NonCosmeticDefaultPen);
        if (m_hasBackground)
        {
            painter.drawRect(rect());
        }
        int w = width();
        int h = height();

        painter.setFont(m_font);
        painter.setBrush(m_brush);
        painter.setPen(m_pen);

        if (m_orientation == VerticalTopToBottom)
        {
            painter.rotate(90);
            painter.translate(0, -1 * width());
        }
        else if (m_orientation == VerticalBottomToTop)
        {
            painter.rotate(-90);
            painter.translate(-1 * height(), 0);
        }
        QRect rect(m_TextXOffset, m_TextYOffset, h, w);
        painter.drawText(rect, m_text);
    }

    QString RotatableLabel::GetText() const
    {
        return m_text;
    }

    void RotatableLabel::SetText(const QString& text)
    {
        m_text = text;
        update();
    }

    void RotatableLabel::SetTextYOffset(int TextYOffset)
    {
        m_TextYOffset = TextYOffset;
        update();
    }

    void RotatableLabel::SetTextXOffset(int TextXOffset)
    {
        m_TextXOffset = TextXOffset;
        update();
    }

    bool RotatableLabel::HasBackground() const
    {
        return m_hasBackground;
    }

    void RotatableLabel::SetHasBackground(bool hasBackground)
    {
        m_hasBackground = hasBackground;
        update();
    }

    void RotatableLabel::SetFont(const QFont& font)
    {
        m_font = font;
        update();
    }

    void RotatableLabel::SetBackgroundPen(const QPen& backgroundPen)
    {
        m_backgroundPen = backgroundPen;
        update();
    }

    void RotatableLabel::SetBackgroundBrush(const QBrush& backgroundBrush)
    {
        m_backgroundBrush = backgroundBrush;
        update();
    }

    void RotatableLabel::SetPen(const QPen& pen)
    {
        m_pen = pen;
        update();
    }

    void RotatableLabel::SetBrush(const QBrush& brush)
    {
        m_brush = brush;
        update();
    }

    Orientation RotatableLabel::GetOrientation() const
    {
        return m_orientation;
    }

    void RotatableLabel::SetOrientation(const Orientation& orientation)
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

    void RotatableLabel::PermuteDimention()
    {
        auto w = width();
        auto h = height();
        setFixedSize(h, w);
    }
} // namespace BasicWidgets
