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

#include "QQApplication.h"
#include <QMessageBox>

QQApplication::QQApplication(int& argc, char* argv[])
    : QApplication(argc, argv)
{}

int
QQApplication::exec()
{
    try
    {
        int code = proc();
        // Check if an exception was thrown and stored in QQApplication::notify
        // and if so, rethrow it.
        if (_M_e)
            std::rethrow_exception(_M_e);

        return code;
    }
    catch (std::exception& e)
    {
        return message(e.what());
    }
    catch (...)
    {
        _M_e = std::current_exception();
        exit();
        return message("Cannot start app");
    }
}

int
QQApplication::message(const std::string& message)
{
    QMessageBox::critical(0, "Error", QString::fromStdString(message));
    return 1;
}

///
/// Qt does not allow exceptions thrown from event handlers
/// to be processed outside the event loop.
/// So we catch them here, store them in _M_e
/// and tell the QQApplication to exit.
///
bool
QQApplication::notify(QObject* receiver, QEvent* event)
{
    try
    {
        return QApplication::notify(receiver, event);
    }
    catch (std::exception& e)
    {
        return message(e.what());
    }
    catch (...)
    {
        return message("Cannot start app");
    }
    return false;
}
