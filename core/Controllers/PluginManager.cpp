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

#include "PluginManager.h"
#include "IDockPlugin.h"

#include <QApplication>
#include <QDebug>
#include <QFile>
#include <QMetaMethod>
#include <QPluginLoader>

namespace BasicWidgets
{
    PluginManager::PluginManager()
    {
        moveToThread(this);

        addToIpc(this);

        start();
    }

    PluginManager::~PluginManager()
    {
        quit();
        wait();
    }

    void PluginManager::sltLoadPlugin(const QStringList& pluginsList)
    {
        foreach (auto plugin, pluginsList)
        {
            QPointer<QPluginLoader> loader = new QPluginLoader("plugins/Common/" + plugin);

            if (!loader->load())
            {
                qWarning() << "failed to load plugin " << plugin << " reason = " << loader->errorString();
                emit sgnError("failed to load plugin " + plugin + " reason = " + loader->errorString());
                continue;
            }

            QObject* rootObject = loader->instance();
            rootObject->moveToThread(QApplication::instance()->thread());

            if (!rootObject)
            {
                qWarning() << "failed to instanciate plugin root of " << plugin;
                emit sgnError("failed to instanciate plugin root of " + plugin);
                continue;
            }
            IDockPlugin* rootInterface = qobject_cast<BasicWidgets::IDockPlugin*>(rootObject);
            if (!rootInterface)
            {
                qWarning() << "root object of plugin " << plugin << " doest not comply with IDockPlugin interface";
                emit sgnError("root object of plugin " + plugin + "  doest not comply with IDockPlugin interface ");
                continue;
            }
            PluginContainer* container = new PluginContainer;
            container->loader = loader;
            container->rootObject = rootObject;

            rootObject->setObjectName("plugin_" + plugin);
            container->rootInterface = rootInterface;
            plugins.insert(plugin, container);
            addToIpc(rootObject);

            emit sgnPluginLoaded(plugin, rootInterface);
            msleep(300);
        }
    }

    void PluginManager::sltUnloadPlugin(const QString& name)
    {
        if (!plugins.contains(name))
        {
            qWarning() << "unloading of unregistered plugin " + name + " requested ";
            emit sgnError("unloading of unregistered plugin " + name + " requested ");
            return;
        }

        emit sgnPluginUnloaded(name); // so that widgets are destroyed first

        PluginContainer* container = plugins[name];
        plugins.remove(name);
        removeFromIpc(container->rootObject);
        container->loader->unload();
        delete container->loader;
        delete container;
    }

    void PluginManager::addToIpc(QObject* object)
    {
        const QMetaObject* metaObj = object->metaObject();
        int nbMethods = metaObj->methodCount();
        for (int i = 0; i < nbMethods; i++)
        {
            QMetaMethod metaMethod = metaObj->method(i);
            if (metaMethod.name().mid(0, 3) == "ipc")
            {
                if (metaMethod.methodType() == QMetaMethod::Signal)
                {
                    ipcRegister[metaMethod.name()].first.append(object);
                    foreach (QObject* listener, ipcRegister[metaMethod.name()].second)
                    {
                        disconnect(object, "2" + metaMethod.methodSignature(), listener, "1" + metaMethod.methodSignature()); // Qt decorates signals by prefixing '2' and slots by '1' to the method signature
                        connect(object, "2" + metaMethod.methodSignature(), listener, "1" + metaMethod.methodSignature());    // Qt decorates signals by prefixing '2' and slots by '1' to the method signature
                    }
                }
                else if (metaMethod.methodType() == QMetaMethod::Slot)
                {
                    ipcRegister[metaMethod.name()].second.append(object);

                    foreach (QObject* sender, ipcRegister[metaMethod.name()].first)
                    {
                        disconnect(sender, "2" + metaMethod.methodSignature(), object, "1" + metaMethod.methodSignature());
                        connect(sender, "2" + metaMethod.methodSignature(), object, "1" + metaMethod.methodSignature());
                    }
                }
            }
        }
    }

    void PluginManager::removeFromIpc(QObject* object)
    {
        object->disconnect(); // disconnects all signals

        const QMetaObject* metaObj = object->metaObject();
        int nbMethods = metaObj->methodCount();
        for (int i = 0; i < nbMethods; i++)
        {
            QMetaMethod metaMethod = metaObj->method(i);
            if (metaMethod.name().mid(0, 3) == "ipc")
            {
                if (metaMethod.methodType() == QMetaMethod::Signal)
                    ipcRegister[metaMethod.name()].first.removeOne(object);
                else if (metaMethod.methodType() == QMetaMethod::Slot)
                {
                    ipcRegister[metaMethod.name()].second.removeOne(object);
                    foreach (QObject* sender, ipcRegister[metaMethod.name()].first)
                        disconnect(sender, "2" + metaMethod.methodSignature(), object, "1" + metaMethod.methodSignature());
                }
            }
        }
    }
} // namespace BasicWidgets
