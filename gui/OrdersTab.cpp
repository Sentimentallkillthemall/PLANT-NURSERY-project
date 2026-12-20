#include "OrdersTab.h"
#include "FileManager.h"
#include "GuiApp.h"
#include "GuiUtils.h"
#include "Utils.h"
#include "exceptions/NurseryException.h"
#include <algorithm>
#include <string>

OrdersTab::OrdersTab(GuiApp& app_, Nursery& nursery_) : app(app_), nursery(nursery_) {}

void OrdersTab::draw() {
    app.drawError();
    if (!app.getAuth().isAdmin()) {
        if (ImGui::Button("Создать заказ")) { cartPlantIds.clear(); ImGui::OpenPopup("Создание заказа"); }
        ImGui::SameLine();
        ImGui::Checkbox("Только мои заказы", &ordersMineOnly);
    }
    int cols = app.getAuth().isAdmin() ? 7 : 6;
    if (ImGui::BeginTable("OrdersTable", cols, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY)) {
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableSetupColumn("ID");
        ImGui::TableSetupColumn("Клиент");
        ImGui::TableSetupColumn("Дата");
        ImGui::TableSetupColumn("Срок");
        ImGui::TableSetupColumn("Статус");
        ImGui::TableSetupColumn("Сумма");
        if (app.getAuth().isAdmin()) ImGui::TableSetupColumn("Действие", ImGuiTableColumnFlags_WidthFixed, 220.0f);
        ImGui::TableHeadersRow();
        for (const auto& o : nursery.getOrders()) {
            if (!app.getAuth().isAdmin() && ordersMineOnly && o.getClientName() != app.getAuth().getCurrentUserName()) continue;
            ImGui::TableNextRow();
            ImGui::TableNextColumn(); ImGui::Text("%d", o.getId());
            ImGui::TableNextColumn(); ImGui::Text("%s", o.getClientName().c_str());
            ImGui::TableNextColumn(); ImGui::Text("%s", o.getDate().c_str());
            ImGui::TableNextColumn();
            if (o.isOverdue(nursery.getCurrentDate()))
                ImGui::TextColored(ImVec4(1.0f, 0.3f, 0.3f, 1.0f), "%s (!)", o.getDueDate().c_str());
            else
                ImGui::Text("%s", o.getDueDate().c_str());
            ImGui::TableNextColumn(); GuiUtils::coloredText(o.getStatus());
            ImGui::TableNextColumn(); ImGui::Text("%.2f BYN", o.getTotal());
            if (app.getAuth().isAdmin()) {
                ImGui::TableNextColumn();
                if (o.getStatus() != "ВЫПОЛНЕН" && o.getStatus() != "ОТМЕНЁН") {
                    if (ImGui::Button(("Продвинуть##" + std::to_string(o.getId())).c_str())) {
                        try {
                            nursery.advanceOrder(o.getId());
                            char msg[256];
                            snprintf(msg, sizeof(msg), "Заказ ID %d продвинут, статус: %s", o.getId(), o.getStatus().c_str());
                            FileManager::writeLog(msg);
                        }
                        catch (const NurseryException& e) { app.showError(e.what()); }
                    }
                    if (o.getStatus() == "НОВЫЙ" || o.getStatus() == "СОБРАН") {
                        ImGui::SameLine();
                        if (ImGui::Button(("Отменить##" + std::to_string(o.getId())).c_str())) {
                            try {
                                nursery.cancelOrder(o.getId());
                                char msg[256];
                                snprintf(msg, sizeof(msg), "Заказ ID %d отменён, статус: %s", o.getId(), o.getStatus().c_str());
                                FileManager::writeLog(msg);
                            }
                            catch (const NurseryException& e) { app.showError(e.what()); }
                        }
                    }
                }
            }
        }
        ImGui::EndTable();
    }
    if (ImGui::BeginPopupModal("Создание заказа", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        if (orderClient[0] == '\0' && !app.getAuth().getCurrentUserName().empty()) {
            strncpy_s(orderClient, app.getAuth().getCurrentUserName().c_str(), sizeof(orderClient) - 1);
        }
        if (orderPhone[0] == '\0' && !app.getAuth().getCurrentUserPhone().empty()) {
            strncpy_s(orderPhone, app.getAuth().getCurrentUserPhone().c_str(), sizeof(orderPhone) - 1);
        }
        ImGui::InputText("Имя клиента", orderClient, sizeof(orderClient));
        ImGui::InputText("Телефон", orderPhone, sizeof(orderPhone));
        ImGui::Separator();
        ImGui::Text("Готовые растения (клик — добавить в заказ):");
        if (ImGui::BeginTable("ReadyPlants", 4, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY, ImVec2(0, 200))) {
            ImGui::TableSetupColumn("ID");
            ImGui::TableSetupColumn("Сорт");
            ImGui::TableSetupColumn("Цена");
            ImGui::TableSetupColumn("В заказе");
            ImGui::TableHeadersRow();
            for (auto* p : nursery.getPlants()) {
                if (p->getStatus() != "ГОТОВ К ПРОДАЖЕ" || p->getHealth() != "ЗДОРОВО") continue;
                bool inCart = std::find(cartPlantIds.begin(), cartPlantIds.end(), p->getId()) != cartPlantIds.end();
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                if (ImGui::Selectable(("##p" + std::to_string(p->getId())).c_str(), inCart, ImGuiSelectableFlags_SpanAllColumns)) {
                    if (inCart) cartPlantIds.erase(std::remove(cartPlantIds.begin(), cartPlantIds.end(), p->getId()), cartPlantIds.end());
                    else cartPlantIds.push_back(p->getId());
                }
                ImGui::SameLine();
                ImGui::Text("%d", p->getId());
                ImGui::TableNextColumn(); ImGui::Text("%s", GuiUtils::varietyName(nursery, p->getVarietyId()).c_str());
                ImGui::TableNextColumn(); ImGui::Text("%.2f BYN", p->effectivePrice(nursery.getCurrentDate()));
                ImGui::TableNextColumn(); ImGui::Text(inCart ? "Да" : "—");
            }
            ImGui::EndTable();
        }
        ImGui::Separator();
        double cartTotal = 0.0;
        for (int pid : cartPlantIds) {
            Plant* p = nursery.findPlant(pid);
            if (p) cartTotal += p->effectivePrice(nursery.getCurrentDate());
        }
        ImGui::Text("Выбрано: %d растений, сумма: %.2f BYN", (int)cartPlantIds.size(), cartTotal);
        bool phoneOk = isValidPhone(orderPhone);
        if (orderPhone[0] != '\0' && !phoneOk) {
            ImGui::TextColored(ImVec4(0.620f, 0.165f, 0.169f, 1.0f), "Неверный формат телефона. Пример: +375-29-123-45-67");
        }
        bool canCreate = orderClient[0] != '\0' && phoneOk && !cartPlantIds.empty();
        if (!canCreate) ImGui::TextColored(ImVec4(1.0f, 0.85f, 0.2f, 1.0f), "Имя, телефон и хотя бы одно растение обязательны");
        if (ImGui::Button("Создать")) {
            if (!canCreate) { app.showError("Заполните имя, телефон и выберите растения"); }
            else {
                try {
                    std::vector<OrderItem> items;
                    for (int pid : cartPlantIds) items.push_back({pid, -1, 1, 0.0});
                    int newOrderId = nursery.createOrder(orderClient, orderPhone, items);
                    {
                        char msg[256];
                        snprintf(msg, sizeof(msg), "Создан заказ ID %d: %s, растений: %d", newOrderId, orderClient, (int)items.size());
                        FileManager::writeLog(msg);
                    }
                    orderClient[0] = '\0';
                    orderPhone[0] = '\0';
                    cartPlantIds.clear();
                    ImGui::CloseCurrentPopup();
                } catch (const NurseryException& e) { app.showError(e.what()); }
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("Отмена")) { cartPlantIds.clear(); ImGui::CloseCurrentPopup(); }
        ImGui::EndPopup();
    }
}

