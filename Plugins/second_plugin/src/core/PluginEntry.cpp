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

#include "PluginEntry.h"
#include <QDir>

PluginEntry::PluginEntry(QObject* parent)
    : QObject(parent)
{
    mainWidget_ = nullptr;
}

QWidget*
PluginEntry::createWidget(QWidget* p_parent)
{
    if (mainWidget_ != nullptr)
        delete mainWidget_;
    mainWidget_ = nullptr;
    mainWidget_ = new MainWidget(p_parent);

    // Exposing signals with ipc suffix is needed to connect automatically signals slots with same name
    // between plugins
    connect(mainWidget_, &MainWidget::pushButtonClicked, this, &PluginEntry::ipcExePushButtonClicked2);

    // pass a alert to the container App
    connect(mainWidget_, &MainWidget::sgnOngoingAlert, this, &PluginEntry::ipcOngoingAlert);

    // pass progress bar alert to the container App
    connect(mainWidget_, &MainWidget::sgnProgressBarAlert, this, &PluginEntry::ipcProgressBarAlert);
    return mainWidget_;
}

// slots with ipc suffix will be connected to signals from other plugins with same name
void
PluginEntry::ipcExePushButtonClicked(bool checked, int index)
{
    mainWidget_->onPushButtonClicked(checked, index);
}
