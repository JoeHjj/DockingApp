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

#include "Globalg.h"
#include <QMap>
#include <QPointer>
#include <QStackedWidget>

namespace BasicWidgets
{
    class XMLParser;
    class WindowPanel;
    class VerticalSideBarButton;
    class DraggableContainer;
    class VerticalSideBarWidget;
    class HorizontalDockingContainer;
    class VerticalDockingContainer;
    class GridDockingContainer;
    class IDockingContainer;
    class PluginManager;

    class ContainersManager : public QObject
    {
        Q_OBJECT

    public:
        explicit ContainersManager(WindowPanel* panel, int windowIndex);

        ~ContainersManager() override;

        void tryLoadPlugins(QVector<QPair<QString, PluginInfo>> pluginsList);

    private slots:
        QWidget* addSidebarPage(PluginInfo pluginInfo, QStackedWidget* stackedWidget, VerticalSideBarWidget* sideBar);

        QWidget* addDraggableContainer(QString containerName, IDockingContainer* dockingContainer, QString mimeType = "qapplication/dragableContainer");
        IDockingContainer* addDockingContainer(QString containerName, ContainerType type);
        void addWidgetToDockingContainer(QWidget* widget, QWidget* dockingContainer);
        void addWidgetToDockingContainerByName(QWidget* widget, QString containerName);

        void onPluginLoaded(QString pluginName, IDockPlugin* rootInterface);
        void onVerticalSideButtonToggled(bool checked);
        void onPluginLoadError(QString errorText);
    signals:
        void sltLoadPlugin(const QStringList& name);
        void sltUnloadPlugin(const QString& name);

    private:
        QPointer<WindowPanel> m_windowPanel;
        int m_windowIndex;

        QMap<QWidget*, int> rightStackedWidgetIndexs;
        QMap<QWidget*, int> LeftStackedWidgetIndexs;

        QMap<VerticalSideBarButton*, QWidget*> sideButtonsPagesMap;
        QMap<QString, QWidget*> dockingContainers;
        QMap<QString, QWidget*> dockers;

        QPointer<PluginManager> m_pluginManager;

        QMap<QString, PluginInfo> m_pluginsList;

        QMap<QString, QWidget*> containersList;
    };
} // namespace BasicWidgets
