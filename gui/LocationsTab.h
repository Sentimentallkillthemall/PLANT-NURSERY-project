#pragma once

#include "Nursery.h"

class GuiApp;

class LocationsTab {
public:
    LocationsTab(GuiApp& app, Nursery& nursery);
    void draw();

private:
    GuiApp& app;
    Nursery& nursery;

    char buf4[256] = "";
    int varietyLocIdx = 0;
    int intVal = 0;
    int lightIdx = 1;
};
