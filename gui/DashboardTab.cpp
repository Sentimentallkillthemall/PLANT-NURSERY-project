#include "DashboardTab.h"
#include "FileManager.h"
#include "GuiApp.h"
#include "GuiUtils.h"
#include "exceptions/NurseryException.h"
#include <cstdio>
#include <windows.h>

DashboardTab::DashboardTab(GuiApp& app_, Nursery& nursery_) : app(app_), nursery(nursery_) {}

void DashboardTab::draw() {
    int total = 0;
    int ready = 0;
    int adapting = 0;
    int reserved = 0;
    int quarantine = 0;
    int sold = 0;
    for (auto* p : nursery.getPlants()) {
        if (p->getStatus() == "ПРОДАНО") { ++sold; continue; }
        ++total;
        if (p->getStatus() == "ГОТОВ К ПРОДАЖЕ") ++ready;
        if (p->getStatus() == "АДАПТАЦИЯ") ++adapting;
        if (p->getStatus() == "ЗАРЕЗЕРВИРОВАН") ++reserved;
        if (p->getHealth() == "КАРАНТИН") ++quarantine;
    }

    float availW = ImGui::GetContentRegionAvail().x;
    float sideW = 900.0f;
    float mainW = availW - sideW - ImGui::GetStyle().ItemSpacing.x;
    if (mainW < 300.0f) mainW = 300.0f;

    ImGui::BeginChild("DashboardMain", ImVec2(mainW, 0), false);
    ImGui::Text("Текущая дата: %s", nursery.getCurrentDate().c_str());
    ImGui::Separator();
    ImGui::TextColored(ImVec4(0.10f, 0.10f, 0.10f, 1.0f), "Растений всего: %d", total);
    ImGui::TextColored(ImVec4(0.118f, 0.337f, 0.133f, 1.0f), "Готово к продаже: %d", ready);
    ImGui::TextColored(ImVec4(0.541f, 0.325f, 0.0f, 1.0f), "В адаптации: %d", adapting);
    ImGui::TextColored(ImVec4(0.05f, 0.28f, 0.64f, 1.0f), "Зарезервировано: %d", reserved);
    ImGui::TextColored(ImVec4(0.620f, 0.165f, 0.169f, 1.0f), "В карантине: %d", quarantine);
    ImGui::Text("Продано: %d", sold);
    ImGui::Separator();
    ImGui::Text("Сортов: %d | Партий: %d | Мест: %d | Поставщиков: %d | Заказов: %d",
        nursery.getVarieties().getSize(), nursery.getBatches().getSize(),
        nursery.getLocations().getSize(), nursery.getSuppliers().getSize(), nursery.getOrders().getSize());
    ImGui::Separator();
    ImGui::Text("Выручка: %.2f BYN", nursery.totalRevenue());
    ImGui::Text("Закупка: %.2f BYN", nursery.totalPurchaseCost());
    ImGui::TextColored(nursery.totalProfit() >= 0 ? ImVec4(0.09f, 0.37f, 0.13f, 1.0f) : ImVec4(0.61f, 0.11f, 0.11f, 1.0f),
        "Прибыль: %.2f BYN", nursery.totalProfit());
    ImGui::Separator();
    ImGui::Text("Заполненность мест:");
    for (const auto& l : nursery.getLocations()) {
        float frac = l.getCapacity() > 0 ? (float)l.getOccupied() / l.getCapacity() : 0.0f;
        char label[128];
        snprintf(label, sizeof(label), "%s (%d/%d)", l.getName().c_str(), l.getOccupied(), l.getCapacity());
        ImVec2 barMin = ImGui::GetCursorScreenPos();
        ImGui::ProgressBar(frac, ImVec2(300, 0), "");
        ImVec2 barMax = ImGui::GetItemRectMax();
        ImVec2 textSize = ImGui::CalcTextSize(label);
        ImVec2 textPos(barMin.x + (300.0f - textSize.x) * 0.5f, barMin.y + (barMax.y - barMin.y - textSize.y) * 0.5f);
        ImGui::GetWindowDrawList()->AddText(textPos, IM_COL32(20, 40, 25, 255), label);
    }
    ImGui::EndChild();

    ImGui::SameLine();
    ImGui::BeginChild("DashboardSide", ImVec2(sideW, 0), true);
    ImGui::Text("Календарь");
    ImGui::Separator();
    ImGui::Text("Текущая дата: %s", nursery.getCurrentDate().c_str());
    ImGui::InputInt("Дней", &intVal);
    if (ImGui::Button("+N дней")) {
        try {
            nursery.advanceDays(intVal);
            char msg[128];
            snprintf(msg, sizeof(msg), "Календарь: +%d дн., текущая дата %s", intVal, nursery.getCurrentDate().c_str());
            FileManager::writeLog(msg);
        }
        catch (const NurseryException& e) { app.showError(e.what()); }
    }
    ImGui::Separator();
    if (ImGui::Button("Сохранить state.txt")) {
        try { FileManager::saveState(nursery, "state.txt"); FileManager::writeLog("Сохранено состояние (state.txt)"); }
        catch (const NurseryException& e) { app.showError(e.what()); }
    }
    if (ImGui::Button("Загрузить state.txt")) {
        try { FileManager::loadState(nursery, "state.txt"); FileManager::writeLog("Загружено состояние (state.txt)"); }
        catch (const NurseryException& e) { app.showError(e.what()); }
    }
    if (ImGui::Button("Создать report.txt")) {
        try { FileManager::createReport(nursery, "report.txt"); FileManager::writeLog("Создан отчёт (report.txt)"); }
        catch (const NurseryException& e) { app.showError(e.what()); }
    }
    if (ImGui::Button("Открыть log.log")) {
        FileManager::writeLog("Открыт журнал log.log");
        HINSTANCE res = ShellExecuteW(nullptr, L"open", L"log.log", nullptr, nullptr, SW_SHOWNORMAL);
        if ((INT_PTR)res <= 32) app.showError("Не удалось открыть log.log");
    }
    ImGui::Separator();
    ImGui::Text("Предстоящие события");
    auto events = GuiUtils::collectUpcomingEvents(nursery);
    if (events.empty()) {
        ImGui::Text("Нет предстоящих событий");
    } else if (ImGui::BeginTable("UpcomingEvents", 4, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY, ImVec2(0, 0))) {
        ImGui::TableSetupColumn("Дата", ImGuiTableColumnFlags_WidthFixed, 90.0f);
        ImGui::TableSetupColumn("Событие", ImGuiTableColumnFlags_WidthFixed, 175.0f);
        ImGui::TableSetupColumn("Объект", ImGuiTableColumnFlags_WidthFixed, 445.0f);
        ImGui::TableSetupColumn("Осталось", ImGuiTableColumnFlags_WidthFixed, 100.0f);
        ImGui::TableHeadersRow();
        for (const auto& ev : events) {
            ImGui::TableNextRow();
            bool overdue = ev.daysLeft < 0;
            if (overdue) ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.620f, 0.165f, 0.169f, 1.0f));
            ImGui::TableNextColumn(); ImGui::Text("%s", ev.date.c_str());
            ImGui::TableNextColumn(); ImGui::Text("%s", ev.title.c_str());
            if (ev.title == "Партия задерживается" && !ev.delayReason.empty() && ImGui::IsItemHovered()) {
                ImGui::SetTooltip("%s", ev.delayReason.c_str());
            }
            ImGui::TableNextColumn(); ImGui::Text("%s", ev.object.c_str());
            if (ev.title == "Партия задерживается" && !ev.delayReason.empty() && ImGui::IsItemHovered()) {
                ImGui::SetTooltip("%s", ev.delayReason.c_str());
            }
            ImGui::TableNextColumn();
            if (ev.daysLeft < 0) ImGui::Text("%d дн.", ev.daysLeft);
            else if (ev.daysLeft == 0) ImGui::Text("сегодня");
            else ImGui::Text("%d дн.", ev.daysLeft);
            if (overdue) ImGui::PopStyleColor();
        }
        ImGui::EndTable();
    }
    ImGui::EndChild();
}

