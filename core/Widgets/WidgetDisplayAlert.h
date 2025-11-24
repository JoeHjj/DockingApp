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
#include "ui_WidgetDisplayAlert.h"
#include <QWidget>

namespace BasicWidgets
{
    class WidgetDisplayAlert : public QWidget, public Ui::WidgetDisplayAlert
    {
        Q_OBJECT

    public:
        explicit WidgetDisplayAlert(QWidget* parent = 0);
        ~WidgetDisplayAlert();

        void adjustPosition();

        void setAlertMessage(QString str);
        QString alertMessage() const;

        void setIndex(int idx);
        int index() const;

        int alertId() const;
        void setAlertId(int id);

        LevelAlert levelAlert() const;
        void setLevelAlert(LevelAlert);

        void setColorHoverAlert();
        void setColorAlert();

        void setInfo(QString info);

        bool hasColorCode() const;
        void setHasColorCode(bool hasColorCode);

    private slots:
        void on_pushButtonHelp_clicked();

    protected:
        void leaveEvent(QEvent* event) override;

        void enterEvent(QEnterEvent* event) override;

    signals:
        void closeAlert(int m_index);

    private:
        int index_;

        int alertId_;

        LevelAlert level_;

        QString info_;

        QString message_;

        bool m_hasColorCode;
    };
} // namespace BasicWidgets
