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

#include "Controllers/WindowsManager.h"

#include "Controllers/ContainersManager.h"
#include "Globalg.h"
#include "Utils/XMLParser.h"
#include "Windows/WindowPanel.h"

#include <QApplication>
#include <QDebug>
#include <QFile>
#include <QString>

namespace BasicWidgets
{
    WindowsManager::WindowsManager()
    {
        m_parser = new XMLParser;

        connect(m_parser, &XMLParser::finished,
                this, &WindowsManager::onFinishedParseXML);
    }

    WindowsManager::~WindowsManager() = default;

    void WindowsManager::onFinishedParseXML()
    {
        foreach (auto plugin, m_parser->plugins())
        {
            pluginsList.push_back({plugin.name, plugin});
        }

        foreach (auto window, m_parser->windows())
        {
            auto m_windowPanel = new WindowPanel;
            m_windowPanel->setObjectName("WindowPanel_" + QString::number(window.windowIndex));
            m_windowPanelList.insert(window.windowIndex, m_windowPanel);
            m_windowPanel->setWindowTitle(window.windowTitle);

            m_windowPanel->topToolbarContainer->setVisible(window.hasToolbar);

            m_windowPanel->topHorizontalDockContainerwidget->setVisible(window.hasTopSidebar);
            m_windowPanel->bottomHorizontalDockContainerwidget->setVisible(window.hasBottomSidebar);
            m_windowPanel->LeftSideBarContainer->setVisible(window.hasLeftSidebar);
            m_windowPanel->leftSideChooser->setVisible(window.hasLeftSidebar);
            m_windowPanel->rightSideChooser->setVisible(window.hasRightSidebar);
            m_windowPanel->rightSidebarContainer->setVisible(window.hasRightSidebar);

            m_windowPanel->actionTopBar->setChecked(window.hasTopSidebar);
            m_windowPanel->actionBottomBar->setChecked(window.hasBottomSidebar);
            m_windowPanel->actionLeftBar->setChecked(window.hasLeftSidebar);
            m_windowPanel->actionRightBar->setChecked(window.hasRightSidebar);

            m_windowPanel->actionTopBar->setVisible(window.hasTopSidebar);
            m_windowPanel->actionBottomBar->setVisible(window.hasBottomSidebar);
            m_windowPanel->actionLeftBar->setVisible(window.hasLeftSidebar);
            m_windowPanel->actionRightBar->setVisible(window.hasRightSidebar);
            m_windowPanel->showMaximized();

            QPointer<ContainersManager> containersManager = new ContainersManager(m_windowPanel, window.windowIndex);

            containersManager->tryLoadPlugins(pluginsList);
        }
    }

    void WindowsManager::start()
    {
        m_parser->parse(QApplication::applicationDirPath() + "/plugins.conf");
    }

} // namespace BasicWidgets
