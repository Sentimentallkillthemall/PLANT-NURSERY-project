#pragma once

#include "Nursery.h"

class GuiApp;

class SuppliersTab {
public:
    SuppliersTab(GuiApp& app, Nursery& nursery);
    void draw();

private:
    GuiApp& app;
    Nursery& nursery;

    char buf6[256] = "";
    char buf7[256] = "";
    char buf8[256] = "";
    char buf9[256] = "";
    char bufCountry[256] = "";
    float supplierQualityPct = 90.0f;
    float supplierPriceFactor = 1.0f;
};
