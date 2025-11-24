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

#include "AnimatedWidget.h"

AnimatedWidget::AnimatedWidget(QWidget* parent)
    : QFrame(parent)
{
    hidingDuration_ = 400;
    showingDuration_ = 400;

    customAnimation_ = false;
    opacity_ = 1;

    animationDirection_ = ANIMATION::LEFTTORIGHT;

    opacityEffect_ = new QGraphicsOpacityEffect(this);
    opacityEffect_->setOpacity(opacity_);
    setGraphicsEffect(opacityEffect_);

    showAnimation_ = new QPropertyAnimation(this, "pos");
    showAnimation_->setDuration(showingDuration_);

    hideAnimation_ = new QPropertyAnimation(this, "pos");
    hideAnimation_->setDuration(hidingDuration_);

    connect(showAnimation_, &QPropertyAnimation::finished, this, &AnimatedWidget::showAnimationFinished);
    connect(hideAnimation_, &QPropertyAnimation::finished, this, &AnimatedWidget::hideAnimationFinished);
}

void
AnimatedWidget::setOpacity(float newOpacity)
{
    opacity_ = newOpacity;
    opacityEffect_->setOpacity(opacity_);
}

void
AnimatedWidget::showAnimationFinished()
{
    QWidget::setVisible(true);
    emit showingFinished();
}

void
AnimatedWidget::hideAnimationFinished()
{
    QWidget::setVisible(false);
    emit hidingFinished();
}

void
AnimatedWidget::setCustomAnimation(bool customAnimation)
{
    customAnimation_ = customAnimation;
}

void
AnimatedWidget::setStart(const QPoint& start)
{
    start_ = start;
}

void
AnimatedWidget::setEnd(const QPoint& end)
{
    end_ = end;
}

void
AnimatedWidget::setAnimationDirection(ANIMATION::ENTERINGDIRECTION newAnimationDirection)
{
    animationDirection_ = newAnimationDirection;
}

void
AnimatedWidget::setHidingDuration(int newHidingDuration)
{
    hidingDuration_ = newHidingDuration;
    hideAnimation_->setDuration(hidingDuration_);
}

void
AnimatedWidget::setShowingDuration(int newShowingDuration)
{
    showingDuration_ = newShowingDuration;
    showAnimation_->setDuration(showingDuration_);
}

void
AnimatedWidget::setVisible(bool value)
{
    if (!isVisible())
    {
        QWidget::setVisible(true);
    }

    QPoint point1;
    QPoint point2;
    if (customAnimation_ == false)
    {
        switch (animationDirection_)
        {
            case ANIMATION::LEFTTORIGHT:
                point1 = QPoint(-width(), 0);
                point2 = QPoint(0, 0);
                break;
            case ANIMATION::RIGHTTOLEFT:
                point2 = QPoint(-width(), 0);
                point1 = QPoint(0, 0);
                break;
            case ANIMATION::UPTODOWN:
                point1 = QPoint(0, 0);
                point2 = QPoint(0, height());
                break;
            case ANIMATION::DOWNTOUP:
                point1 = QPoint(0, height());
                point2 = QPoint(0, 0);
                break;
        }
    }
    else
    {
        point1 = start_;
        point2 = end_;
    }

    if (value == true)
    {
        showAnimation_->setStartValue(point1);
        showAnimation_->setEndValue(point2);

        showAnimation_->start();
    }
    else
    {
        hideAnimation_->setStartValue(point2);
        hideAnimation_->setEndValue(point1);

        hideAnimation_->start();
    }
}
