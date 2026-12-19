#include "PlantsTab.h"
#include "GuiApp.h"
#include "GuiUtils.h"
#include "VarietyDetailModal.h"
#include <algorithm>
#include <string>

PlantsTab::PlantsTab(GuiApp& app_, Nursery& nursery_, VarietyDetailModal& varietyDetail_)
    : app(app_), nursery(nursery_), varietyDetail(varietyDetail_) {}

void PlantsTab::draw() {
    app.drawError();
    if (app.getAuth().isAdmin()) {
        const char* sortNames[] = {
            "По названию сорта", "По ID сорта", "Цена: сначала дешевле", "Цена: сначала дороже",
            "Всего: сначала больше", "Всего: сначала дешевле", "Готово: сначала больше", "Готово: сначала дешевле",
            "Адаптация: сначала больше", "Зарезервировано: сначала больше", "Продано: сначала больше"
        };
        ImGui::Text("Сортировка сортов:");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(320.0f);
        ImGui::Combo("##plantsSort", &plantsSortIdx, sortNames, 11);
        ImGui::Separator();
    }
    auto stocks = nursery.stockByVariety();
    auto varietyPrice = [this](int varietyId) {
        for (const auto& v : nursery.getVarieties()) if (v.getId() == varietyId) return v.getPrice();
        return 0.0;
    };
    std::sort(stocks.begin(), stocks.end(), [&](const Nursery::VarietyStock& a, const Nursery::VarietyStock& b) {
        switch (plantsSortIdx) {
            case 1:
                if (a.varietyId != b.varietyId) return a.varietyId < b.varietyId;
                break;
            case 2:
                if (varietyPrice(a.varietyId) != varietyPrice(b.varietyId)) return varietyPrice(a.varietyId) < varietyPrice(b.varietyId);
                break;
            case 3:
                if (varietyPrice(a.varietyId) != varietyPrice(b.varietyId)) return varietyPrice(a.varietyId) > varietyPrice(b.varietyId);
                break;
            case 4:
                if (a.total != b.total) return a.total > b.total;
                break;
            case 5:
                if (a.total != b.total) return a.total > b.total;
                if (varietyPrice(a.varietyId) != varietyPrice(b.varietyId)) return varietyPrice(a.varietyId) < varietyPrice(b.varietyId);
                break;
            case 6:
                if (a.ready != b.ready) return a.ready > b.ready;
                break;
            case 7:
                if (a.ready != b.ready) return a.ready > b.ready;
                if (varietyPrice(a.varietyId) != varietyPrice(b.varietyId)) return varietyPrice(a.varietyId) < varietyPrice(b.varietyId);
                break;
            case 8:
                if (a.adapting != b.adapting) return a.adapting > b.adapting;
                break;
            case 9:
                if (a.reserved != b.reserved) return a.reserved > b.reserved;
                break;
            case 10:
                if (a.sold != b.sold) return a.sold > b.sold;
                break;
            default:
                break;
        }
        std::string an = GuiUtils::varietyName(nursery, a.varietyId);
        std::string bn = GuiUtils::varietyName(nursery, b.varietyId);
        if (an != bn) return an < bn;
        return a.varietyId < b.varietyId;
    });
    if (ImGui::BeginTable("PlantsTable", 8, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY | ImGuiTableFlags_Resizable)) {
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableSetupColumn("ФОТО", ImGuiTableColumnFlags_WidthFixed, 96.0f);
        ImGui::TableSetupColumn("СОРТ");
        ImGui::TableSetupColumn("ВСЕГО");
        ImGui::TableSetupColumn("ГОТОВО");
        ImGui::TableSetupColumn("АДАПТАЦИЯ");
        ImGui::TableSetupColumn("ЗАРЕЗЕРВИРОВАНО");
        ImGui::TableSetupColumn("ПРОДАНО");
        ImGui::TableSetupColumn("ЦЕНА");
        ImGui::PushFont(app.getInterHeader());
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.42f, 0.46f, 0.35f, 1.0f));
        ImGui::TableHeadersRow();
        ImGui::PopStyleColor();
        ImGui::PopFont();
        for (const auto& s : stocks) {
            std::string vname = GuiUtils::varietyName(nursery, s.varietyId);
            double vprice = 0.0;
            for (const auto& v : nursery.getVarieties()) if (v.getId() == s.varietyId) vprice = v.getPrice();
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImVec2 cellMin = ImGui::GetCursorScreenPos();
            GLuint tex = app.getTextures().getVarietyTexture(s.varietyId);
            if (tex) {
                ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(0, 0));
                if (ImGui::ImageButton(("##img" + std::to_string(s.varietyId)).c_str(), (ImTextureID)tex, ImVec2(80, 80))) {
                    varietyDetail.open(s.varietyId);
                    
                }
                ImGui::PopStyleVar();
                ImVec2 imgMin = ImGui::GetItemRectMin();
                ImVec2 imgMax = ImGui::GetItemRectMax();
                ImDrawList* dl = ImGui::GetWindowDrawList();
                dl->AddRectFilled(ImVec2(cellMin.x, imgMin.y), ImVec2(imgMin.x, imgMax.y), IM_COL32(255, 244, 232, 255));
                dl->AddRectFilled(ImVec2(imgMax.x, imgMin.y), ImVec2(cellMin.x + 96.0f, imgMax.y), IM_COL32(255, 244, 232, 255));
                dl->AddRectFilled(ImVec2(cellMin.x, cellMin.y), ImVec2(cellMin.x + 96.0f, imgMin.y), IM_COL32(255, 244, 232, 255));
                dl->AddRectFilled(ImVec2(cellMin.x, imgMax.y), ImVec2(cellMin.x + 96.0f, imgMax.y + 8.0f), IM_COL32(255, 244, 232, 255));
                dl->AddRect(imgMin, imgMax, IM_COL32(179, 209, 175, 255), 6.0f);
            } else {
                ImGui::Text("[фото]");
            }
            ImGui::TableNextColumn();
            if (ImGui::Selectable(("##name" + std::to_string(s.varietyId)).c_str(), false, ImGuiSelectableFlags_SpanAllColumns)) {
                varietyDetail.open(s.varietyId);
                
            }
            ImGui::SameLine();
            ImGui::PushFont(app.getInterSemiBold());
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.09f, 0.26f, 0.20f, 1.0f));
            ImGui::Text("%s", vname.c_str());
            ImGui::PopStyleColor();
            ImGui::PopFont();
            ImGui::TableNextColumn(); ImGui::Text("%d", s.total);
            ImGui::TableNextColumn(); ImGui::Text("%d", s.ready);
            ImGui::TableNextColumn(); ImGui::Text("%d", s.adapting);
            ImGui::TableNextColumn(); ImGui::Text("%d", s.reserved);
            ImGui::TableNextColumn(); ImGui::Text("%d", s.sold);
            ImGui::TableNextColumn();
            ImGui::PushFont(app.getInterBold());
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.18f, 0.35f, 0.15f, 1.0f));
            ImGui::Text("%.2f", vprice);
            ImGui::PopStyleColor();
            ImGui::PopFont();
            ImGui::SameLine();
            ImGui::PushFont(app.getInterRegular());
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.55f, 0.58f, 0.52f, 1.0f));
            ImGui::Text("BYN");
            ImGui::PopStyleColor();
            ImGui::PopFont();
        }
        ImGui::EndTable();
    }
    ImGui::Text("Клик по строке — детали сорта");
}

