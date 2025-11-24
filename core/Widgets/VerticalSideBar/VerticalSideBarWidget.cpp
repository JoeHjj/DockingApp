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

#include "VerticalSideBarWidget.h"
#include "VerticalSideBarButton.h"
#include "VerticalSideBarButtonGroup.h"

#include <QApplication>
#include <QDebug>
#include <QVBoxLayout>

namespace BasicWidgets
{

    VerticalSideBarWidget::VerticalSideBarWidget(QWidget* parent, SidebarConfiguration configuration)
        : QFrame(parent)
        , m_configuration(configuration)
    {
        m_groupButton = new VerticalSideBarButtonGroup;

        setFixedWidth(20);
        setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
        m_mainLayout = new QVBoxLayout;
        setLayout(m_mainLayout);
        m_mainLayout->setAlignment(Qt::AlignTop | Qt::AlignLeft);

        m_verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        m_mainLayout->addItem(m_verticalSpacer);
        m_mainLayout->setContentsMargins(0, 0, 0, 0);
        m_mainLayout->setSpacing(2);
    }

    bool VerticalSideBarWidget::RemoveSidebarButton(VerticalSideBarButton* button)
    {
        return m_buttons.removeOne(button);
    }

    void VerticalSideBarWidget::Clear()
    {
        foreach (auto button, m_buttons)
        {
            button->deleteLater();
        }
        m_buttons.clear();
    }

    void VerticalSideBarWidget::setConfiguration(const SidebarConfiguration& configuration)
    {
        m_configuration = configuration;
        auto side = BasicWidgets::LeftSide;
        if (configuration.side == RightSide)
        {
            side = BasicWidgets::RightSide;
        }

        foreach (auto button, m_buttons)
        {
            button->SetSide(side);
        }
        update();
    }

    void VerticalSideBarWidget::AdjustPosition()
    {
        if (m_configuration.positioning == ManualPositioning)
        {
            return;
        }

        auto widget = parentWidget();
        auto window = qApp->activeWindow();

        if (m_configuration.side == LeftSide)
        {
            if (m_configuration.binding == ToParent)
            {
                if (widget != nullptr)
                {
                    setGeometry(m_configuration.offset.left,
                                m_configuration.offset.top,
                                m_configuration.offset.right + 20,
                                m_configuration.offset.bottom + widget->height());
                }
            }
            else if (m_configuration.binding == ToActiveWindow)
            {
                if (window != nullptr)
                {
                    setGeometry(m_configuration.offset.left,
                                m_configuration.offset.top,
                                m_configuration.offset.right + 20,
                                m_configuration.offset.bottom + window->height());
                }
            }
        }
        else
        {
            if (m_configuration.binding == ToParent)
            {
                if (widget != nullptr)
                {
                    setGeometry(m_configuration.offset.left + widget->width() - width(),
                                m_configuration.offset.top,
                                m_configuration.offset.right + 20,
                                m_configuration.offset.bottom + widget->height());
                }
            }
            else if (m_configuration.binding == ToActiveWindow)
            {
                if (window != nullptr)
                {
                    setGeometry(m_configuration.offset.left + window->width() - width(),
                                m_configuration.offset.top,
                                m_configuration.offset.right + 20,
                                m_configuration.offset.bottom + window->height());
                }
            }
        }
    }

    void VerticalSideBarWidget::showEvent(QShowEvent* /*event*/)
    {
        AdjustPosition();
    }

    VerticalSideBarButton* VerticalSideBarWidget::AddSidebarButton(const QString& text, QSize size)
    {
        auto side = BasicWidgets::LeftSide;

        if (m_configuration.side == RightSide)
        {
            side = BasicWidgets::RightSide;
        }

        VerticalSideBarButton* button = new VerticalSideBarButton(text, side);
        m_groupButton->AddButton(button);
        button->SetWidth(size.width());
        button->SetHeight(size.height());
        m_mainLayout->insertWidget(m_buttons.size(), button);
        m_buttons.push_back(button);
        connect(button, &VerticalSideBarButton::Toggled, this, &VerticalSideBarWidget::SideBarButtonToggled);

        return button;
    }

} // namespace BasicWidgets
