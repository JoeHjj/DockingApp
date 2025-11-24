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
#include <QThread>

#include "Globalg.h"

class QPluginLoader;

namespace BasicWidgets
{
    class PluginManager : public QThread
    {
        Q_OBJECT

    public:
        explicit PluginManager();
        ~PluginManager() override;
        void addToIpc(QObject*);
        void removeFromIpc(QObject*);

    public slots:
        void sltLoadPlugin(const QStringList& pluginsList);
        void sltUnloadPlugin(const QString& name);
    signals:
        void sgnPluginLoaded(QString pluginName, IDockPlugin* rootInterface);
        void sgnPluginUnloaded(QString pluginName);
        void sgnError(QString errorText);

    private:
    private:
        QMap<QString, PluginContainer*> plugins;
        QMap<QString, QPair<QList<QObject*>, QList<QObject*>>> ipcRegister;
    };
} // namespace BasicWidgets
