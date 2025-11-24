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

#include "XMLParser.h"
#include <QApplication>
#include <QDebug>
#include <QDomElement>
#include <QFile>
#include <QXmlStreamReader>

namespace BasicWidgets
{
    XMLParser::XMLParser(QObject* parent)
        : QObject(parent)
    {
    }

    void XMLParser::parse(QString url)
    {
        m_windows.clear();
        m_plugins.clear();

        QDomDocument domDoc;
        QFile xmlFile(url);
        if (!xmlFile.open(QIODevice::ReadOnly))
        {
            // Error while loading file
            throw std::runtime_error("Error loading configuration file");
        }
        domDoc.setContent(&xmlFile);
        xmlFile.close();

        QDomElement root = domDoc.documentElement();
        QDomElement node = root.firstChild().toElement();

        QVector<QString> datas;

        while (node.isNull() == false)
        {
            if (node.tagName() == "window")
            {
                WindownInfo window;

                window.hasLeftSidebar = node.attribute("hasleftsidebar", "hasleftsidebar").toInt();
                window.hasTopSidebar = node.attribute("hastopsidebar", "hastopsidebar").toInt();
                window.hasBottomSidebar = node.attribute("hasbottomsidebar", "hasbottomsidebar").toInt();
                window.hasRightSidebar = node.attribute("hasrightsidebar", "hasrightsidebar").toInt();
                window.hasToolbar = node.attribute("hastoolbar", "hastoolbar").toInt();
                window.windowIndex = node.attribute("windowindex", "windowindex").toInt();
                window.windowTitle = node.attribute("windowtitle", "windowtitle");

                m_windows.push_back(window);
            }

            if (node.tagName() == "plugin")
            {
                PluginInfo plugin;

                plugin.path = node.attribute("path", "path");
                plugin.text = node.attribute("text", "text");
                plugin.name = node.attribute("name", "name");
                plugin.containerName = node.attribute("container", "container");
                plugin.windowIndex = node.attribute("windowindex", "windowindex").toInt();

                auto position = node.attribute("position", "position");

                if (position.toLower().contains("left"))
                    plugin.position = Left;
                else if (position.toLower().contains("right"))
                    plugin.position = Right;
                else if (position.toLower().contains("top"))
                    plugin.position = Top;
                else if (position.toLower().contains("bottom"))
                    plugin.position = Bottom;
                else if (position.toLower().contains("center"))
                    plugin.position = Center;
                else if (position.toLower().contains("toolbar"))
                    plugin.position = Toolbar;

                m_plugins.push_back(plugin);
            }
            node = node.nextSibling().toElement();
        }
        emit finished();
    }

    QVector<PluginInfo> XMLParser::plugins() const
    {
        return m_plugins;
    }

    QVector<WindownInfo> XMLParser::windows() const
    {
        return m_windows;
    }
} // namespace BasicWidgets
