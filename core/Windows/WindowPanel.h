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

#include "Controllers/AlertController.h"
#include "ui_WindowPanel.h"
#include <QMainWindow>

namespace BasicWidgets
{

    class NotificationsPanelContainer;
    class ContainersManager;
    class GridDockingContainer;
    class HorizontalDockingContainer;
    class VerticalDockingContainer;
    class AlertControllerHelper;

    class WindowPanel : public QMainWindow, public Ui::WindowPanel
    {
        Q_OBJECT

    public:
        explicit WindowPanel(QWidget* parent = nullptr);
        ~WindowPanel();

    protected:
        void resizeEvent(QResizeEvent* e) override;
        void closeEvent(QCloseEvent* e) override;
        void moveEvent(QMoveEvent* event) override;

    public slots:
        void ipcOngoingAlert(QString className, bool status, int level, QString text, QString info);
        void ipcProgressBarAlert(QString className, bool status, int value, QString title);

    private slots:
        void toggleNotificationPanelVisibility(bool checked);

        void on_actionLeftBar_toggled(bool arg1);

        void on_actionRightBar_toggled(bool arg1);

        void on_actionBottomBar_toggled(bool arg1);

        void on_actionTopBar_toggled(bool arg1);

    signals:
        void resized(int width, int height);
        void sgnOngoingAlert(QString className, bool status, int level, QString text, QString info);
        void sgnProgressBarAlert(QString className, bool status, int value, QString title);

    private:
        //    QToolBar* m_mainToolbar;

        QPointer<BasicWidgets::NotificationsPanelContainer> m_notificationPanelContainer;

        friend class BasicWidgets::ContainersManager;

        GridDockingContainer* m_centralGridDockingArea;
        //    VerticalDockingContainer* m_leftVerticalDockingArea;
        //    VerticalDockingContainer* m_rightVerticalDockingArea;
        HorizontalDockingContainer* m_topHorizontalDockingArea;
        HorizontalDockingContainer* m_bottomHorizontalDockingArea;
        AlertController* m_alertController;

        QTimer testTimer;
    };
} // namespace BasicWidgets
