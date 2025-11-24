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

#include "ElidedLabel.h"
#include "Globalg.h"

#include <QPainter>

namespace BasicWidgets
{
    ElidedLabel::ElidedLabel(QString text, QWidget* parent)
        : ElidedLabel(parent)
    {
        setText(text);
    }

    ElidedLabel::ElidedLabel(QWidget* parent)
        : QLabel(parent)
        , m_level(0)
        , m_isAlertLabel(false)
    {
        setMouseTracking(true);
    }

    void ElidedLabel::setText(const QString& newText)
    {
        content = newText;
        setToolTip(newText);
        update();
    }

    void ElidedLabel::enterEvent(QEnterEvent* event)
    {
        this->setColorHoverAlert();
        QWidget::enterEvent(event);
    }

    void ElidedLabel::leaveEvent(QEvent* event)
    {
        this->setColorAlert();
        QWidget::leaveEvent(event);
    }

    void ElidedLabel::paintEvent(QPaintEvent* event)
    {
        QLabel::paintEvent(event);

        QPainter painter(this);
        QFontMetrics fontMetrics = painter.fontMetrics();

        QString elidedLine = fontMetrics.elidedText(content, Qt::ElideRight, width());
        painter.drawText(QPoint(0, fontMetrics.ascent()), elidedLine);
    }

    int ElidedLabel::level() const
    {
        return m_level;
    }

    void ElidedLabel::setLevel(int level)
    {
        m_level = level;
        this->setColorAlert();
    }

    bool ElidedLabel::isAlertLabel() const
    {
        return m_isAlertLabel;
    }

    void ElidedLabel::setIsAlertLabel(bool isAlertLabel)
    {
        m_isAlertLabel = isAlertLabel;
        this->setColorAlert();
    }

    void ElidedLabel::setColorHoverAlert()
    {
        if (!m_isAlertLabel)
        {
            return;
        }
        if (m_level == MEDIUM)
        {
            setStyleSheet(" background-color: rgba(206,90,0,150); color:rgb(110,110,110);");
        }
        else if (m_level == LOW)
        {
            setStyleSheet(" background-color: rgba(225,185,0,150); color:rgb(110,110,110);");
        }
        else if (m_level == SUPERLOW)
        {
            setStyleSheet(" background-color: rgba(22,184,0,150); color:rgb(110,110,110);");
        }
        else if (m_level == HIGHWITHOUTFLASH)
        {
            setStyleSheet(" background-color: rgba(225,0,0,150); color:rgb(110,110,110);");
        }
        else
        {
            setStyleSheet(" background-color: rgba(225,0,0,150); color:rgb(110,110,110);"); // HIGH
        }
    }

    void ElidedLabel::setColorAlert()
    {
        if (!m_isAlertLabel)
        {
            return;
        }
        if (m_level == MEDIUM)
        {
            setStyleSheet(" background-color: rgba(236,120,0,150); color:white;");
        }
        else if (m_level == LOW)
        {
            setStyleSheet(" background-color: rgba(255, 215, 0,150); color:white;");
        }
        else if (m_level == SUPERLOW)
        {
            setStyleSheet(" background-color: rgba(0, 255, 0,150); color:white;");
        }
        else
        {
            setStyleSheet(" background-color: rgba(255,0,0,150); color:white;"); // HIGH
        }
    }

} // namespace BasicWidgets
