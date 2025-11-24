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

class QWidget;
class QString;
class QObject;
class QPluginLoader;

namespace BasicWidgets
{
    class IDockPlugin;

    enum Orientation
    {
        Horizontal,
        VerticalTopToBottom,
        VerticalBottomToTop
    };
    enum SideBarSide
    {
        LeftSide,
        RightSide
    };
    enum SidebarBinding
    {
        NoBinding,
        ToParent,
        ToActiveWindow
    };
    enum SidebarPositioning
    {
        ManualPositioning,
        AutoAdjustPosition
    };

    struct SideBarOffset
    {
        int left = 0;
        int right = 0;
        int top = 0;
        int bottom = 0;
    };

    struct SidebarConfiguration
    {
        Orientation orientation = VerticalBottomToTop;
        SideBarSide side = LeftSide;
        SidebarBinding binding = ToActiveWindow;
        SidebarPositioning positioning = AutoAdjustPosition;
        SideBarOffset offset;
    };

    struct LayoutItem
    {
        QWidget* widget = nullptr;
        int index = -1;
    };

    struct Pos
    {
        int row = -1;
        int col = -1;

        bool isValid()
        {
            return (row > -1 && col > -1);
        }
    };
    struct GridLayoutItem
    {
        QWidget* widget = nullptr;
        Pos pos;
    };

    struct PluginContainer
    {
        QPluginLoader* loader;
        QObject* rootObject;
        IDockPlugin* rootInterface;
    };

} // namespace BasicWidgets
