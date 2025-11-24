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

#include <QFrame>
#include <QLabel>

namespace BasicWidgets
{
    class QQHBoxLayout;
    class DraggableContainer : public QFrame
    {
        Q_OBJECT

    public:
        explicit DraggableContainer(QString objectName, QWidget* parent = nullptr, QString mimeType = "qapplication/dragableContainer");
        ~DraggableContainer() override = default;

        void setContainer(QWidget* container);

        void setMimeType(const QString& mimeType);

        QQHBoxLayout* getLayout() const;

        bool m_isDragging;

    protected:
        void mousePressEvent(QMouseEvent* event) override;
        void mouseReleaseEvent(QMouseEvent* event) override;
        void mouseMoveEvent(QMouseEvent* event) override;

        void enterEvent(QEnterEvent*) override;
        void leaveEvent(QEvent*) override;

        void dropEvent(QDropEvent* event) override;
        void dragEnterEvent(QDragEnterEvent* event) override;
        void dragLeaveEvent(QDragLeaveEvent* event) override;
        virtual void paintEvent(QPaintEvent* event) override;

    private:
        QPoint dragStartPosition;
        QLabel label;
        QQHBoxLayout* m_layout;
        QWidget* m_container;
        QString m_mimeType;

        bool m_isHighlited;
    };
} // namespace BasicWidgets
