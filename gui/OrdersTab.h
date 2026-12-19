#pragma once

#include "Nursery.h"
#include <vector>

class GuiApp;

class OrdersTab {
public:
    OrdersTab(GuiApp& app, Nursery& nursery);
    void draw();

private:
    GuiApp& app;
    Nursery& nursery;

    char orderClient[256] = "";
    char orderPhone[256] = "";
    std::vector<int> cartPlantIds;
    bool ordersMineOnly = false;
};
