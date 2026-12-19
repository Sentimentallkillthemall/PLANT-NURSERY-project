#pragma once

#include "AuthService.h"
#include "BatchesTab.h"
#include "DashboardTab.h"
#include "LocationsTab.h"
#include "LoginScreen.h"
#include "Nursery.h"
#include "SuppliersTab.h"
#include "TextureCache.h"
#include "imgui.h"
#include <string>
#include <vector>
#include <windows.h>

LRESULT CALLBACK NurseryWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

class GuiApp {
public:
    int run(HINSTANCE hInstance, int nCmdShow);

    Nursery& getNursery() { return nursery; }
    AuthService& getAuth() { return auth; }
    TextureCache& getTextures() { return textures; }
    ImFont* getPlayfairFont() const { return playfairFont; }
    ImFont* getPlayfairBold() const { return playfairBold; }
    ImFont* getPlayfairLarge() const { return playfairLarge; }
    ImFont* getInterRegular() const { return interRegular; }
    ImFont* getInterSemiBold() const { return interSemiBold; }
    ImFont* getInterBold() const { return interBold; }
    ImFont* getInterHeader() const { return interHeader; }
    void showError(const char* msg);
    void drawError();
    void startSession(const UserAccount& u);
    void endSession();

private:
    void seedData();
    void drawBuyerCatalog();
    void drawPlantsTab();
    void drawVarietiesTab();
    void drawOrdersTab();
    void drawPlantDetail();
    void drawVarietyDetail();
    bool tryAddVarietyToCart(int varietyId);

    Nursery nursery;
    AuthService auth;
    TextureCache textures;
    LoginScreen loginScreen{*this, auth};
    DashboardTab dashboardTab{*this, nursery};
    BatchesTab batchesTab{*this, nursery};
    LocationsTab locationsTab{*this, nursery};
    SuppliersTab suppliersTab{*this, nursery};

    ImFont* playfairFont = nullptr;
    ImFont* playfairBold = nullptr;
    ImFont* playfairLarge = nullptr;
    ImFont* interRegular = nullptr;
    ImFont* interSemiBold = nullptr;
    ImFont* interBold = nullptr;
    ImFont* interHeader = nullptr;

    char buf1[256] = "", buf2[256] = "", buf3[256] = "";
    char orderClient[256] = "", orderPhone[256] = "";
    char errorMsg[512] = "";
    int intVal = 0;
    int orderPlantId = 0;
    int orderIdVal = 0;
    int selectedPlantId = -1;
    int locationIdVal = 0;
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
    int selectedVarietyId = -1;
    int orderQty = 1;
    bool showPlantDetail = false;
    bool showVarietyDetail = false;
    int currentTab = 0;
    std::vector<int> cartPlantIds;
    std::vector<int> buyerCart;
    int plantsSortIdx = 0;
    bool ordersMineOnly = false;
    int lastBuyerOrderId = -1;
    char lastBuyerOrderInfo[512] = "";
    bool showBuyerOrderSuccess = false;
    char varietyImageBuf[256] = "";
};
