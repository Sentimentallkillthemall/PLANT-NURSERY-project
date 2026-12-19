#pragma once

#include "Nursery.h"

class GuiApp;

class BatchesTab {
public:
    BatchesTab(GuiApp& app, Nursery& nursery);
    void draw();

private:
    GuiApp& app;
    Nursery& nursery;
};
