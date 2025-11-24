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

#include "VerticalSideBarButtonGroup.h"
#include "VerticalSideBarButton.h"

namespace BasicWidgets
{

    VerticalSideBarButtonGroup::VerticalSideBarButtonGroup(QObject* p_parent)
        : QObject(p_parent)
    {
    }

    void VerticalSideBarButtonGroup::AddButton(VerticalSideBarButton* p_button)
    {
        m_buttons.append(p_button);
        connect(p_button, &VerticalSideBarButton::Toggled, this, &VerticalSideBarButtonGroup::ButtonChecked);
        if (p_button->IsChecked())
            SetCheckedButton(p_button);
    }

    void VerticalSideBarButtonGroup::UncheckAll()
    {
        SetCheckedButton(nullptr);
    }

    void VerticalSideBarButtonGroup::ButtonChecked(VerticalSideBarButton* button)
    {
        if (button->IsChecked())
        {
            SetCheckedButton(button);
        }
        else
        {
            // cant have no button checked
            button->blockSignals(true);
            button->SetChecked(true);
            button->blockSignals(false);
        }
    }

    void VerticalSideBarButtonGroup::SetCheckedButton(VerticalSideBarButton* p_button)
    {
        foreach (auto var, m_buttons)
        {
            if (var != p_button)
            {
                var->blockSignals(true);
                var->SetChecked(false);
                var->blockSignals(false);
            }
        }
    }
} // namespace BasicWidgets
