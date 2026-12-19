#pragma once

#include "AuthService.h"
#include "BatchesTab.h"
#include "BuyerCatalogTab.h"
#include "DashboardTab.h"
#include "LocationsTab.h"
#include "LoginScreen.h"
#include "Nursery.h"
#include "OrdersTab.h"
#include "PlantsTab.h"
#include "SuppliersTab.h"
#include "TextureCache.h"
#include "VarietiesTab.h"
#include "VarietyDetailModal.h"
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
    void drawPlantDetail();
    void openPlantDetail(int plantId);
    std::vector<int>& getBuyerCart() { return buyerCatalogTab.getCart(); }

private:
    void seedData();

    Nursery nursery;
    AuthService auth;
    TextureCache textures;
    LoginScreen loginScreen{*this, auth};
    DashboardTab dashboardTab{*this, nursery};
    BatchesTab batchesTab{*this, nursery};
    LocationsTab locationsTab{*this, nursery};
    SuppliersTab suppliersTab{*this, nursery};
    BuyerCatalogTab buyerCatalogTab{*this, nursery, varietyDetailModal};
    VarietyDetailModal varietyDetailModal{*this, nursery, buyerCatalogTab};
    PlantsTab plantsTab{*this, nursery, varietyDetailModal};
    VarietiesTab varietiesTab{*this, nursery, textures};
    OrdersTab ordersTab{*this, nursery};

    ImFont* playfairFont = nullptr;
    ImFont* playfairBold = nullptr;
    ImFont* playfairLarge = nullptr;
    ImFont* interRegular = nullptr;
    ImFont* interSemiBold = nullptr;
    ImFont* interBold = nullptr;
    ImFont* interHeader = nullptr;

    char errorMsg[512] = "";
    int selectedPlantId = -1;
    bool showPlantDetail = false;
    int currentTab = 0;
};
