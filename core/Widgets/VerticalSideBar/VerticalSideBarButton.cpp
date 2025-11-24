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

#include "VerticalSideBarButton.h"
#include "RotatableWidgets/RotatableCheckButton.h"

namespace BasicWidgets
{
    VerticalSideBarButton::VerticalSideBarButton(QString buttonName, SideBarSide side, QWidget* parent)
        : QFrame(parent)
    {
        m_mainLayout = new QHBoxLayout(this);

        m_checkbox = new RotatableCheckButton(VerticalBottomToTop, side);
        m_checkbox->setFixedWidth(20);

        setFixedWidth(20);
        SetText(buttonName);
        setObjectName("button_" + buttonName);
        m_mainLayout->addWidget(m_checkbox);
        m_mainLayout->setContentsMargins(0, 0, 0, 0);

        connect(m_checkbox, &RotatableCheckButton::toggled, this, [=](bool /*checked*/) {
            emit Toggled(this);
        });
    }

    void VerticalSideBarButton::SetSide(SideBarSide side)
    {
        m_checkbox->SetSide(side);
    }

    void VerticalSideBarButton::SetText(const QString& text)
    {
        m_checkbox->SetText(text);
    }

    void VerticalSideBarButton::SetWidth(int width)
    {
        setFixedWidth(width);
        m_checkbox->setFixedWidth(width);
    }

    void VerticalSideBarButton::SetHeight(int height)
    {
        setFixedHeight(height);
        m_checkbox->setFixedHeight(height);
    }

    void VerticalSideBarButton::SetChecked(bool checked)
    {
        m_checkbox->setChecked(checked);
    }

    bool VerticalSideBarButton::IsChecked() const
    {
        return m_checkbox->isChecked();
    }

    QString VerticalSideBarButton::GetText() const
    {
        return m_checkbox->GetText();
    }

} // namespace BasicWidgets
