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

#include "ContainersManager.h"
#include "Containers/DraggableContainer.h"
#include "Containers/GridDockingContainer.h"
#include "Containers/HorizontalDockingContainer.h"
#include "Containers/VerticalDockingContainer.h"
#include "Controllers/PluginManager.h"
#include "Globalg.h"
#include "IDockPlugin.h"
#include "VerticalSideBar/VerticalSideBarButton.h"
#include "VerticalSideBar/VerticalSideBarWidget.h"
#include "Windows/WindowPanel.h"

#include <QApplication>
#include <QDebug>
#include <QFile>
#include <QRandomGenerator>
#include <QString>
#include <QToolBar>
#include <QtMath>

namespace BasicWidgets
{
    ContainersManager::ContainersManager(WindowPanel* panel, int windowIndex)
        : m_windowPanel(panel)
        , m_windowIndex(windowIndex)
    {
        srand(rand());

        m_pluginManager = new PluginManager;
        m_pluginManager->addToIpc(m_windowPanel);

        connect(m_pluginManager, &PluginManager::sgnPluginLoaded,
                this, &ContainersManager::onPluginLoaded);

        connect(m_pluginManager, &PluginManager::sgnError,
                this, &ContainersManager::onPluginLoadError);

        connect(this, &ContainersManager::sltLoadPlugin,
                m_pluginManager, &PluginManager::sltLoadPlugin);

        connect(this, &ContainersManager::sltUnloadPlugin,
                m_pluginManager, &PluginManager::sltUnloadPlugin);
    }

    ContainersManager::~ContainersManager() = default;

    void ContainersManager::onPluginLoaded(QString pluginName, IDockPlugin* rootInterface)
    {
        assert(rootInterface != nullptr);
        PluginInfo pluginInfo = m_pluginsList.value(pluginName);

        if (pluginInfo.windowIndex != m_windowIndex)
        {
            qDebug() << "couldn't add plugin " << pluginName << " to window as it doesn't exist";
            emit sltUnloadPlugin(pluginName);
            return;
        }

        QWidget* container = dockingContainers.value(pluginInfo.containerName);
        QWidget* rootWidget = nullptr;
        if (container == nullptr)
        {
            if (pluginInfo.position == Left)
            {
                addSidebarPage(pluginInfo,
                               m_windowPanel->LeftSideBarContainer,
                               m_windowPanel->leftSideChooser);

                container = dockingContainers.value(pluginInfo.containerName);
                rootWidget = rootInterface->createWidget(container);

                if (rootWidget == nullptr)
                {
                    qDebug() << "couldn't create plugin " << pluginName;

                    return;
                }
            }
            else if (pluginInfo.position == Right)
            {
                addSidebarPage(pluginInfo,
                               m_windowPanel->rightSidebarContainer,
                               m_windowPanel->rightSideChooser);

                container = dockingContainers.value(pluginInfo.containerName);
                rootWidget = rootInterface->createWidget(container);
                if (rootWidget == nullptr)
                {
                    qDebug() << "couldn't create plugin " << pluginName;

                    return;
                }
            }
            else if (pluginInfo.position == Top)
            {
                dockers.insert(pluginInfo.containerName, m_windowPanel->m_topHorizontalDockingArea);
                dockingContainers.insert(pluginInfo.containerName, m_windowPanel->m_topHorizontalDockingArea);

                container = m_windowPanel->m_topHorizontalDockingArea;

                rootWidget = rootInterface->createWidget(container);
                if (rootWidget == nullptr)
                {
                    qDebug() << "couldn't create plugin " << pluginName;

                    return;
                }
            }
            else if (pluginInfo.position == Bottom)
            {
                dockers.insert(pluginInfo.containerName, m_windowPanel->m_bottomHorizontalDockingArea);
                dockingContainers.insert(pluginInfo.containerName, m_windowPanel->m_bottomHorizontalDockingArea);

                container = m_windowPanel->m_bottomHorizontalDockingArea;

                rootWidget = rootInterface->createWidget(container);
                if (rootWidget == nullptr)
                {
                    qDebug() << "couldn't create plugin " << pluginName;

                    return;
                }
            }
            else if (pluginInfo.position == Center)
            {
                dockers.insert(pluginInfo.containerName, m_windowPanel->m_centralGridDockingArea);
                dockingContainers.insert(pluginInfo.containerName, m_windowPanel->m_centralGridDockingArea);

                container = m_windowPanel->m_centralGridDockingArea;

                rootWidget = rootInterface->createWidget(container);

                if (rootWidget == nullptr)
                {
                    qDebug() << "couldn't create plugin " << pluginName;

                    return;
                }
            }
            else if (pluginInfo.position == Toolbar)
            {
                rootWidget = rootInterface->createWidget(m_windowPanel);
                rootWidget->setFixedHeight(76);

                if (rootWidget == nullptr)
                {
                    qDebug() << "couldn't create plugin " << pluginName;

                    return;
                }

                m_windowPanel->topToolbarContainerLayout->addWidget(rootWidget);

                return;
            }
        }
        else
        {
            rootWidget = rootInterface->createWidget(container);
        }
        addWidgetToDockingContainerByName(rootWidget, pluginInfo.containerName);
    }

    void ContainersManager::onVerticalSideButtonToggled(bool checked)
    {
        auto sideBtn = dynamic_cast<VerticalSideBarButton*>(sender());
        if (!sideBtn)
            return;
        auto page = sideButtonsPagesMap.value(sideBtn);
        if (!page)
            return;
        page->setVisible(checked);

        if (checked)
        {
            if (rightStackedWidgetIndexs.contains(page))
            {
                m_windowPanel->rightSidebarContainer->setCurrentIndex(rightStackedWidgetIndexs.value(page));
            }
            else if (LeftStackedWidgetIndexs.contains(page))
            {
                m_windowPanel->LeftSideBarContainer->setCurrentIndex(LeftStackedWidgetIndexs.value(page));
            }
        }
    }

    void ContainersManager::onPluginLoadError(QString errorText)
    {
        m_windowPanel->ipcOngoingAlert(qPrintable(__func__ + QString::number(rand())), true, 4, errorText, "Verify plugin presence");
    }

    void ContainersManager::tryLoadPlugins(QVector<QPair<QString, PluginInfo>> pluginsList)
    {
        QStringList pluginsInWindow;
        m_pluginsList.clear();
        foreach (auto pluginPair, pluginsList)
        {
            auto plugin = pluginPair.second;

            if (plugin.windowIndex == m_windowIndex)
            {
                pluginsInWindow.push_back(plugin.name);
                m_pluginsList.insert(plugin.name, plugin);
            }
        }

        emit sltLoadPlugin(pluginsInWindow);
    }

    QWidget* ContainersManager::addSidebarPage(PluginInfo pluginInfo, QStackedWidget* stackedWidget,
                                               VerticalSideBarWidget* sideBar)
    {
        assert(pluginInfo.position == Left || pluginInfo.position == Right);
        assert(stackedWidget != nullptr && "stackedWidget should not be null");
        assert(sideBar != nullptr && "sidebar should not be null");
        QWidget* page = new QWidget();
        QVBoxLayout* layout = new QVBoxLayout(page);
        layout->setContentsMargins(0, 0, 0, 0);

        page->setLayout(layout);

        page->setObjectName("page_" + pluginInfo.name);

        stackedWidget->addWidget(page);
        int pageIndex = stackedWidget->count() - 1;

        auto container = addDockingContainer(pluginInfo.containerName, VerticalDock);
        auto verticalContainer = dynamic_cast<VerticalDockingContainer*>(container);

        foreach (auto var, dockers)
        {
            auto verticalvar = dynamic_cast<VerticalDockingContainer*>(var);
            if (verticalvar != nullptr && verticalContainer != nullptr)
            {
                verticalContainer->setFriendLayout(verticalvar->getVLayout());
                verticalvar->setFriendLayout(verticalContainer->getVLayout());
            }
        }
        dockers.insert(pluginInfo.containerName, container);

        dockingContainers.insert(pluginInfo.containerName, container);

        layout->addWidget(container);

        auto sideButton = sideBar->AddSidebarButton(pluginInfo.text);

        stackedWidget->setCurrentIndex(pageIndex);
        sideButton->SetChecked(true);
        sideButtonsPagesMap.insert(sideButton, page);
        if (pluginInfo.position == Right)
        {
            rightStackedWidgetIndexs.insert(page, pageIndex);
        }
        else if (pluginInfo.position == Left)
        {
            LeftStackedWidgetIndexs.insert(page, pageIndex);
        }

        connect(sideButton, &VerticalSideBarButton::Toggled, this, &ContainersManager::onVerticalSideButtonToggled);

        return page;
    }

    QWidget* ContainersManager::addDraggableContainer(QString containerName, IDockingContainer* dockingContainer, QString mimeType)
    {
        assert(dockingContainer != nullptr && "dockingContainer should not be null");

        auto draggableContainer = new DraggableContainer(containerName, dockingContainer, mimeType);
        if (auto gridContainer = dynamic_cast<GridDockingContainer*>(dockingContainer))
        {
            gridContainer->addWidget(draggableContainer);
        }
        else if (auto verticalContainer = dynamic_cast<VerticalDockingContainer*>(dockingContainer))
        {
            verticalContainer->addWidget(draggableContainer);
        }
        else if (auto horizontalContainer = dynamic_cast<HorizontalDockingContainer*>(dockingContainer))
        {
            horizontalContainer->addWidget(draggableContainer);
        }
        return draggableContainer;
    }

    IDockingContainer* ContainersManager::addDockingContainer(QString containerName, ContainerType type)
    {
        switch (type)
        {
            case GridDock:
                return new GridDockingContainer(containerName);
                break;
            case VerticalDock:
                return new VerticalDockingContainer(containerName);
                break;
            case HorizontalDock:
                return new HorizontalDockingContainer(containerName);
                break;
            default:
                return nullptr;
                break;
        }
    }

    void ContainersManager::addWidgetToDockingContainer(QWidget* widget, QWidget* dockingContainer)
    {
        if (auto gridContainer = dynamic_cast<GridDockingContainer*>(dockingContainer))
        {
            gridContainer->addWidget(widget);
        }
        else if (auto verticalContainer = dynamic_cast<VerticalDockingContainer*>(dockingContainer))
        {
            verticalContainer->addWidget(widget);
        }
        else if (auto horizontalContainer = dynamic_cast<HorizontalDockingContainer*>(dockingContainer))
        {
            horizontalContainer->addWidget(widget);
        }
        else
        {
            dockingContainer->layout()->addWidget(widget);
        }
    }

    void ContainersManager::addWidgetToDockingContainerByName(QWidget* widget, QString containerName)
    {
        auto dockingContainer = dockers.value(containerName);
        if (auto gridContainer = dynamic_cast<GridDockingContainer*>(dockingContainer))
        {
            gridContainer->addWidget(widget);
        }
        else if (auto verticalContainer = dynamic_cast<VerticalDockingContainer*>(dockingContainer))
        {
            verticalContainer->addWidget(widget);
        }
        else if (auto horizontalContainer = dynamic_cast<HorizontalDockingContainer*>(dockingContainer))
        {
            horizontalContainer->addWidget(widget);
        }
        else
        {
            dockingContainer->layout()->addWidget(widget);
        }
    }

} // namespace BasicWidgets
