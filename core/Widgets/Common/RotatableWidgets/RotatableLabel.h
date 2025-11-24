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

#include "Globalg.h"

#include <QFont>
#include <QPen>
#include <QWidget>

namespace BasicWidgets
{
    class RotatableLabel : public QWidget
    {
        Q_OBJECT
    public:
        explicit RotatableLabel(Orientation orientation = Horizontal, QWidget* parent = nullptr);
        explicit RotatableLabel(const QString& text, Orientation orientation = Horizontal, QWidget* parent = nullptr);

        ~RotatableLabel() override = default;

        QSize sizeHint() const override;
        void resizeEvent(QResizeEvent* e) override;

        Orientation GetOrientation() const;
        void SetOrientation(const Orientation& orientation);
        void PermuteDimention();

        void SetBrush(const QBrush& brush);

        void SetPen(const QPen& pen);

        void SetBackgroundBrush(const QBrush& backgroundBrush);

        void SetBackgroundPen(const QPen& backgroundPen);

        void SetFont(const QFont& font);

        bool HasBackground() const;
        void SetHasBackground(bool hasBackground);

        void SetTextXOffset(int TextOffset);

        void SetTextYOffset(int TextYOffset);

        void SetText(const QString& text);

        QString GetText() const;

    signals:
        void SizeChanged(QSize size);

    protected:
        void paintEvent(QPaintEvent* event) override;

    private:
        Orientation m_orientation = Horizontal;
        QBrush m_brush;
        QPen m_pen;
        QBrush m_backgroundBrush;
        QPen m_backgroundPen;
        bool m_hasBackground;
        QFont m_font;
        int m_TextXOffset;
        int m_TextYOffset;
        QString m_text;
    };
} // namespace BasicWidgets
