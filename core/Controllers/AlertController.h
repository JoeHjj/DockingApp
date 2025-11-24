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

#include <QMap>
#include <QObject>
#include <QPointer>
#include <QTimer>
#include <QWidget>

namespace BasicWidgets
{
    class WindowPanel;
    class AlertControllerHelper;
    class WidgetProgressbarNotification;
    class WidgetDisplayAlert;

    class AlertController : public QObject
    {
        Q_OBJECT

    public:
        explicit AlertController(WindowPanel* widget);
        ~AlertController() override;
        void addAlert(QString name);
        void removeAlert(int index);
        void setHiddenAlerts(int hiddenAlerts);

    public slots:
        void adjustAllPosition();
        void onSwitchedViews();

    signals:
        void sgnOngoingAlert(int);

    protected:
        bool eventFilter(QObject* obj, QEvent* event);

    private:
        void updateCurrentLevel();

    private slots:
        void closeAlert(int index);
        void reset();
        void sgnAddAlert(int alertId, QString messageAlert, QString infoAlert,
                         int level);
        void sgnRemoveAlert(int alertId);
        void closeAlerts();

        void addProgressBarNotification(int id, int value, QString title);
        void updateProgressBarNotificationInfos(int id, int value, QString title);
        void removeProgressBarNotification(int id);

    private:
        QList<WidgetDisplayAlert*> listWidgetAlert_;

        QMap<int, QString> alertsFlags_;
        QMap<int, WidgetProgressbarNotification*> progressBarFlags_;

        QWidget* parent_;

        QVector<int> alertLow_;
        QVector<int> alertMedium_;
        QVector<int> alertHigh_;

        int nbLowState_;
        int nbMediumState_;
        int nbHighState_;

        QVector<int> alertsToClose_;
        int hiddenAlerts_;
        QTimer* closeAlertsCTimer_;

        QPointer<AlertControllerHelper> helper_;
    };
} // namespace BasicWidgets
