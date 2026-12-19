#pragma once

#include "Nursery.h"

class GuiApp;
class TextureCache;

class VarietiesTab {
public:
    VarietiesTab(GuiApp& app, Nursery& nursery, TextureCache& textures);
    void draw();

private:
    GuiApp& app;
    Nursery& nursery;
    TextureCache& textures;

    char buf1[256] = "";
    char buf3[256] = "";
    int intVal = 0;
    int varietyTypeIdx = 0;
    int varietyLocIdx = 0;
    int lightIdx = 1;
    float priceVal = 0.0f;
    float heightVal = 2.5f;
    int bloomIdx = 0;
    float crownVal = 1.2f;
    int growthIdx = 0;
    int editVarietyId = -1;
    char editName[256] = "";
    char editColor[256] = "";
    int editAdapt = 0;
    int editLightIdx = 1;
    int editLocIdx = 0;
    float editPrice = 0.0f;
    float editHeight = 0.0f;
    int editBloomIdx = 0;
    float editCrown = 0.0f;
    int editGrowthIdx = 0;
    int arrivalSupplierIdx = 0;
    int arrivalLocationIdx = -1;
    int arrivalQty = 1;
    float arrivalCost = 0.0f;
    int arrivalVarietyId = -1;
    char varietyImageBuf[256] = "";
};
