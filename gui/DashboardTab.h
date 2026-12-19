#pragma once

#include "Nursery.h"

class GuiApp;

class DashboardTab {
public:
    DashboardTab(GuiApp& app, Nursery& nursery);
    void draw();

private:
    GuiApp& app;
    Nursery& nursery;
    int intVal = 0;
};
