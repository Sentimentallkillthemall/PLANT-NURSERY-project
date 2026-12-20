#include "SuppliersTab.h"
#include "FileManager.h"
#include "GuiApp.h"
#include "GuiUtils.h"
#include "Utils.h"
#include "exceptions/NurseryException.h"
#include <string>

SuppliersTab::SuppliersTab(GuiApp& app_, Nursery& nursery_) : app(app_), nursery(nursery_) {}

void SuppliersTab::draw() {
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.44f, 0.83f, 0.46f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.50f, 0.87f, 0.52f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.38f, 0.78f, 0.41f, 1.0f));
    if (ImGui::Button("Добавить поставщика")) ImGui::OpenPopup("Добавление поставщика");
    ImGui::PopStyleColor(3);
    if (ImGui::BeginTable("SuppliersTable", 8, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY)) {
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableSetupColumn("ID", ImGuiTableColumnFlags_WidthFixed, 40.0f);
        ImGui::TableSetupColumn("Название");
        ImGui::TableSetupColumn("Страна");
        ImGui::TableSetupColumn("Телефон");
        ImGui::TableSetupColumn("Email");
        ImGui::TableSetupColumn("Специализация");
        ImGui::TableSetupColumn("Качество");
        ImGui::TableSetupColumn("Наценка");
        ImGui::TableHeadersRow();
        for (const auto& s : nursery.getSuppliers()) {
            ImGui::TableNextRow();
            ImGui::TableNextColumn(); ImGui::Text("%d", s.getId());
            ImGui::TableNextColumn(); ImGui::Text("%s", s.getName().c_str());
            ImGui::TableNextColumn(); ImGui::Text("%s", s.getCountry().c_str());
            ImGui::TableNextColumn(); ImGui::Text("%s", s.getPhone().c_str());
            ImGui::TableNextColumn(); ImGui::Text("%s", s.getEmail().c_str());
            ImGui::TableNextColumn(); ImGui::Text("%s", s.getSpecialization().c_str());
            ImGui::TableNextColumn(); ImGui::Text("%.0f%%", s.getQuality() * 100.0);
            ImGui::TableNextColumn(); ImGui::Text("%.2f", s.getPriceFactor());
        }
        ImGui::EndTable();
    }
    if (ImGui::BeginPopupModal("Добавление поставщика", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::InputText("Название", buf6, sizeof(buf6));
        ImGui::InputText("Телефон", buf7, sizeof(buf7));
        if (buf7[0] != '\0' && !isValidPhone(buf7)) {
            ImGui::TextColored(ImVec4(0.620f, 0.165f, 0.169f, 1.0f), "Неверный формат телефона. Пример: +34-91-555-01-23");
        }
        ImGui::InputText("Email", buf8, sizeof(buf8));
        ImGui::InputText("Специализация", buf9, sizeof(buf9));
        ImGui::InputText("Страна", bufCountry, sizeof(bufCountry));
        ImGui::InputFloat("Качество (%)", &supplierQualityPct);
        ImGui::InputFloat("Наценка (0.8-1.5)", &supplierPriceFactor);
        if (ImGui::Button("Добавить")) {
            try {
                nursery.addSupplier(buf6, buf7, buf8, buf9, bufCountry, supplierQualityPct / 100.0f, supplierPriceFactor);
                {
                    char msg[256];
                    snprintf(msg, sizeof(msg), "Добавлен поставщик: %s (%s)", buf6, bufCountry);
                    FileManager::writeLog(msg);
                }
                buf6[0] = '\0';
                buf7[0] = '\0';
                buf8[0] = '\0';
                buf9[0] = '\0';
                bufCountry[0] = '\0';
                ImGui::CloseCurrentPopup();
            } catch (const NurseryException& e) { app.showError(e.what()); }
        }
        ImGui::SameLine();
        if (ImGui::Button("Отмена")) ImGui::CloseCurrentPopup();
        ImGui::EndPopup();
    }
}

