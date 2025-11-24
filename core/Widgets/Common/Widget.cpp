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

#include "Widget.h"

Widget::Widget(QWidget* parent)
    : QWidget(parent)
    , controlsPage_(new QWidget(this))
    , mainGotEvent_(true)
    , parentWidget_(nullptr)
{
    setMouseTracking(true);
    setAttribute(Qt::WA_Hover, true);
    setCursor(Qt::PointingHandCursor);
}

void
Widget::initializeControlsPage()
{
    Q_ASSERT(controlsPage_);
    controlsPage_->setObjectName("Controls Page");

    controlsPage_->setFocusPolicy(Qt::StrongFocus);
    controlsPage_->setFocusProxy(mainWidget_);

    new QGridLayout{controlsPage_};

    controlsPage_->setMouseTracking(true);
    controlsPage_->installEventFilter(this);
    controlsPage_->layout()->setContentsMargins(0, 0, 0, 0);
}

QWidget*
Widget::controlsPage() const
{
    return controlsPage_;
}

void
Widget::addWidget(QWidget* value)
{
    layout_->addWidget(value);
    mainWidget_ = value;
    mainWidget_->setVisible(true);
}
void
Widget::removeWidget(QWidget* value)
{
    layout_->removeWidget(value);
    value->setVisible(true);
    mainWidget_ = nullptr;
}
void
Widget::setMainWidget(QWidget* value)
{
    mainWidget_ = value;
    mainWidget_->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    layout_ = new QStackedLayout{this};
    initializeControlsPage();

    layout_->setStackingMode(QStackedLayout::StackAll);

    layout_->addWidget(controlsPage_);

    layout_->addWidget(mainWidget_);

    layout_->setCurrentWidget(controlsPage_);
}

void
Widget::enterEvent(QEnterEvent* event)
{
    emit mouseEntered();
    QWidget::enterEvent(event);
}

void
Widget::leaveEvent(QEvent* event)
{
    emit mouseExited();
    QWidget::leaveEvent(event);
}

bool
Widget::eventFilter(QObject* watched, QEvent* e)
{
    Q_ASSERT(watched == controlsPage_);
    const auto type = e->type();
    if (type == QEvent::MouseButtonPress)
    {
        auto mouseEvent = static_cast<QMouseEvent*>(e);
        if (mouseEvent->button() == Qt::LeftButton)
        {
            emit mouseClicked();
            emit mouseClickedAt(mouseEvent->x(), mouseEvent->y());
        }
    }

    if (type == QEvent::MouseButtonPress || type == QEvent::MouseButtonDblClick || type == QEvent::MouseButtonRelease || type == QEvent::MouseMove || type == QEvent::Wheel || type == QEvent::ToolTip || type == QEvent::WhatsThis || type == QEvent::WhatsThisClicked || type == QEvent::ContextMenu || type == QEvent::KeyPress || type == QEvent::KeyRelease || type == QEvent::FocusIn || type == QEvent::FocusOut || type == QEvent::FocusAboutToChange || type == QEvent::Enter || type == QEvent::Leave)
    {
        auto* const child = controlsPage_->childAt(
            controlsPage_->mapFromGlobal(QCursor::pos()));
        if (!child)
        {
            if (mainWidget_)
            {
                if (mainGotEvent_)
                {
                    if (type == QEvent::MouseButtonPress || type == QEvent::MouseButtonDblClick || type == QEvent::MouseButtonRelease || type == QEvent::MouseMove)
                    {
                        auto* const mouseEvent = static_cast<QMouseEvent*>(e);
                        const auto screenPos = mouseEvent->globalPos();
                        const auto mainWidgPos = mainWidget_->mapFromGlobal(screenPos);
                        QMouseEvent translatedEvent{mouseEvent->type(),
                                                    mainWidgPos,
                                                    screenPos,
                                                    mouseEvent->button(),
                                                    mouseEvent->buttons(),
                                                    mouseEvent->modifiers()};
                        QApplication::sendEvent(mainWidget_, &translatedEvent);
                        e->setAccepted(translatedEvent.isAccepted());
                        return true;
                    } /*else if (type == QEvent::Wheel) {
                        auto* const wheelEvent = static_cast<QWheelEvent*>(e);
                        const auto screenPos = wheelEvent->position();
                        const auto mainWidgPos = mainWidget_->mapFromGlobal(screenPos);
                        QWheelEvent translatedEvent{mainWidgPos,
                                    screenPos,
                                    wheelEvent->pixelDelta(),
                                    wheelEvent->angleDelta(),
                                    0,
                                    Qt::Horizontal,
                                    wheelEvent->buttons(),
                                    wheelEvent->modifiers()};
                        QApplication::sendEvent(mainWidget_, &translatedEvent);
                        e->setAccepted(translatedEvent.isAccepted());
                        return true;
                    }*/
                    else if (type == QEvent::ToolTip || type == QEvent::WhatsThis || type == QEvent::WhatsThisClicked)
                    {
                        auto* const helpEvent = static_cast<QHelpEvent*>(e);
                        const auto screenPos = helpEvent->globalPos();
                        const auto mainWidgPos = mainWidget_->mapFromGlobal(screenPos);
                        QHelpEvent translatedEvent{helpEvent->type(), mainWidgPos,
                                                   screenPos};
                        QApplication::sendEvent(mainWidget_, &translatedEvent);
                        e->setAccepted(translatedEvent.isAccepted());
                        return true;
                    }
                    else if (type == QEvent::ContextMenu)
                    {
                        auto* const contextMenuEvent = static_cast<QContextMenuEvent*>(e);
                        const auto screenPos = contextMenuEvent->globalPos();
                        const auto mainWidgPos = mainWidget_->mapFromGlobal(screenPos);
                        QContextMenuEvent translatedEvent{
                            contextMenuEvent->reason(), mainWidgPos, screenPos,
                            contextMenuEvent->modifiers()};
                        QApplication::sendEvent(mainWidget_, &translatedEvent);
                        e->setAccepted(translatedEvent.isAccepted());
                        return true;
                    }
                    else if (type == QEvent::ShortcutOverride || type == QEvent::KeyPress || type == QEvent::KeyRelease || type == QEvent::FocusIn || type == QEvent::FocusOut || type == QEvent::FocusAboutToChange || type == QEvent::Leave)
                    {
                        QApplication::sendEvent(mainWidget_, e);
                        return true;
                    }
                    else if (type == QEvent::Enter)
                    {
                        auto* const enterEvent = static_cast<QEnterEvent*>(e);
                        const auto screenPos = enterEvent->globalPos();
                        const auto mainWidgPos = mainWidget_->mapFromGlobal(screenPos);
                        QEnterEvent translatedEvent{
                            mainWidgPos, enterEvent->windowPos(), screenPos};
                        Q_UNUSED(translatedEvent);
                        QApplication::sendEvent(mainWidget_, e);
                        return true;
                    }
                }
                else
                {
                    auto* const child = controlsPage_->childAt(
                        controlsPage_->mapFromGlobal(QCursor::pos()));
                    if (!child)
                    {
                        auto* const target = parentWidget_;
                        if (target)
                        {
                            // note tho cursor global pos may differ from event
                            // global pos (when defined) since the underlying
                            // platform (noticeably X11) may send event
                            // asynchronously and the cursor may have moved since
                            // the event was created...
                            if (type == QEvent::MouseButtonPress || type == QEvent::MouseButtonDblClick || type == QEvent::MouseButtonRelease || type == QEvent::MouseMove)
                            {
                                auto* const mouseEvent = static_cast<QMouseEvent*>(e);
                                const auto screenPos = mouseEvent->globalPos();
                                const auto mainWidgPos = target->mapFromGlobal(screenPos);
                                QMouseEvent translatedEvent{mouseEvent->type(),
                                                            mainWidgPos,
                                                            screenPos,
                                                            mouseEvent->button(),
                                                            mouseEvent->buttons(),
                                                            mouseEvent->modifiers()};
                                QApplication::sendEvent(target, &translatedEvent);
                                e->setAccepted(translatedEvent.isAccepted());
                                return true;
                            } /* else if (type == QEvent::Wheel) {
                                 auto* const wheelEvent = static_cast<QWheelEvent*>(e);
                                 const auto screenPos = wheelEvent->globalPos();
                                 const auto mainWidgPos = target->mapFromGlobal(screenPos);
                                 QWheelEvent translatedEvent{mainWidgPos,
                                                             screenPos,
                                                             wheelEvent->pixelDelta(),
                                                             wheelEvent->angleDelta(),
                                                             0,
                                                             Qt::Horizontal,
                                                             wheelEvent->buttons(),
                                                             wheelEvent->modifiers()};
                                 QApplication::sendEvent(target, &translatedEvent);
                                 e->setAccepted(translatedEvent.isAccepted());
                                 return true;
                             } */
                            else if (type == QEvent::ToolTip || type == QEvent::WhatsThis || type == QEvent::WhatsThisClicked)
                            {
                                auto* const helpEvent = static_cast<QHelpEvent*>(e);
                                const auto screenPos = helpEvent->globalPos();
                                const auto mainWidgPos = target->mapFromGlobal(screenPos);
                                QHelpEvent translatedEvent{helpEvent->type(), mainWidgPos,
                                                           screenPos};
                                QApplication::sendEvent(target, &translatedEvent);
                                e->setAccepted(translatedEvent.isAccepted());
                                return true;
                            }
                            else if (type == QEvent::ContextMenu)
                            {
                                auto* const contextMenuEvent = static_cast<QContextMenuEvent*>(e);
                                const auto screenPos = contextMenuEvent->globalPos();
                                const auto mainWidgPos = target->mapFromGlobal(screenPos);
                                QContextMenuEvent translatedEvent{
                                    contextMenuEvent->reason(), mainWidgPos, screenPos,
                                    contextMenuEvent->modifiers()};
                                QApplication::sendEvent(target, &translatedEvent);
                                e->setAccepted(translatedEvent.isAccepted());
                                return true;
                            }
                            else if (type == QEvent::ShortcutOverride || type == QEvent::KeyPress || type == QEvent::KeyRelease || type == QEvent::FocusIn || type == QEvent::FocusOut || type == QEvent::FocusAboutToChange || type == QEvent::Leave)
                            {
                                QApplication::sendEvent(target, e);
                                return true;
                            }
                            else if (type == QEvent::Enter)
                            {
                                auto* const enterEvent = static_cast<QEnterEvent*>(e);
                                const auto screenPos = enterEvent->globalPos();
                                const auto mainWidgPos = target->mapFromGlobal(screenPos);
                                QEnterEvent translatedEvent{
                                    mainWidgPos, enterEvent->windowPos(), screenPos};
                                Q_UNUSED(translatedEvent);
                                QApplication::sendEvent(target, e);
                                return true;
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}

void
Widget::setParentWidget(QWidget* parentWidget)
{
    parentWidget_ = parentWidget;
    if (parentWidget_ != nullptr)
        mainGotEvent_ = false;
    else
        mainGotEvent_ = true;
}
