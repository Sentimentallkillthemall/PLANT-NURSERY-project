#include "LocationsTab.h"
#include "FileManager.h"
#include "GuiApp.h"
#include "GuiUtils.h"
#include "exceptions/NurseryException.h"
#include <cstdio>
#include <string>

LocationsTab::LocationsTab(GuiApp& app_, Nursery& nursery_) : app(app_), nursery(nursery_) {}

void LocationsTab::draw() {
    app.drawError();
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.44f, 0.83f, 0.46f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.50f, 0.87f, 0.52f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.38f, 0.78f, 0.41f, 1.0f));
    if (ImGui::Button("Добавить место")) ImGui::OpenPopup("Добавление места");
    ImGui::PopStyleColor(3);
    if (ImGui::BeginTable("LocationsTable", 6, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY)) {
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableSetupColumn("ID");
        ImGui::TableSetupColumn("Название");
        ImGui::TableSetupColumn("Тип");
        ImGui::TableSetupColumn("Заполнено");
        ImGui::TableSetupColumn("Освещённость");
        ImGui::TableSetupColumn("Действие");
        ImGui::TableHeadersRow();
        for (const auto& l : nursery.getLocations()) {
            ImGui::TableNextRow();
            ImGui::TableNextColumn(); ImGui::Text("%d", l.getId());
            ImGui::TableNextColumn(); ImGui::Text("%s", l.getName().c_str());
            ImGui::TableNextColumn(); ImGui::Text("%s", l.getType().c_str());
            ImGui::TableNextColumn();
            float frac = l.getCapacity() > 0 ? (float)l.getOccupied() / l.getCapacity() : 0.0f;
            char label[64];
            snprintf(label, sizeof(label), "%d/%d", l.getOccupied(), l.getCapacity());
            ImVec2 barMin = ImGui::GetCursorScreenPos();
            ImGui::ProgressBar(frac, ImVec2(150, 0), "");
            ImVec2 barMax = ImGui::GetItemRectMax();
            ImVec2 textSize = ImGui::CalcTextSize(label);
            ImVec2 textPos(barMin.x + (150.0f - textSize.x) * 0.5f, barMin.y + (barMax.y - barMin.y - textSize.y) * 0.5f);
            ImGui::GetWindowDrawList()->AddText(textPos, IM_COL32(20, 40, 25, 255), label);
            ImGui::TableNextColumn(); ImGui::Text("%s", l.getLightLevel().c_str());
            ImGui::TableNextColumn();
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.44f, 0.83f, 0.46f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.50f, 0.87f, 0.52f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.38f, 0.78f, 0.41f, 1.0f));
            if (ImGui::Button(("Удалить##" + std::to_string(l.getId())).c_str())) {
                try {
                    nursery.removeLocation(l.getId());
                    char msg[256];
                    snprintf(msg, sizeof(msg), "Удалено место ID %d: %s", l.getId(), l.getName().c_str());
                    FileManager::writeLog(msg);
                }
                catch (const NurseryException& e) { app.showError(e.what()); }
            }
            ImGui::PopStyleColor(3);
        }
        ImGui::EndTable();
    }
    if (ImGui::BeginPopupModal("Добавление места", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::InputText("Название", buf4, sizeof(buf4));
        const char* locTypes[] = { "теплица", "оранжерея", "открытый грунт" };
        ImGui::Combo("Тип", &varietyLocIdx, locTypes, 3);
        ImGui::InputInt("Вместимость", &intVal);
        const char* locLight[] = { "низкая", "средняя", "высокая" };
        ImGui::Combo("Освещённость", &lightIdx, locLight, 3);
        if (ImGui::Button("Добавить")) {
            try {
                if (varietyLocIdx < 0 || varietyLocIdx >= 3) varietyLocIdx = 0;
                if (lightIdx < 0 || lightIdx >= 3) lightIdx = 1;
                nursery.addLocation(buf4, locTypes[varietyLocIdx], intVal, locLight[lightIdx]);
                {
                    char msg[256];
                    snprintf(msg, sizeof(msg), "Добавлено место: %s (%s)", buf4, locTypes[varietyLocIdx]);
                    FileManager::writeLog(msg);
                }
                buf4[0] = '\0';
                ImGui::CloseCurrentPopup();
            } catch (const NurseryException& e) { app.showError(e.what()); }
        }
        ImGui::SameLine();
        if (ImGui::Button("Отмена")) ImGui::CloseCurrentPopup();
        ImGui::EndPopup();
    }
}

