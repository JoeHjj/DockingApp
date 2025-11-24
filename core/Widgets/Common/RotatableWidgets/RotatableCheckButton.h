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

#include <QPen>
#include <QPushButton>

namespace BasicWidgets
{
    class RotatableCheckButton : public QPushButton
    {
        Q_OBJECT
    public:
        explicit RotatableCheckButton(Orientation orientation = Horizontal,
                                      SideBarSide side = LeftSide,
                                      QWidget* parent = nullptr,
                                      bool isCheckable = true);

        explicit RotatableCheckButton(QWidget* parent = nullptr,
                                      bool isCheckable = true);
        explicit RotatableCheckButton(const QString& text,
                                      Orientation orientation = Horizontal,
                                      SideBarSide side = LeftSide,
                                      QWidget* parent = nullptr,
                                      bool isCheckable = true);
        explicit RotatableCheckButton(const QIcon& icon,
                                      const QString& text,
                                      Orientation orientation = Horizontal,
                                      SideBarSide side = LeftSide,
                                      QWidget* parent = nullptr,
                                      bool isCheckable = true);

        ~RotatableCheckButton() override = default;

        QSize sizeHint() const override;
        void resizeEvent(QResizeEvent* e) override;

        Orientation GetOrientation() const;
        void SetOrientation(const Orientation& orientation);
        void PermuteDimention();

        void SetBrush(const QBrush& brush);

        void SetPen(const QPen& pen);

        void SetBackgroundBorderOffset(int backgroundBorderOffset);

        void SetCheckedBrush(const QBrush& checkedBrush);

        void SetCheckedPen(const QPen& checkedPen);

        void SetFont(const QFont& font);

        void SetHasSpecialBorders(bool hasSpecialBorders);

        void SetTextXOffset(int TextOffset);

        void SetTextYOffset(int TextYOffset);

        void SetText(const QString& text);

        QString GetText() const;

        void SetTextBrush(const QBrush& textBrush);

        void SetTextPen(const QPen& textPen);

        void SetSide(const SideBarSide& side);

        void setHighlitedBrush(const QBrush& highlitedBrush);

        void setHighlitedPen(const QPen& highlitedPen);
        void setText(QString text)
        {
            SetText(text);
        };
        QString text() const
        {
            return GetText();
        };

    protected:
        void paintEvent(QPaintEvent* event) override;
        void enterEvent(QEnterEvent*) override;
        void leaveEvent(QEvent*) override;

    private:
        void ComputePolygon();

    private:
        Orientation m_orientation;
        SideBarSide m_side;
        QBrush m_brush;
        QBrush m_checkedBrush;
        QBrush m_textBrush;
        QBrush m_highlitedBrush;
        QPen m_textPen;
        QPen m_pen;
        QPen m_checkedPen;
        QPen m_highlitedPen;
        QPolygon m_polygon;
        int m_backgroundBorderOffset;
        bool m_hasSpecialBorders;
        QFont m_font;
        int m_TextXOffset;
        int m_TextYOffset;
        QString m_text;
        bool m_isFocused;
    };
} // namespace BasicWidgets
