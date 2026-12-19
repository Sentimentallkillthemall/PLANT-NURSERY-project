#pragma once

#include "Nursery.h"

class GuiApp;
class VarietyDetailModal;

class PlantsTab {
public:
    PlantsTab(GuiApp& app, Nursery& nursery, VarietyDetailModal& varietyDetail);
    void draw();

private:
    GuiApp& app;
    Nursery& nursery;
    VarietyDetailModal& varietyDetail;
    int plantsSortIdx = 0;
};
