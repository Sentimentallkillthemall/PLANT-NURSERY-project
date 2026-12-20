#include "VarietyDetailModal.h"
#include "BuyerCatalogTab.h"
#include "FileManager.h"
#include "GuiApp.h"
#include "GuiUtils.h"
#include "Flower.h"
#include "Shrub.h"
#include "Tree.h"
#include "exceptions/NurseryException.h"
#include <algorithm>
#include <string>

VarietyDetailModal::VarietyDetailModal(GuiApp& app_, Nursery& nursery_, BuyerCatalogTab& buyerCatalog_)
    : app(app_), nursery(nursery_), buyerCatalog(buyerCatalog_) {}

void VarietyDetailModal::open(int varietyId) {
    selectedVarietyId = varietyId;
    showVarietyDetail = true;
}

void VarietyDetailModal::drawVarietyCharacteristics(const Variety& var) {
    if (var.getPlantType() == "дерево") {
        ImGui::Text("Высота: %.1f м", var.getHeightM());
        ImGui::Text("Освещённость: %s", var.getLightRequirement().c_str());
    } else if (var.getPlantType() == "цветок") {
        ImGui::Text("Период цветения: %s", var.getBloomPeriod().c_str());
        ImGui::Text("Цвет цветения: %s", var.getColor().c_str());
    } else if (var.getPlantType() == "кустарник") {
        ImGui::Text("Диаметр кроны: %.1f м", var.getCrownDiameter());
        ImGui::Text("Форма роста: %s", var.getGrowthForm().c_str());
    }
    ImGui::Text("Адаптация: %d дн · Свет: %s · Место: %s",
                var.getAdaptationDays(), var.getLightRequirement().c_str(), var.getPreferredLocation().c_str());
}

void VarietyDetailModal::draw() {
    if (!showVarietyDetail) return;
    const Variety* var = nullptr;
    for (const auto& v : nursery.getVarieties()) if (v.getId() == selectedVarietyId) { var = &v; break; }
    if (!var) { showVarietyDetail = false; return; }
    ImGui::OpenPopup("Сорт");
    if (!app.getAuth().isAdmin()) {
        ImGui::SetNextWindowSize(ImVec2(1100, 700), ImGuiCond_Always);
        if (ImGui::BeginPopupModal("Сорт", &showVarietyDetail, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse)) {
            GLuint tex = app.getTextures().getVarietyTexture(selectedVarietyId);
            if (tex) ImGui::Image((ImTextureID)tex, ImVec2(520, 620));
            else ImGui::Text("[большая картинка]");
            ImGui::SameLine();
            ImGui::BeginGroup();
            ImGui::PushFont(app.getPlayfairLarge());
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.09f, 0.26f, 0.20f, 1.0f));
            ImGui::TextWrapped("%s", var->getName().c_str());
            ImGui::PopStyleColor();
            ImGui::PopFont();
            ImGui::Text("%s (%s)", var->getPlantType().c_str(), var->getColor().c_str());
            ImGui::PushFont(app.getInterBold());
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.18f, 0.35f, 0.15f, 1.0f));
            ImGui::Text("%.2f BYN", GuiUtils::varietyEffectivePrice(nursery, selectedVarietyId));
            ImGui::PopStyleColor();
            ImGui::PopFont();
            ImGui::Separator();
            ImGui::PushFont(app.getInterSemiBold());
            ImGui::Text("Характеристики:");
            ImGui::PopFont();
            drawVarietyCharacteristics(*var);
            ImGui::Separator();
            ImGui::Text("Инструкция по уходу:");
            Plant* sample = nullptr;
            for (auto* p : nursery.getPlants()) if (p->getVarietyId() == selectedVarietyId) { sample = p; break; }
            if (sample) ImGui::TextWrapped("%s", sample->careInstructions().c_str());
            else ImGui::Text("Общий уход: полив по мере высыхания почвы.");
            ImGui::Separator();
            int readyCount = 0;
            for (auto* p : nursery.getPlants()) {
                if (p->getVarietyId() == selectedVarietyId && p->isSellable(nursery.getCurrentDate())) ++readyCount;
            }
            ImGui::Text("Доступно к заказу: %d", readyCount);
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.18f, 0.35f, 0.15f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.22f, 0.42f, 0.19f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.15f, 0.31f, 0.13f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.98f, 0.97f, 0.95f, 1.0f));
            if (ImGui::Button("Добавить в корзину", ImVec2(220, 44))) {
                int added = 0;
                for (auto* p : nursery.getPlants()) {
                    if (p->getVarietyId() != selectedVarietyId) continue;
                    if (!p->isSellable(nursery.getCurrentDate())) continue;
                    if (buyerCatalog.containsInCart(p->getId())) continue;
                    buyerCatalog.addToCart(p->getId());
                    ++added;
                    break;
                }
                if (added == 0) app.showError("Нет готовых растений этого сорта");
            }
            ImGui::PopStyleColor(4);
            ImGui::SameLine();
            if (ImGui::Button("Закрыть", ImVec2(120, 44))) { showVarietyDetail = false; ImGui::CloseCurrentPopup(); }
            ImGui::EndGroup();
            ImGui::EndPopup();
        }
        return;
    }
    ImGui::SetNextWindowSize(ImVec2(900, 700), ImGuiCond_Always);
    if (ImGui::BeginPopupModal("Сорт", &showVarietyDetail, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse)) {
        GLuint tex = app.getTextures().getVarietyTexture(selectedVarietyId);
        if (tex) ImGui::Image((ImTextureID)tex, ImVec2(160, 160));
        else ImGui::Text("[большая картинка]");
        ImGui::SameLine();
        ImGui::BeginGroup();
        ImGui::Text("Сорт: %s", var->getName().c_str());
        ImGui::Text("Тип: %s | Цвет: %s", var->getPlantType().c_str(), var->getColor().c_str());
        ImGui::Text("Цена: %.2f BYN", var->getPrice());
        ImGui::Separator();
        ImGui::PushFont(app.getInterSemiBold());
        ImGui::Text("Характеристики сорта:");
        ImGui::PopFont();
        drawVarietyCharacteristics(*var);
        auto stocks = nursery.stockByVariety();
        for (const auto& s : stocks) {
            if (s.varietyId != selectedVarietyId) continue;
            ImGui::Text("Всего: %d | Готово: %d", s.total, s.ready);
            ImGui::Text("Адаптация: %d | Зарезервировано: %d", s.adapting, s.reserved);
            ImGui::Text("Продано: %d", s.sold);
        }
        ImGui::EndGroup();
        ImGui::Separator();
        ImGui::Text("Экземпляры:");
        if (ImGui::BeginTable("VarietyPlants", 6, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY | ImGuiTableFlags_NoHostExtendX, ImVec2(0, 380))) {
            ImGui::TableSetupColumn("ID", ImGuiTableColumnFlags_WidthFixed, 40);
            ImGui::TableSetupColumn("Место", ImGuiTableColumnFlags_WidthFixed, 130);
            ImGui::TableSetupColumn("Особенности", ImGuiTableColumnFlags_WidthFixed, 190);
            ImGui::TableSetupColumn("Здоровье", ImGuiTableColumnFlags_WidthFixed, 110);
            ImGui::TableSetupColumn("Статус", ImGuiTableColumnFlags_WidthFixed, 160);
            ImGui::TableSetupColumn("Действия", ImGuiTableColumnFlags_WidthFixed, 280);
            ImGui::TableHeadersRow();
            for (auto* p : nursery.getPlants()) {
                if (p->getVarietyId() != selectedVarietyId) continue;
                ImGui::TableNextRow();
                ImGui::TableNextColumn(); ImGui::Text("%d", p->getId());
                ImGui::TableNextColumn(); ImGui::Text("%s", GuiUtils::locationName(nursery, p->getLocationId()).c_str());
                ImGui::TableNextColumn();
                if (auto* t = dynamic_cast<Tree*>(p)) {
                    ImGui::Text("Высота %.1f м · свет %s", t->getHeightM(), t->getLightRequirement().c_str());
                } else if (auto* f = dynamic_cast<Flower*>(p)) {
                    ImGui::Text("%s · цвет %s", f->getBloomPeriod().c_str(), f->getBloomColor().c_str());
                } else if (auto* s = dynamic_cast<Shrub*>(p)) {
                    ImGui::Text("Крона %.1f м · %s", s->getCrownDiameter(), s->getGrowthForm().c_str());
                } else {
                    ImGui::Text("—");
                }
                ImGui::TableNextColumn();
                if (p->getStatus() == "ПРОДАНО" || p->getStatus() == "СПИСАНО") ImGui::Text("—");
                else GuiUtils::coloredText(p->getHealth());
                ImGui::TableNextColumn(); GuiUtils::coloredText(p->getStatus());
                ImGui::TableNextColumn();
                if (app.getAuth().isAdmin()) {
                    if (p->getHealth() != "КАРАНТИН" && p->getStatus() != "ПРОДАНО" && p->getStatus() != "СПИСАНО") {
                        if (ImGui::Button(("В карантин##" + std::to_string(p->getId())).c_str())) {
                            try {
                                p->quarantine();
                                char msg[128];
                                snprintf(msg, sizeof(msg), "Растение ID %d отправлено в карантин", p->getId());
                                FileManager::writeLog(msg);
                            } catch (const NurseryException& e) { app.showError(e.what()); }
                        }
                    } else if (p->getHealth() == "КАРАНТИН") {
                        if (ImGui::Button(("Снять##" + std::to_string(p->getId())).c_str())) {
                            try {
                                p->releaseFromQuarantine();
                                char msg[128];
                                snprintf(msg, sizeof(msg), "Растение ID %d снято с карантина", p->getId());
                                FileManager::writeLog(msg);
                            } catch (const NurseryException& e) { app.showError(e.what()); }
                        }
                    }
                    ImGui::SameLine();
                    if (p->getStatus() != "ПРОДАНО" && p->getStatus() != "СПИСАНО") {
                        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.961f, 0.839f, 0.839f, 1.0f));
                        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.941f, 0.800f, 0.800f, 1.0f));
                        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.922f, 0.761f, 0.761f, 1.0f));
                        if (ImGui::Button(("Списать##" + std::to_string(p->getId())).c_str())) {
                            try {
                                nursery.writeOff(p->getId());
                                char msg[128];
                                snprintf(msg, sizeof(msg), "Растение ID %d списано", p->getId());
                                FileManager::writeLog(msg);
                            } catch (const NurseryException& e) { app.showError(e.what()); }
                        }
                        ImGui::PopStyleColor(3);
                    }
                }
            }
            ImGui::EndTable();
        }
        ImGui::Separator();
        if (ImGui::Button("Закрыть")) { showVarietyDetail = false; ImGui::CloseCurrentPopup(); }
        ImGui::EndPopup();
    }
}


