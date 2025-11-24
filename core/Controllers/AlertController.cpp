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

#include "AlertController.h"
#include "AlertControllerHelper.h"
#include "WidgetDisplayAlert.h"
#include "WidgetProgressbarNotification.h"
#include "Windows/WindowPanel.h"

namespace BasicWidgets
{
    AlertController::AlertController(WindowPanel* widget)
        : parent_(widget)
        , nbLowState_(0)
        , nbMediumState_(0)
        , nbHighState_(0)
        , closeAlertsCTimer_(new QTimer(this))
    {
        Q_ASSERT(widget);

        helper_ = new AlertControllerHelper;

        connect(widget, &WindowPanel::sgnOngoingAlert, helper_, &AlertControllerHelper::ongoingAlert);
        connect(widget, &WindowPanel::sgnProgressBarAlert, helper_, &AlertControllerHelper::onProgressBarAlert);

        connect(helper_, &AlertControllerHelper::sgnAddAlert, this, &AlertController::sgnAddAlert);
        connect(helper_, &AlertControllerHelper::sgnRemoveAlert, this, &AlertController::sgnRemoveAlert);

        connect(helper_, &AlertControllerHelper::addProgressBarNotification, this, &AlertController::addProgressBarNotification);
        connect(helper_, &AlertControllerHelper::removeProgressBarNotification, this, &AlertController::removeProgressBarNotification);

        hiddenAlerts_ = 0;

        connect(closeAlertsCTimer_, &QTimer::timeout,
                this, &AlertController::closeAlerts);

        closeAlertsCTimer_->setInterval(15000);

        adjustAllPosition();
    }

    AlertController::~AlertController() = default;

    void AlertController::sgnAddAlert(int alertId, QString messageAlert,
                                      QString infoAlert, int level)
    {
        int sizeBefore = listWidgetAlert_.size();

        addAlert(messageAlert);

        if (listWidgetAlert_.size() == (sizeBefore + 1))
        {
            listWidgetAlert_.last()->setAlertId(alertId);
            listWidgetAlert_.last()->setInfo(infoAlert);
            listWidgetAlert_.last()->setLevelAlert((LevelAlert)level);
        }
        if ((LevelAlert)level == HIGH)
        {
            if (!alertHigh_.contains(alertId))
                alertHigh_.push_back(alertId);
        }
        else if ((LevelAlert)level == MEDIUM)
        {
            if (!alertMedium_.contains(alertId))
                alertMedium_.push_back(alertId);
        }
        else if ((LevelAlert)level == LOW)
        {
            if (!alertLow_.contains(alertId))
                alertLow_.push_back(alertId);
        }
        else if ((LevelAlert)level == SUPERLOW)
        {
            alertsToClose_.push_back(alertId);
            if (!closeAlertsCTimer_->isActive())
            {
                closeAlertsCTimer_->start();
            }
        }
        this->updateCurrentLevel();
    }

    void AlertController::updateCurrentLevel()
    {
        if (!alertHigh_.isEmpty())
        {
            emit sgnOngoingAlert(HIGH);
        }
        else if (!alertMedium_.isEmpty())
        {
            emit sgnOngoingAlert(MEDIUM);
        }
        else if (!alertLow_.isEmpty())
        {
            emit sgnOngoingAlert(LOW);
        }
        else
        {
            emit sgnOngoingAlert(NOALERT);
        }
    }

    void AlertController::sgnRemoveAlert(int alertId)
    {
        if (alertHigh_.contains(alertId))
        {
            alertHigh_.removeOne(alertId);
        }
        else if (alertMedium_.contains(alertId))
        {
            alertMedium_.removeOne(alertId);
        }
        else if (alertLow_.contains(alertId))
        {
            alertLow_.removeOne(alertId);
        }
        for (int i = 0; i < listWidgetAlert_.size(); i++)
        {
            if (listWidgetAlert_.at(i) != NULL)
            {
                if (listWidgetAlert_.at(i)->alertId() == alertId)
                {
                    this->updateCurrentLevel();
                    this->removeAlert(i);
                    return;
                }
            }
        }
    }

    void AlertController::addAlert(QString name)
    {
        int index = listWidgetAlert_.size() /* - hiddenAlerts_*/;
        if (!alertsFlags_.values().contains(name))
        {
            alertsFlags_.insert(index, name);
        }
        else
        {
            return;
        }
        auto* tmpWidget = new WidgetDisplayAlert(parent_);

        if (!tmpWidget)
            return;

        tmpWidget->setAlertMessage(name);
        tmpWidget->setIndex(index);

        connect(tmpWidget, SIGNAL(closeAlert(int)),
                this, SLOT(closeAlert(int)));

        listWidgetAlert_.append(tmpWidget);

        this->adjustAllPosition();
    }

    void AlertController::closeAlert(int index)
    {
        removeAlert(index);
    }

    void AlertController::reset()
    {
        alertsToClose_.clear();
        nbHighState_ = 0;
        nbLowState_ = 0;
        nbMediumState_ = 0;
    }

    void AlertController::removeAlert(int index)
    {
        if (index >= 0 && index < listWidgetAlert_.size())
        {
            if (listWidgetAlert_.at(index) != nullptr)
            {
                disconnect(listWidgetAlert_.at(index), SIGNAL(closeAlert(int)),
                           this, SLOT(closeAlert(int)));

                delete listWidgetAlert_.at(index);

                listWidgetAlert_.removeAt(index);
                alertsFlags_.remove(index);
            }
            for (int i = index; i < listWidgetAlert_.size(); i++)
            {
                if (listWidgetAlert_.at(i))
                {
                    listWidgetAlert_.at(i)->setIndex(
                        listWidgetAlert_.at(i)->index() - 1);
                    alertsFlags_.insert(i, alertsFlags_.value(i + 1));
                }
            }
            alertsFlags_.remove(alertsFlags_.size() - 1);

            this->adjustAllPosition();
        }
    }

    void AlertController::adjustAllPosition()
    {
        foreach (auto* widget, listWidgetAlert_)
        {
            widget->adjustPosition();
            widget->raise();
        }
        foreach (auto* widget, progressBarFlags_.values())
        {
            widget->adjustPosition();
            widget->raise();
        }
    }

    bool AlertController::eventFilter(QObject* obj, QEvent* event)
    {
        if (event->type() == QEvent::Resize)
        {
            this->adjustAllPosition();
            return false;
        }
        return QObject::eventFilter(obj, event);
    }

    void AlertController::onSwitchedViews()
    {
        QTimer::singleShot(200, this, SLOT(adjustAllPosition()));
    }

    void AlertController::closeAlerts()
    {
        if (alertsToClose_.isEmpty())
        {
            closeAlertsCTimer_->stop();
            this->updateCurrentLevel();

            return;
        }

        for (int i = 0; i < listWidgetAlert_.size(); i++)
        {
            if (listWidgetAlert_.at(i) != NULL)
            {
                if (listWidgetAlert_.at(i)->alertId() == alertsToClose_.first())
                {
                    listWidgetAlert_.at(i)->pushButton_close->click();
                }
            }
        }
        alertsToClose_.remove(0);
    }

    void AlertController::addProgressBarNotification(int id, int value, QString title)
    {
        if (progressBarFlags_.contains(id))
        {
            updateProgressBarNotificationInfos(id, value, title);
            return;
        }
        int index = progressBarFlags_.size() /* - hiddenAlerts_*/;
        auto* tmpWidget = new WidgetProgressbarNotification(parent_);

        progressBarFlags_.insert(id, tmpWidget);

        tmpWidget->setAlertMessage(title);
        tmpWidget->setValue(value);
        tmpWidget->setIndex(index);
        tmpWidget->setAlertId(id);

        this->adjustAllPosition();
    }

    void AlertController::updateProgressBarNotificationInfos(int id, int value, QString title)
    {
        if (progressBarFlags_.contains(id))
        {
            progressBarFlags_.value(id)->setValue(value);
            progressBarFlags_.value(id)->setAlertMessage(title);
        }
    }

    void AlertController::removeProgressBarNotification(int id)
    {
        auto index = 0;
        if (progressBarFlags_.contains(id))
        {
            if (progressBarFlags_.value(id) != nullptr)
            {
                index = progressBarFlags_.value(id)->index();
                delete progressBarFlags_.value(id);

                progressBarFlags_.remove(id);
            }

            foreach (auto var, progressBarFlags_.values())
            {
                if (var && var->index() > index)
                {
                    var->setIndex(var->index() - 1);
                }
            }
            this->adjustAllPosition();
        }
    }

    void AlertController::setHiddenAlerts(int hiddenAlerts)
    {
        hiddenAlerts_ = hiddenAlerts;
    }
} // namespace BasicWidgets
