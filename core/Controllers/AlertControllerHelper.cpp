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

#include "AlertControllerHelper.h"
#include "AlertController.h"

namespace BasicWidgets
{
    AlertControllerHelper::AlertControllerHelper() = default;

    AlertControllerHelper::~AlertControllerHelper() = default;

    void AlertControllerHelper::ongoingAlert(QString className, bool status, int level, QString message, QString info)
    {
        notifyNewStatus(qChecksum(qPrintable(className), strlen(qPrintable(className))), !status, message, info, level);
        notifyNewStatus(qChecksum(qPrintable(className), strlen(qPrintable(className))), status, message, info, level);
    }

    void AlertControllerHelper::onProgressBarAlert(QString className, bool status, int value, QString title)
    {
        notifyProgressBar(qChecksum(qPrintable(className), strlen(qPrintable(className))), status, value, title);
    }

    void AlertControllerHelper::notifyNewStatus(quint16 alertId, bool isAlertActive, QString message, QString info, int level)
    {
        bool alertValue = false;

        if (!mapAlert_.contains(alertId))
        {
            alertValue = false;
        }
        else
        {
            alertValue = mapAlert_.value(alertId);
        }

        if (alertValue != isAlertActive)
        {
            mapAlert_.insert(alertId, isAlertActive);

            if (isAlertActive)
            {
                emit sgnAddAlert(alertId, message, info, level);
            }
            else
            {
                emit sgnRemoveAlert(alertId);
                mapAlert_.remove(alertId);
            }
        }
    }

    void AlertControllerHelper::notifyProgressBar(quint16 alertId, bool isAlertActive, int value, QString title)
    {
        mapProgressBarAlert_.insert(alertId, isAlertActive);

        if (isAlertActive)
        {
            emit addProgressBarNotification(alertId, value, title);
        }
        else
        {
            emit removeProgressBarNotification(alertId);
            mapProgressBarAlert_.remove(alertId);
        }
    }

} // namespace BasicWidgets
