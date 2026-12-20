#include "VarietiesTab.h"
#include "FileManager.h"
#include "GuiApp.h"
#include "GuiUtils.h"
#include "exceptions/NurseryException.h"
#include <cstdio>
#include <string>

VarietiesTab::VarietiesTab(GuiApp& app_, Nursery& nursery_, TextureCache& textures_)
    : app(app_), nursery(nursery_), textures(textures_) {}

void VarietiesTab::draw() {
    app.drawError();
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.44f, 0.83f, 0.46f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.50f, 0.87f, 0.52f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.38f, 0.78f, 0.41f, 1.0f));
    if (ImGui::Button("Добавить сорт")) ImGui::OpenPopup("Добавление сорта");
    ImGui::PopStyleColor(3);
    if (ImGui::BeginTable("VarietiesTable", 9, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY)) {
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableSetupColumn("ID", ImGuiTableColumnFlags_WidthFixed, 40);
        ImGui::TableSetupColumn("НАЗВАНИЕ");
        ImGui::TableSetupColumn("ТИП");
        ImGui::TableSetupColumn("ЦВЕТ");
        ImGui::TableSetupColumn("АДАПТАЦИЯ");
        ImGui::TableSetupColumn("ОСВЕЩЁННОСТЬ");
        ImGui::TableSetupColumn("МЕСТО");
        ImGui::TableSetupColumn("ЦЕНА");
        if (app.getAuth().isAdmin()) ImGui::TableSetupColumn("Действие", ImGuiTableColumnFlags_WidthFixed, 110);
        ImGui::PushFont(app.getInterHeader());
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.42f, 0.46f, 0.35f, 1.0f));
        ImGui::TableHeadersRow();
        ImGui::PopStyleColor();
        ImGui::PopFont();
        for (const auto& v : nursery.getVarieties()) {
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::Text("%d", v.getId());
            if (ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) {
                arrivalVarietyId = v.getId();
            }
            ImGui::TableNextColumn();
            ImGui::PushFont(app.getInterSemiBold());
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.09f, 0.26f, 0.20f, 1.0f));
            ImGui::Text("%s", v.getName().c_str());
            ImGui::PopStyleColor();
            ImGui::PopFont();
            if (ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) {
                arrivalVarietyId = v.getId();
            }
            ImGui::TableNextColumn(); ImGui::Text("%s", v.getPlantType().c_str());
            ImGui::TableNextColumn(); ImGui::Text("%s", v.getColor().c_str());
            ImGui::TableNextColumn(); ImGui::Text("%d дн", v.getAdaptationDays());
            ImGui::TableNextColumn(); ImGui::Text("%s", v.getLightRequirement().c_str());
            ImGui::TableNextColumn(); ImGui::Text("%s", v.getPreferredLocation().c_str());
            ImGui::TableNextColumn();
            ImGui::PushFont(app.getInterBold());
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.18f, 0.35f, 0.15f, 1.0f));
            ImGui::Text("%.2f", v.getPrice());
            ImGui::PopStyleColor();
            ImGui::PopFont();
            ImGui::SameLine();
            ImGui::PushFont(app.getInterRegular());
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.55f, 0.58f, 0.52f, 1.0f));
            ImGui::Text("BYN");
            ImGui::PopStyleColor();
            ImGui::PopFont();
            if (app.getAuth().isAdmin()) {
                ImGui::TableNextColumn();
                if (ImGui::Button(("Изменить##" + std::to_string(v.getId())).c_str())) {
                    editVarietyId = v.getId();
                    strncpy_s(editName, v.getName().c_str(), sizeof(editName) - 1);
                    strncpy_s(editColor, v.getColor().c_str(), sizeof(editColor) - 1);
                    editAdapt = v.getAdaptationDays();
                    editLightIdx = 1;
                    if (v.getLightRequirement() == "низкая") editLightIdx = 0;
                    if (v.getLightRequirement() == "высокая") editLightIdx = 2;
                    editLocIdx = 0;
                    if (v.getPreferredLocation() == "оранжерея") editLocIdx = 1;
                    if (v.getPreferredLocation() == "открытый грунт") editLocIdx = 2;
                    editPrice = (float)v.getPrice();
                    editHeight = (float)v.getHeightM();
                    editBloomIdx = 0;
                    if (v.getBloomPeriod() == "лето") editBloomIdx = 1;
                    if (v.getBloomPeriod() == "осень") editBloomIdx = 2;
                    if (v.getBloomPeriod() == "зима") editBloomIdx = 3;
                    editCrown = (float)v.getCrownDiameter();
                    editGrowthIdx = v.getGrowthForm() == "ампельный" ? 1 : (v.getGrowthForm() == "ползучий" ? 2 : 0);
                }
            }
        }
        ImGui::EndTable();
    }
    ImGui::Text("Двойной клик по строке — зарегистрировать поставку");
    if (arrivalVarietyId != -1 && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) {
        ImGui::OpenPopup("Регистрация поставки");
    }
    if (editVarietyId != -1) {
        ImGui::OpenPopup("Редактирование сорта");
    }
    if (ImGui::BeginPopupModal("Добавление сорта", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        const char* types[] = { "цветок", "кустарник", "дерево" };
        const char* lightLevels[] = { "низкая", "средняя", "высокая" };
        const char* locTypes[] = { "теплица", "оранжерея", "открытый грунт" };
        const char* bloomPeriods[] = { "весна", "лето", "осень", "зима" };
        const char* growthForms[] = { "прямостоячий", "ампельный", "ползучий" };
        auto label = [](const char* text) {
            ImGui::Text("%s", text);
            ImGui::SameLine();
            ImGui::SetCursorPosX(170.0f);
        };
        label("Название");
        ImGui::SetNextItemWidth(320.0f);
        ImGui::InputText("##name", buf1, sizeof(buf1));
        label("Тип");
        ImGui::SetNextItemWidth(320.0f);
        ImGui::Combo("##type", &varietyTypeIdx, types, 3);
        label("Цвет");
        ImGui::SetNextItemWidth(320.0f);
        ImGui::InputText("##color", buf3, sizeof(buf3));
        label("Адаптация (дн)");
        ImGui::SetNextItemWidth(320.0f);
        ImGui::InputInt("##adapt", &intVal);
        label("Освещённость");
        ImGui::SetNextItemWidth(320.0f);
        ImGui::Combo("##light", &lightIdx, lightLevels, 3);
        label("Тип места");
        ImGui::SetNextItemWidth(320.0f);
        ImGui::Combo("##loc", &varietyLocIdx, locTypes, 3);
        label("Цена (BYN)");
        ImGui::SetNextItemWidth(320.0f);
        ImGui::InputFloat("##price", &priceVal);
        if (varietyTypeIdx == 2) {
            label("Высота дерева (м) [0.3-5.0]");
            ImGui::SetNextItemWidth(320.0f);
            ImGui::InputFloat("##height", &heightVal);
        } else if (varietyTypeIdx == 0) {
            label("Период цветения");
            ImGui::SetNextItemWidth(320.0f);
            ImGui::Combo("##bloom", &bloomIdx, bloomPeriods, 4);
        } else if (varietyTypeIdx == 1) {
            label("Диаметр кроны (м) [0.2-3.0]");
            ImGui::SetNextItemWidth(320.0f);
            ImGui::InputFloat("##crown", &crownVal);
            label("Форма роста");
            ImGui::SetNextItemWidth(320.0f);
            ImGui::Combo("##growth", &growthIdx, growthForms, 3);
        }
        ImGui::Separator();
        if (ImGui::Button("Выбрать фото...")) {
            TextureCache::pickImageFile(varietyImageBuf, sizeof(varietyImageBuf));
        }
        ImGui::SameLine();
        ImGui::TextWrapped("%s", varietyImageBuf[0] != '\0' ? varietyImageBuf : "фото не выбрано");
        ImGui::Separator();
        if (ImGui::Button("Добавить")) {
            try {
                if (varietyTypeIdx < 0 || varietyTypeIdx >= 3) varietyTypeIdx = 0;
                if (lightIdx < 0 || lightIdx >= 3) lightIdx = 1;
                if (varietyLocIdx < 0 || varietyLocIdx >= 3) varietyLocIdx = 0;
                if (bloomIdx < 0 || bloomIdx >= 4) bloomIdx = 0;
                if (growthIdx < 0 || growthIdx >= 3) growthIdx = 0;
                nursery.addVariety(buf1, types[varietyTypeIdx], buf3, intVal, lightLevels[lightIdx], locTypes[varietyLocIdx], priceVal,
                                   heightVal, bloomPeriods[bloomIdx], crownVal, growthForms[growthIdx]);
                {
                    char msg[256];
                    snprintf(msg, sizeof(msg), "Добавлен сорт: %s (%s)", buf1, types[varietyTypeIdx]);
                    FileManager::writeLog(msg);
                }
                int newId = 0;
                for (const auto& v : nursery.getVarieties()) {
                    if (v.getId() > newId) newId = v.getId();
                }
                if (varietyImageBuf[0] != '\0') {
                    textures.setVarietyImagePath(newId, varietyImageBuf);
                    GLuint tex = textures.loadTexture(varietyImageBuf);
                    if (tex != 0) textures.cacheTexture(newId, tex);
                    varietyImageBuf[0] = '\0';
                }
                buf1[0] = '\0';
                buf3[0] = '\0';
                ImGui::CloseCurrentPopup();
            } catch (const NurseryException& e) { app.showError(e.what()); }
        }
        ImGui::SameLine();
        if (ImGui::Button("Отмена")) ImGui::CloseCurrentPopup();
        ImGui::EndPopup();
    }
    if (ImGui::BeginPopupModal("Редактирование сорта", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        const Variety* editVar = nullptr;
        for (const auto& v : nursery.getVarieties()) if (v.getId() == editVarietyId) { editVar = &v; break; }
        if (!editVar) {
            ImGui::Text("Сорт не найден");
            if (ImGui::Button("Закрыть")) { editVarietyId = -1; ImGui::CloseCurrentPopup(); }
        } else {
            const char* lightLevels[] = { "низкая", "средняя", "высокая" };
            const char* locTypes[] = { "теплица", "оранжерея", "открытый грунт" };
            const char* bloomPeriods[] = { "весна", "лето", "осень", "зима" };
            const char* growthForms[] = { "прямостоячий", "ампельный", "ползучий" };
            auto label = [](const char* text) {
                ImGui::Text("%s", text);
                ImGui::SameLine();
                ImGui::SetCursorPosX(170.0f);
            };
            ImGui::Text("Тип: %s (не изменяется)", editVar->getPlantType().c_str());
            label("Название");
            ImGui::SetNextItemWidth(320.0f);
            ImGui::InputText("##editName", editName, sizeof(editName));
            label("Цвет");
            ImGui::SetNextItemWidth(320.0f);
            ImGui::InputText("##editColor", editColor, sizeof(editColor));
            label("Адаптация (дн)");
            ImGui::SetNextItemWidth(320.0f);
            ImGui::InputInt("##editAdapt", &editAdapt);
            label("Освещённость");
            ImGui::SetNextItemWidth(320.0f);
            ImGui::Combo("##editLight", &editLightIdx, lightLevels, 3);
            label("Тип места");
            ImGui::SetNextItemWidth(320.0f);
            ImGui::Combo("##editLoc", &editLocIdx, locTypes, 3);
            label("Цена (BYN)");
            ImGui::SetNextItemWidth(320.0f);
            ImGui::InputFloat("##editPrice", &editPrice);
            if (editVar->getPlantType() == "дерево") {
                label("Высота дерева (м) [0.3-5.0]");
                ImGui::SetNextItemWidth(320.0f);
                ImGui::InputFloat("##editHeight", &editHeight);
            } else if (editVar->getPlantType() == "цветок") {
                label("Период цветения");
                ImGui::SetNextItemWidth(320.0f);
                ImGui::Combo("##editBloom", &editBloomIdx, bloomPeriods, 4);
            } else if (editVar->getPlantType() == "кустарник") {
                label("Диаметр кроны (м) [0.2-3.0]");
                ImGui::SetNextItemWidth(320.0f);
                ImGui::InputFloat("##editCrown", &editCrown);
                label("Форма роста");
                ImGui::SetNextItemWidth(320.0f);
                ImGui::Combo("##editGrowth", &editGrowthIdx, growthForms, 3);
            }
            ImGui::Separator();
            if (ImGui::Button("Сохранить")) {
                try {
                    if (editLightIdx < 0 || editLightIdx >= 3) editLightIdx = 1;
                    if (editLocIdx < 0 || editLocIdx >= 3) editLocIdx = 0;
                    if (editBloomIdx < 0 || editBloomIdx >= 4) editBloomIdx = 0;
                    if (editGrowthIdx < 0 || editGrowthIdx >= 3) editGrowthIdx = 0;
                    nursery.updateVariety(editVarietyId, editName, editColor, editAdapt,
                                          lightLevels[editLightIdx], locTypes[editLocIdx], editPrice,
                                          editHeight, bloomPeriods[editBloomIdx], editCrown, growthForms[editGrowthIdx]);
                    {
                        char msg[256];
                        snprintf(msg, sizeof(msg), "Изменён сорт ID %d: %s", editVarietyId, editName);
                        FileManager::writeLog(msg);
                    }
                    editVarietyId = -1;
                    ImGui::CloseCurrentPopup();
                } catch (const NurseryException& e) { app.showError(e.what()); }
            }
            ImGui::SameLine();
            if (ImGui::Button("Отмена")) { editVarietyId = -1; ImGui::CloseCurrentPopup(); }
        }
        ImGui::EndPopup();
    }
    if (ImGui::BeginPopupModal("Регистрация поставки", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::Text("Сорт ID: %d", arrivalVarietyId);
        // Выбор поставщика из списка
        const char* supNames[64];
        int supCount = 0;
        for (const auto& s : nursery.getSuppliers()) {
            if (supCount < 64) supNames[supCount++] = s.getName().c_str();
        }
        if (supCount > 0) {
            if (arrivalSupplierIdx >= supCount) arrivalSupplierIdx = 0;
            ImGui::Combo("Поставщик", &arrivalSupplierIdx, supNames, supCount);
        }
        ImGui::InputInt("Количество", &arrivalQty);
                // Выбор места: авто или конкретное
        const char* locNames[64];
        int locCount = 0;
        locNames[locCount++] = "Авто (по типу сорта)";
        for (const auto& l : nursery.getLocations()) {
            if (locCount < 64) locNames[locCount++] = l.getName().c_str();
        }
        if (arrivalLocationIdx >= locCount) arrivalLocationIdx = 0;
        ImGui::Combo("Место", &arrivalLocationIdx, locNames, locCount);
        
        ImGui::InputFloat("Закупочная цена (BYN)", &arrivalCost);
        {
            double factor = 1.0;
            int idx = 0;
            for (const auto& s : nursery.getSuppliers()) {
                if (idx == arrivalSupplierIdx) { factor = s.getPriceFactor(); break; }
                ++idx;
            }
            ImGui::Text("С учетом наценки: %.2f BYN", arrivalCost * factor);
        }

        if (ImGui::Button("Зарегистрировать")) {
            try {
                int supId = -1;
                int idx = 0;
                for (const auto& s : nursery.getSuppliers()) {
                    if (idx == arrivalSupplierIdx) { supId = s.getId(); break; }
                    ++idx;
                }
                int locId = -1;
                if (arrivalLocationIdx > 0) {
                    int lidx = 0;
                    for (const auto& l : nursery.getLocations()) {
                        if (lidx == arrivalLocationIdx - 1) { locId = l.getId(); break; }
                        ++lidx;
                    }
                }
                nursery.registerArrival(supId, arrivalVarietyId, arrivalQty, arrivalCost, locId);
                {
                    char msg[256];
                    snprintf(msg, sizeof(msg), "Зарегистрирована поставка: сорт ID %d, поставщик ID %d, количество %d",
                             arrivalVarietyId, supId, arrivalQty);
                    FileManager::writeLog(msg);
                }
                ImGui::CloseCurrentPopup();
            } catch (const NurseryException& e) { app.showError(e.what()); }
        }
        ImGui::SameLine();
        if (ImGui::Button("Отмена")) ImGui::CloseCurrentPopup();
        ImGui::EndPopup();
    }
}

