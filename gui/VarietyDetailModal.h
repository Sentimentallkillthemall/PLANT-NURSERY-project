#pragma once

#include "Nursery.h"

class GuiApp;
class BuyerCatalogTab;

class VarietyDetailModal {
public:
    VarietyDetailModal(GuiApp& app, Nursery& nursery, BuyerCatalogTab& buyerCatalog);
    void draw();
    void open(int varietyId);

private:
    void drawVarietyCharacteristics(const Variety& var);
    GuiApp& app;
    Nursery& nursery;
    BuyerCatalogTab& buyerCatalog;
    int selectedVarietyId = -1;
    bool showVarietyDetail = false;
};
