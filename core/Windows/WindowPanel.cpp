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

#include "WindowPanel.h"

#include "Containers/GridDockingContainer.h"
#include "Containers/HorizontalDockingContainer.h"
#include "Containers/VerticalDockingContainer.h"
#include "Controllers/AlertControllerHelper.h"
#include "VerticalSideBar/VerticalSideBarButton.h"
#include "Widgets/NotificationsPanelContainer.h"

#include "Globalg.h"

#include <QCloseEvent>
#include <QDebug>
#include <QFile>
#include <QMap>
#include <QMessageBox>
#include <QToolBar>

namespace BasicWidgets
{
    WindowPanel::WindowPanel(QWidget* parent)
        : QMainWindow(parent)
    {
        setupUi(this);

        QFile file(":/style.qss");
        std::ignore = file.open(QIODevice::ReadOnly);
        setStyleSheet(file.readAll());
        file.close();
        m_centralGridDockingArea = new GridDockingContainer("centralDockingArea", this);
        m_topHorizontalDockingArea = new HorizontalDockingContainer("topDockingArea", this);
        m_bottomHorizontalDockingArea = new HorizontalDockingContainer("bottomDockingArea", this);

        centerContainerLayout->addWidget(m_centralGridDockingArea);
        topHorizontalDockContainerwidgetLayout->addWidget(m_topHorizontalDockingArea);
        bottomHorizontalDockContainerwidgetLayout->addWidget(m_bottomHorizontalDockingArea);

        m_topHorizontalDockingArea->setFriendLayout(m_bottomHorizontalDockingArea->getHLayout());
        m_bottomHorizontalDockingArea->setFriendLayout(m_topHorizontalDockingArea->getHLayout());

        BasicWidgets::SidebarConfiguration configuration;
        configuration.side = BasicWidgets::LeftSide;
        configuration.binding = BasicWidgets::NoBinding;
        configuration.positioning = BasicWidgets::ManualPositioning;
        leftSideChooser->setConfiguration(configuration);

        configuration.side = BasicWidgets::RightSide;
        rightSideChooser->setConfiguration(configuration);

        configuration.side = BasicWidgets::LeftSide;
        configuration.binding = BasicWidgets::ToParent;
        configuration.positioning = BasicWidgets::AutoAdjustPosition;
        m_notificationPanelContainer = new BasicWidgets::NotificationsPanelContainer;

        connect(pushButtonNotificationPanel, &QPushButton::toggled, this, &WindowPanel::toggleNotificationPanelVisibility);
        QFont font;
        font.setBold(true);
        font.setPointSize(10);

        labelStatusBarMessage->setFont(font);
        labelStatusBarMessage->setText("This is a status message....");
        topToolbarContainerLayout->setSpacing(0);
        topToolbarContainerLayout->setContentsMargins(leftSideChooser->width(), 0, 0, rightSideChooser->width());
        topToolbarContainerLayout->setAlignment(Qt::AlignLeft);

        LeftSideBarContainer->setVisible(false);
        rightSideChooser->setVisible(false);
        leftSideChooser->setVisible(false);
        topHorizontalDockContainerwidget->setVisible(false);
        rightSidebarContainer->setVisible(false);
        bottomHorizontalDockContainerwidget->setVisible(false);

        topToolbarContainerLayout->setSpacing(10);
        m_alertController = new AlertController(this);

        connect(this, &WindowPanel::sgnOngoingAlert, this, [&](QString /*className*/, bool /*status*/, int level, QString text) {
            QString msg = text;
            m_notificationPanelContainer->addNotification(msg, level);
        });
    }

    WindowPanel::~WindowPanel() = default;

    void WindowPanel::resizeEvent(QResizeEvent* /*e*/)
    {
        emit resized(width(), height());

        if (pushButtonNotificationPanel->isChecked())
        {
            toggleNotificationPanelVisibility(true); // force update geometry
        }
    }

    void WindowPanel::closeEvent(QCloseEvent* event)
    {
        int res = 1;
        if (res == 1)
        {
            qApp->closeAllWindows();
            qApp->quit();
        }
    }

    void WindowPanel::moveEvent(QMoveEvent* /*event*/)
    {
        if (pushButtonNotificationPanel->isChecked())
        {
            toggleNotificationPanelVisibility(true); // force update geometry
        }
    }

    void WindowPanel::ipcOngoingAlert(QString className, bool status, int level, QString text, QString info)
    {
        emit sgnOngoingAlert(className, status, level, text, info);
    }

    void WindowPanel::ipcProgressBarAlert(QString className, bool status, int value, QString title)
    {
        emit sgnProgressBarAlert(className, status, value, title);
    }

    void WindowPanel::toggleNotificationPanelVisibility(bool checked)
    {
        if (checked)
        {
            auto window = qApp->activeWindow();
            if (window == nullptr)
            {
                return;
            }
            int height = window->height() / 2;
            m_notificationPanelContainer->setBlock(true);
            m_notificationPanelContainer->setMinimumSize(0, 0);
            m_notificationPanelContainer->setMaximumSize(1110, 1110);
            m_notificationPanelContainer->setGeometry(window->x() + leftSideChooser->width(),
                                                      window->y() + window->height() /*- bottomStatusBar->height()*/ - height,
                                                      LeftSideBarContainer->width() - leftSideChooser->width(),
                                                      height);

            auto s = m_notificationPanelContainer->size();
            auto pos = m_notificationPanelContainer->pos();
            m_notificationPanelContainer->setFixedSize(s);
            m_notificationPanelContainer->setFixedPos(pos);
            m_notificationPanelContainer->setBlock(false);
        }
        m_notificationPanelContainer->setVisible(checked);
    }

    void WindowPanel::on_actionLeftBar_toggled(bool arg1)
    {
        LeftSideBarContainer->setVisible(arg1);
        leftSideChooser->setVisible(arg1);
    }

    void WindowPanel::on_actionRightBar_toggled(bool arg1)
    {
        rightSidebarContainer->setVisible(arg1);
        rightSideChooser->setVisible(arg1);
    }

    void WindowPanel::on_actionBottomBar_toggled(bool arg1)
    {
        bottomHorizontalDockContainerwidget->setVisible(arg1);
    }

    void WindowPanel::on_actionTopBar_toggled(bool arg1)
    {
        topHorizontalDockContainerwidget->setVisible(arg1);
    }
} // namespace BasicWidgets
