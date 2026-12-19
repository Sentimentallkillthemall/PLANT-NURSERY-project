#include "BatchesTab.h"
#include "GuiApp.h"
#include "GuiUtils.h"

BatchesTab::BatchesTab(GuiApp& app_, Nursery& nursery_) : app(app_), nursery(nursery_) {}

void BatchesTab::draw() {
    if (ImGui::BeginTable("BatchesTable", 10, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY)) {
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableSetupColumn("ID", ImGuiTableColumnFlags_WidthFixed, 40.0f);
        ImGui::TableSetupColumn("ПОСТАВЩИК");
        ImGui::TableSetupColumn("РАСТЕНИЕ");
        ImGui::TableSetupColumn("ПРИБЫТИЕ");
        ImGui::TableSetupColumn("КОЛ-ВО", ImGuiTableColumnFlags_WidthFixed, 55.0f);
        ImGui::TableSetupColumn("БРАК", ImGuiTableColumnFlags_WidthFixed, 55.0f);
        ImGui::TableSetupColumn("ЗАКУПКА", ImGuiTableColumnFlags_WidthFixed, 85.0f);
        ImGui::TableSetupColumn("ВЫРУЧКА", ImGuiTableColumnFlags_WidthFixed, 85.0f);
        ImGui::TableSetupColumn("ПРИБЫЛЬ", ImGuiTableColumnFlags_WidthFixed, 85.0f);
        ImGui::TableSetupColumn("СТАТУС");
        ImGui::PushFont(app.getInterHeader());
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.42f, 0.46f, 0.35f, 1.0f));
        ImGui::TableHeadersRow();
        ImGui::PopStyleColor();
        ImGui::PopFont();
        for (const auto& b : nursery.getBatches()) {
            ImGui::TableNextRow();
            ImGui::TableNextColumn(); ImGui::Text("%d", b.getId());
            ImGui::TableNextColumn();
            ImGui::PushFont(app.getInterSemiBold());
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.09f, 0.26f, 0.20f, 1.0f));
            ImGui::Text("%s", GuiUtils::supplierName(nursery, b.getSupplierId()).c_str());
            ImGui::PopStyleColor();
            ImGui::PopFont();
            ImGui::TableNextColumn(); ImGui::Text("%s", GuiUtils::batchVarietyName(nursery, b.getId()).c_str());
            ImGui::TableNextColumn(); ImGui::Text("%s", b.getArrivalDate().c_str());
            ImGui::TableNextColumn(); ImGui::Text("%d", b.getQuantity());
            ImGui::TableNextColumn(); ImGui::Text("%d", b.getDefectiveCount());
            ImGui::TableNextColumn();
            ImGui::PushFont(app.getInterBold());
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.18f, 0.35f, 0.15f, 1.0f));
            ImGui::Text("%.2f", b.getPurchaseCost());
            ImGui::PopStyleColor();
            ImGui::PopFont();
            ImGui::TableNextColumn();
            ImGui::PushFont(app.getInterBold());
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.18f, 0.35f, 0.15f, 1.0f));
            ImGui::Text("%.2f", b.getRevenue());
            ImGui::PopStyleColor();
            ImGui::PopFont();
            ImGui::TableNextColumn();
            ImGui::PushFont(app.getInterBold());
            ImGui::PushStyleColor(ImGuiCol_Text, b.getProfit() >= 0 ? ImVec4(0.118f, 0.337f, 0.133f, 1.0f) : ImVec4(0.620f, 0.165f, 0.169f, 1.0f));
            ImGui::Text("%.2f", b.getProfit());
            ImGui::PopStyleColor();
            ImGui::PopFont();
            ImGui::TableNextColumn(); GuiUtils::coloredText(b.getStatus());
        }
        ImGui::EndTable();
    }
}

