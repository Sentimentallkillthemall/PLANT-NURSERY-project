#include "BuyerCatalogTab.h"
#include "FileManager.h"
#include "GuiApp.h"
#include "GuiUtils.h"
#include "Utils.h"
#include "VarietyDetailModal.h"
#include "exceptions/NurseryException.h"
#include <algorithm>
#include <cstdio>
#include <string>

BuyerCatalogTab::BuyerCatalogTab(GuiApp& app_, Nursery& nursery_, VarietyDetailModal& varietyDetail_)
    : app(app_), nursery(nursery_), varietyDetail(varietyDetail_) {}

bool BuyerCatalogTab::tryAddVarietyToCart(int varietyId) {
    for (auto* p : nursery.getPlants()) {
        if (p->getVarietyId() != varietyId) continue;
        if (!p->isSellable(nursery.getCurrentDate())) continue;
        if (std::find(buyerCart.begin(), buyerCart.end(), p->getId()) != buyerCart.end()) continue;
        buyerCart.push_back(p->getId());
        return true;
    }
    return false;
}

void BuyerCatalogTab::draw() {
    app.drawError();
    auto stocks = nursery.stockByVariety();
    float availW = ImGui::GetContentRegionAvail().x;
    float cardW = 280.0f;
    float spacing = 24.0f;
    int cols = (int)((availW + spacing) / (cardW + spacing));
    if (cols < 1) cols = 1;
    int col = 0;
    for (const auto& s : stocks) {
        auto* var = static_cast<const Variety*>(nullptr);
        for (const auto& v : nursery.getVarieties()) if (v.getId() == s.varietyId) { var = &v; break; }
        if (!var) continue;
        if (col > 0) ImGui::SameLine(0, spacing);
        ImGui::BeginGroup();
        GLuint tex = app.getTextures().getVarietyTexture(s.varietyId);
        float cardH = cardW * 1.15f;
        if (tex) {
            ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(0, 0));
            ImVec2 uv0;
            ImVec2 uv1;
            GuiUtils::calcTextureUV(tex, cardW, cardH, uv0, uv1);
            if (ImGui::ImageButton(("##card" + std::to_string(s.varietyId)).c_str(), (ImTextureID)tex, ImVec2(cardW, cardH), uv0, uv1)) {
                varietyDetail.open(s.varietyId);
                
            }
            ImGui::PopStyleVar();
        } else {
            ImGui::Dummy(ImVec2(cardW, cardH));
            ImGui::Text("[фото]");
        }
        ImGui::PushFont(app.getInterSemiBold());
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.09f, 0.26f, 0.20f, 1.0f));
        ImGui::Text("%s", var->getName().c_str());
        ImGui::PopStyleColor();
        ImGui::PopFont();
        ImGui::PushFont(app.getInterRegular());
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.35f, 0.38f, 0.33f, 1.0f));
        ImGui::Text("%s", var->getPlantType().c_str());
        ImGui::PopStyleColor();
        ImGui::PopFont();
        ImGui::PushFont(app.getInterBold());
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.18f, 0.35f, 0.15f, 1.0f));
        ImGui::Text("%.2f BYN", GuiUtils::varietyEffectivePrice(nursery, s.varietyId));
        ImGui::PopStyleColor();
        ImGui::PopFont();
        ImGui::SameLine();
        float btnX = ImGui::GetCursorPosX() + (cardW - 110.0f - (ImGui::GetCursorPosX() - ImGui::GetCursorPosX()));
        (void)btnX;
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.702f, 0.820f, 0.686f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.761f, 0.878f, 0.745f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.65f, 0.78f, 0.63f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.08f, 0.21f, 0.10f, 1.0f));
        if (ImGui::Button(("+ В заказ##" + std::to_string(s.varietyId)).c_str(), ImVec2(110, 36))) {
            if (!tryAddVarietyToCart(s.varietyId)) app.showError("Нет готовых растений этого сорта");
        }
        ImGui::PopStyleColor(4);
        ImGui::EndGroup();
        ++col;
        if (col >= cols) {
            col = 0;
            ImGui::Dummy(ImVec2(0, 20));
        }
    }
    ImGui::Separator();
    double cartSum = 0.0;
    for (int pid : buyerCart) {
        Plant* p = nursery.findPlant(pid);
        if (p) cartSum += p->effectivePrice(nursery.getCurrentDate());
    }
    ImGui::Text("Корзина: %d растений, сумма: %.2f BYN", (int)buyerCart.size(), cartSum);
    ImGui::SameLine();
    if (ImGui::Button("Оформить заказ")) ImGui::OpenPopup("Оформление заказа");
    {
        const Order* myOrder = nullptr;
        for (const auto& o : nursery.getOrders()) {
            if (!app.getAuth().getCurrentUserName().empty() && o.getClientName() == app.getAuth().getCurrentUserName()) myOrder = &o;
        }
        if (myOrder) {
            ImGui::Dummy(ImVec2(0, 6));
            ImVec2 panelMin = ImGui::GetCursorScreenPos();
            float panelW = ImGui::GetContentRegionAvail().x;
            ImGui::BeginChild("BuyerOrderStatus", ImVec2(panelW, 64), true);
            ImGui::PushFont(app.getInterSemiBold());
            ImGui::Text("Ваш заказ №%d", myOrder->getId());
            ImGui::PopFont();
            ImGui::SameLine();
            ImGui::Text("·");
            ImGui::SameLine();
            GuiUtils::coloredText(myOrder->getStatus());
            ImGui::SameLine();
            ImGui::Text("· срок до %s · сумма %.2f BYN", myOrder->getDueDate().c_str(), myOrder->getTotal());
            if (myOrder->isOverdue(nursery.getCurrentDate())) {
                ImGui::SameLine();
                ImGui::TextColored(ImVec4(0.620f, 0.165f, 0.169f, 1.0f), "(просрочен)");
            }
            ImGui::TextDisabled("Статус обновляет администратор питомника");
            ImGui::EndChild();
            ImDrawList* dl = ImGui::GetWindowDrawList();
            ImVec2 panelMax = ImGui::GetItemRectMax();
            dl->AddRect(panelMin, panelMax, IM_COL32(179, 209, 175, 255), 8.0f, 0, 2.0f);
        }
    }
    if (ImGui::BeginPopupModal("Оформление заказа", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::PushFont(app.getPlayfairFont());
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.18f, 0.35f, 0.15f, 1.0f));
        ImGui::Text("Ваша корзина");
        ImGui::PopStyleColor();
        ImGui::PopFont();
        ImGui::Separator();
        if (buyerCart.empty()) {
            ImGui::TextDisabled("Корзина пуста");
        } else if (ImGui::BeginTable("BuyerCartTable", 4, ImGuiTableFlags_NoBordersInBody)) {
            ImGui::TableSetupColumn("Фото", ImGuiTableColumnFlags_WidthFixed, 64.0f);
            ImGui::TableSetupColumn("Сорт");
            ImGui::TableSetupColumn("Цена", ImGuiTableColumnFlags_WidthFixed, 120.0f);
            ImGui::TableSetupColumn("Действие", ImGuiTableColumnFlags_WidthFixed, 90.0f);
            for (size_t i = 0; i < buyerCart.size(); ) {
                Plant* p = nursery.findPlant(buyerCart[i]);
                if (!p) { buyerCart.erase(buyerCart.begin() + i); continue; }
                const Variety* var = nullptr;
                for (const auto& v : nursery.getVarieties()) if (v.getId() == p->getVarietyId()) { var = &v; break; }
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                GLuint tex = app.getTextures().getVarietyTexture(p->getVarietyId());
                if (tex) {
                    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(0, 0));
                    ImGui::Image((ImTextureID)tex, ImVec2(56, 56));
                    ImGui::PopStyleVar();
                    ImVec2 imgMin = ImGui::GetItemRectMin();
                    ImVec2 imgMax = ImGui::GetItemRectMax();
                    ImDrawList* dl = ImGui::GetWindowDrawList();
                    dl->AddRect(imgMin, imgMax, IM_COL32(179, 209, 175, 255), 6.0f, 0, 1.5f);
                } else {
                    ImGui::TextDisabled("[фото]");
                }
                ImGui::TableNextColumn();
                ImGui::PushFont(app.getInterSemiBold());
                ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.09f, 0.26f, 0.20f, 1.0f));
                ImGui::Text("%s", GuiUtils::varietyName(nursery, p->getVarietyId()).c_str());
                ImGui::PopStyleColor();
                ImGui::PopFont();
                if (var) {
                    ImGui::PushFont(app.getInterRegular());
                    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.35f, 0.38f, 0.33f, 1.0f));
                    ImGui::Text("%s", var->getPlantType().c_str());
                    ImGui::PopStyleColor();
                    ImGui::PopFont();
                }
                ImGui::TableNextColumn();
                ImGui::PushFont(app.getInterBold());
                ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.18f, 0.35f, 0.15f, 1.0f));
                ImGui::Text("%.2f BYN", p->effectivePrice(nursery.getCurrentDate()));
                ImGui::PopStyleColor();
                ImGui::PopFont();
                ImGui::TableNextColumn();
                ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.961f, 0.839f, 0.839f, 1.0f));
                ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.941f, 0.800f, 0.800f, 1.0f));
                ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.922f, 0.761f, 0.761f, 1.0f));
                ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.45f, 0.12f, 0.12f, 1.0f));
                if (ImGui::Button(("Убрать##" + std::to_string(p->getId())).c_str())) {
                    buyerCart.erase(buyerCart.begin() + i);
                    ImGui::PopStyleColor(4);
                    continue;
                }
                ImGui::PopStyleColor(4);
                ++i;
            }
            ImGui::EndTable();
        }
        ImGui::Text("Итого: %.2f BYN", cartSum);
        if (orderClient[0] == '\0' && !app.getAuth().getCurrentUserName().empty()) {
            strncpy_s(orderClient, app.getAuth().getCurrentUserName().c_str(), sizeof(orderClient) - 1);
        }
        if (orderPhone[0] == '\0' && !app.getAuth().getCurrentUserPhone().empty()) {
            strncpy_s(orderPhone, app.getAuth().getCurrentUserPhone().c_str(), sizeof(orderPhone) - 1);
        }
        ImGui::InputText("Имя", orderClient, sizeof(orderClient));
        ImGui::InputText("Телефон", orderPhone, sizeof(orderPhone));
        bool phoneOk = isValidPhone(orderPhone);
        if (orderPhone[0] != '\0' && !phoneOk) {
            ImGui::TextColored(ImVec4(0.620f, 0.165f, 0.169f, 1.0f), "Неверный формат телефона. Пример: +375-29-123-45-67");
        }
        bool canCreate = orderClient[0] != '\0' && phoneOk && !buyerCart.empty();
        if (!canCreate) ImGui::TextColored(ImVec4(0.541f, 0.325f, 0.0f, 1.0f), "Имя, телефон и растения обязательны");
        if (ImGui::Button("Подтвердить заказ")) {
            if (!canCreate) { app.showError("Заполните имя, телефон и выберите растения"); }
            else {
                try {
                    std::vector<OrderItem> items;
                    for (int pid : buyerCart) items.push_back({pid, -1, 1, 0.0});
                    int newOrderId = nursery.createOrder(orderClient, orderPhone, items);
                    {
                        char msg[256];
                        snprintf(msg, sizeof(msg), "Создан заказ ID %d: %s, растений: %d", newOrderId, orderClient, (int)items.size());
                        FileManager::writeLog(msg);
                    }
                    const Order* created = nullptr;
                    for (const auto& o : nursery.getOrders()) if (o.getId() == newOrderId) { created = &o; break; }
                    lastBuyerOrderId = newOrderId;
                    if (created) {
                        snprintf(lastBuyerOrderInfo, sizeof(lastBuyerOrderInfo),
                                 "Заказ №%d создан.\nРастений: %d · Сумма: %.2f BYN\nСрок выполнения: до %s",
                                 created->getId(), (int)created->getItems().size(), created->getTotal(), created->getDueDate().c_str());
                    } else {
                        snprintf(lastBuyerOrderInfo, sizeof(lastBuyerOrderInfo), "Заказ №%d создан.", newOrderId);
                    }
                    showBuyerOrderSuccess = true;
                    orderClient[0] = '\0';
                    orderPhone[0] = '\0';
                    buyerCart.clear();
                    ImGui::CloseCurrentPopup();
                } catch (const NurseryException& e) { app.showError(e.what()); }
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("Отмена")) ImGui::CloseCurrentPopup();
        ImGui::EndPopup();
    }
    if (showBuyerOrderSuccess) {
        ImGui::OpenPopup("Заказ оформлен");
        ImGui::SetNextWindowSize(ImVec2(420, 0), ImGuiCond_Always);
        if (ImGui::BeginPopupModal("Заказ оформлен", &showBuyerOrderSuccess, ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::PushFont(app.getPlayfairFont());
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.18f, 0.35f, 0.15f, 1.0f));
            ImGui::Text("Спасибо за заказ!");
            ImGui::PopStyleColor();
            ImGui::PopFont();
            ImGui::Separator();
            ImGui::TextWrapped("%s", lastBuyerOrderInfo);
            ImGui::Dummy(ImVec2(0, 6));
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.18f, 0.35f, 0.15f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.22f, 0.42f, 0.19f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.15f, 0.31f, 0.13f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.98f, 0.97f, 0.95f, 1.0f));
            if (ImGui::Button("Отлично", ImVec2(-1, 42))) {
                showBuyerOrderSuccess = false;
                ImGui::CloseCurrentPopup();
            }
            ImGui::PopStyleColor(4);
            ImGui::EndPopup();
        }
    }
}


void BuyerCatalogTab::clearCart() {
    buyerCart.clear();
}

void BuyerCatalogTab::addToCart(int plantId) {
    buyerCart.push_back(plantId);
}

bool BuyerCatalogTab::containsInCart(int plantId) const {
    return std::find(buyerCart.begin(), buyerCart.end(), plantId) != buyerCart.end();
}

