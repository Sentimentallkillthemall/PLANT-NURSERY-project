#pragma once

#include "Nursery.h"
#include <vector>

class GuiApp;
class VarietyDetailModal;

class BuyerCatalogTab {
public:
    BuyerCatalogTab(GuiApp& app, Nursery& nursery, VarietyDetailModal& varietyDetail);
    void draw();
    bool tryAddVarietyToCart(int varietyId);
    void clearCart();
    void addToCart(int plantId);
    bool containsInCart(int plantId) const;
    std::vector<int>& getCart() { return buyerCart; }

private:
    GuiApp& app;
    Nursery& nursery;
    VarietyDetailModal& varietyDetail;

    std::vector<int> buyerCart;
    char orderClient[256] = "";
    char orderPhone[256] = "";
    int lastBuyerOrderId = -1;
    char lastBuyerOrderInfo[512] = "";
    bool showBuyerOrderSuccess = false;
};
