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

#include "DraggableContainer.h"
#include "Globalg.h"
#include "IDockingContainer.h"
#include "Layouts/QQHBoxLayout.h"

#include <QApplication>
#include <QDebug>
#include <QDrag>
#include <QMimeData>
#include <QMouseEvent>
#include <QPainter>
#include <QPen>

namespace BasicWidgets
{
    DraggableContainer::DraggableContainer(QString objectName, QWidget* parent, QString mimeType)
        : QFrame(parent)
    {
        setObjectName(objectName);
        setMimeType(mimeType);
        setFrameShape(QFrame::StyledPanel);
        setFrameShadow(QFrame::Raised);
        setAcceptDrops(true);
        setCursor(Qt::ClosedHandCursor);
        setMouseTracking(true);
        m_isHighlited = false;
        m_isDragging = false;

        m_layout = new QQHBoxLayout;
        setLayout(m_layout);
        m_layout->setContentsMargins(0, 0, 0, 0);

        QFont font;
        font.setBold(true);
        font.setPixelSize(28);
        m_container = nullptr;
    }

    void DraggableContainer::mousePressEvent(QMouseEvent* event)
    {
        if (event->button() == Qt::LeftButton)
        {
            dragStartPosition = event->pos();
            //        m_isDragging = true;
        }
    }

    void DraggableContainer::mouseReleaseEvent(QMouseEvent* event)
    {
        if (event->button() == Qt::LeftButton)
        {
            dragStartPosition = event->pos();
            //        m_isDragging = false;
        }
    }

    void DraggableContainer::mouseMoveEvent(QMouseEvent* event)
    {
        if (!(event->buttons() & Qt::LeftButton))
        {
            return;
        }
        if ((event->pos() - dragStartPosition).manhattanLength() < QApplication::startDragDistance())
        {
            return;
        }

        QDrag* drag = new QDrag(this);
        QMimeData* mimeData = new QMimeData;
        const QByteArray data(QString::number((quintptr)this).toLatin1());
        mimeData->setData(m_mimeType, data);
        drag->setMimeData(mimeData);
        drag->setPixmap(grab());
        drag->setHotSpot(event->pos());
        drag->exec();
    }

    void DraggableContainer::enterEvent(QEnterEvent*)
    {
        m_isHighlited = true;
        update();
    }

    void DraggableContainer::leaveEvent(QEvent*)
    {
        m_isHighlited = false;
        m_isDragging = false;

        update();
    }

    void DraggableContainer::dragEnterEvent(QDragEnterEvent* event)
    {
        QWidget::dragEnterEvent(event);
        m_isDragging = true;

        if (event->mimeData()->hasFormat(m_mimeType))
        {
            event->accept();
        }
        else
        {
            event->ignore();
        }
    }

    void DraggableContainer::dragLeaveEvent(QDragLeaveEvent* /*event*/)
    {
        m_isDragging = false;
        m_isHighlited = false;
    }

    void DraggableContainer::paintEvent(QPaintEvent* event)
    {
        QPen pen;
        QPainter painter(this);
        if (m_isDragging)
        {
            pen = QPen(Qt::green, 10);
        }

        if (m_isHighlited)
        {
            pen = QPen(Qt::red, 10);
        }
        painter.setPen(pen);
        painter.drawRect(rect());
        QWidget::paintEvent(event);
    }

    QQHBoxLayout* DraggableContainer::getLayout() const
    {
        return m_layout;
    }

    void DraggableContainer::setMimeType(const QString& mimeType)
    {
        m_mimeType = mimeType;
    }

    void DraggableContainer::setContainer(QWidget* container)
    {
        m_container = container;
    }

    void DraggableContainer::dropEvent(QDropEvent* event)
    {
        m_isDragging = false;

        if (m_container)
        {
            const QByteArray data = event->mimeData()->data(m_mimeType);
            auto droppedWidget = (QWidget*)(data.toULongLong());

            if (auto widg = dynamic_cast<DraggableContainer*>(droppedWidget))
            {
                widg->m_isDragging = false;
            }

            auto container = dynamic_cast<IDockingContainer*>(m_container);
            if (container)
            {
                container->droped(this, droppedWidget, mapToParent(event->pos()));
            }
        }
        QWidget::dropEvent(event);
    }
} // namespace BasicWidgets
