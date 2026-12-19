#include "GuiApp.h"
#include "BuyerCatalogTab.h"
#include "OrdersTab.h"
#include "PlantsTab.h"
#include "VarietiesTab.h"
#include "VarietyDetailModal.h"
#include "BatchesTab.h"
#include "DashboardTab.h"
#include "LocationsTab.h"
#include "LoginScreen.h"
#include "SuppliersTab.h"
#include "FileManager.h"
#include "GuiUtils.h"
#include "Tree.h"
#include "Flower.h"
#include "Shrub.h"
#include "Utils.h"
#include "exceptions/NurseryException.h"
#include "imgui_impl_opengl3.h"
#include "imgui_impl_win32.h"
#include <GL/gl.h>
#include <GL/glu.h>
#include <algorithm>
#include <cstdio>
#include <windows.h>

typedef BOOL (WINAPI *PFNWGLSWAPINTERVALEXTPROC)(int interval);

void GuiApp::showError(const char* msg) {
    snprintf(errorMsg, sizeof(errorMsg), "%s", msg);
}

void GuiApp::drawError() {
    if (errorMsg[0] == '\0') return;
    ImGui::OpenPopup("Ошибка");
    if (ImGui::BeginPopupModal("Ошибка", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::TextColored(ImVec4(0.620f, 0.165f, 0.169f, 1.0f), "%s", errorMsg);
        ImGui::Separator();
        if (ImGui::Button("OK")) {
            errorMsg[0] = '\0';
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }
}

void GuiApp::seedData() {
    nursery.addVariety("Монстера деликатесная", "кустарник", "зелёный", 14, "средняя", "оранжерея", 120.0, 0.0, "", 1.8, "прямостоячий");
    nursery.addVariety("Фикус лировидный", "дерево", "зелёный", 21, "высокая", "оранжерея", 250.0, 2.5, "", 0.0, "");
    nursery.addVariety("Сансевиерия трёхполосая", "кустарник", "зелёный", 10, "низкая", "теплица", 45.0, 0.0, "", 0.8, "прямостоячий");
    nursery.addVariety("Замиокулькас", "кустарник", "зелёный", 8, "низкая", "теплица", 60.0, 0.0, "", 0.6, "прямостоячий");
    nursery.addVariety("Орхидея двойная крупная", "цветок", "синий", 7, "высокая", "оранжерея", 180.0, 0.0, "весна", 0.0, "");
    nursery.addVariety("Потос мраморная королева", "кустарник", "бело-зелёный", 5, "средняя", "теплица", 35.0, 0.0, "", 1.0, "ампельный");

    nursery.addLocation("Теплица №1", "теплица", 50, "средняя");
    nursery.addLocation("Оранжерея", "оранжерея", 100, "высокая");
    nursery.addLocation("Теплица №2", "теплица", 40, "низкая");

    nursery.addSupplier("Viveros Mediterraneo", "+34-91-555-01-23", "info@viverosmed.es", "деревья", "Испания", 0.90, 1.1);
    nursery.addSupplier("Flora Italia", "+39-06-555-02-34", "sales@floraitalia.it", "цветы", "Италия", 0.80, 0.9);
    nursery.addSupplier("Aegean Plants", "+30-210-555-03-45", "contact@aegeanplants.gr", "кустарники", "Греция", 0.85, 1.0);
    nursery.addSupplier("Jadranske Biljke", "+385-1-555-04-56", "info@jadranskebiljke.hr", "кустарники", "Хорватия", 0.88, 1.05);
    nursery.addSupplier("Pépinières de Provence", "+33-1-55-55-05-67", "contact@pepinieres-provence.fr", "деревья", "Франция", 0.92, 1.15);

    nursery.registerArrival(1, 1, 5, 5000.0);
    nursery.registerArrival(2, 2, 10, 3000.0);
    nursery.registerArrival(3, 3, 8, 4000.0);
    nursery.registerArrival(2, 4, 15, 2000.0);
    nursery.registerArrival(1, 5, 3, 8000.0);
    nursery.registerArrival(3, 6, 6, 2500.0);

    nursery.advanceDays(1);
}

void GuiApp::openPlantDetail(int plantId) {
    selectedPlantId = plantId;
    showPlantDetail = true;
}

void GuiApp::drawPlantDetail() {
    if (!showPlantDetail) return;
    Plant* p = nursery.findPlant(selectedPlantId);
    if (!p) { showPlantDetail = false; return; }
    ImGui::OpenPopup("Описание растения");
    if (ImGui::BeginPopupModal("Описание растения", &showPlantDetail, ImGuiWindowFlags_AlwaysAutoResize)) {
        const Variety* var = nullptr;
        for (const auto& v : nursery.getVarieties()) if (v.getId() == p->getVarietyId()) { var = &v; break; }
        const GrowingLocation* loc = nullptr;
        for (const auto& l : nursery.getLocations()) if (l.getId() == p->getLocationId()) { loc = &l; break; }
        ImGui::Text("Растение ID: %d", p->getId());
        ImGui::Text("Тип: %s", p->getType().c_str());
        ImGui::Text("Сорт: %s", GuiUtils::varietyName(nursery, p->getVarietyId()).c_str());
        if (var) {
            ImGui::Text("Цвет сорта: %s", var->getColor().c_str());
            ImGui::Text("Адаптация сорта: %d дн", var->getAdaptationDays());
            ImGui::Text("Требуемая освещённость: %s", var->getLightRequirement().c_str());
            ImGui::Text("Предпочитаемое место: %s", var->getPreferredLocation().c_str());
        }
        ImGui::Text("Партия: %d", p->getBatchId());
        ImGui::Text("Место: %s", GuiUtils::locationName(nursery, p->getLocationId()).c_str());
        if (loc) {
            ImGui::Text("Тип места: %s", loc->getType().c_str());
            ImGui::Text("Освещённость места: %s", loc->getLightLevel().c_str());
            ImGui::Text("Свет подходит: %s", var && loc->fitsLight(var->getLightRequirement()) ? "да" : "нет");
            ImGui::Text("Тип места подходит: %s", var && var->fitsLocationType(loc->getType()) ? "да" : "нет");
        }
        ImGui::Text("Цена: %.2f BYN", p->effectivePrice(nursery.getCurrentDate()));
        ImGui::Text("Возраст: %d мес", p->getAgeMonths());
        ImGui::Text("Здоровье: "); ImGui::SameLine();
        if (p->getStatus() == "ПРОДАНО" || p->getStatus() == "СПИСАНО") ImGui::Text("—");
        else GuiUtils::coloredText(p->getHealth());
        ImGui::Text("Статус: "); ImGui::SameLine(); GuiUtils::coloredText(p->getStatus());
        ImGui::Text("Занимаемое место: %.1f", p->requiredSpace());
        if (auto* t = dynamic_cast<Tree*>(p)) {
            ImGui::Text("Высота: %.1f м", t->getHeightM());
            ImGui::Text("Освещённость: %s", t->getLightRequirement().c_str());
        } else if (auto* f = dynamic_cast<Flower*>(p)) {
            ImGui::Text("Период цветения: %s", f->getBloomPeriod().c_str());
            ImGui::Text("Цвет цветения: %s", f->getBloomColor().c_str());
            ImGui::Text("Цветёт сейчас: %s", f->isBlooming(nursery.getCurrentDate()) ? "да" : "нет");
        } else if (auto* s = dynamic_cast<Shrub*>(p)) {
            ImGui::Text("Диаметр кроны: %.1f м", s->getCrownDiameter());
            ImGui::Text("Форма роста: %s", s->getGrowthForm().c_str());
            ImGui::Text("Нужна обрезка: %s", s->needsPruning() ? "да" : "нет");
        }
        if (p->needsAttention(nursery.getCurrentDate())) {
            ImGui::TextColored(ImVec4(0.62f, 0.16f, 0.17f, 1.0f), "Требует внимания");
        }
        ImGui::Separator();
        ImGui::TextWrapped("%s", p->careInstructions().c_str());
        ImGui::Separator();
        if (auth.isAdmin() && p->getStatus() != "СПИСАНО") {
            if (p->getHealth() != "КАРАНТИН") {
                if (ImGui::Button("В карантин")) {
                    try { p->quarantine(); } catch (const NurseryException& e) { showError(e.what()); }
                }
            } else {
                if (ImGui::Button("Снять с карантина")) {
                    try { p->releaseFromQuarantine(); } catch (const NurseryException& e) { showError(e.what()); }
                }
            }
            ImGui::SameLine();
        }
        if (ImGui::Button("Закрыть")) { showPlantDetail = false; ImGui::CloseCurrentPopup(); }
        ImGui::EndPopup();
    }
}

void GuiApp::startSession(const UserAccount& u) {
    auth.startSession(u);
    loginScreen.resetAfterLogin();
    currentTab = 0;
}

void GuiApp::endSession() {
    auth.endSession();
    loginScreen.resetAfterLogout();
    buyerCatalogTab.clearCart();
    currentTab = 0;
}


int GuiApp::run(HINSTANCE hInstance, int nCmdShow) {
    WNDCLASSEXW wc = { sizeof(WNDCLASSEXW), CS_CLASSDC, NurseryWndProc, 0L, 0L,
        hInstance, nullptr, nullptr, nullptr, nullptr, L"Nursery", nullptr };
    RegisterClassExW(&wc);
    HWND hWnd = CreateWindowExW(0, wc.lpszClassName, L"Питомник растений",
        WS_OVERLAPPEDWINDOW, 100, 100, 1280, 720,
        nullptr, nullptr, wc.hInstance, nullptr);

    HDC hDC = GetDC(hWnd);
    PIXELFORMATDESCRIPTOR pfd = {};
    pfd.nSize = sizeof(pfd);
    pfd.nVersion = 1;
    pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    pfd.iPixelType = PFD_TYPE_RGBA;
    pfd.cColorBits = 32;
    pfd.cDepthBits = 24;
    int pf = ChoosePixelFormat(hDC, &pfd);
    SetPixelFormat(hDC, pf, &pfd);
    HGLRC hRC = wglCreateContext(hDC);
    wglMakeCurrent(hDC, hRC);

    PFNWGLSWAPINTERVALEXTPROC wglSwapIntervalEXT = (PFNWGLSWAPINTERVALEXTPROC)wglGetProcAddress("wglSwapIntervalEXT");
if (wglSwapIntervalEXT) {
    wglSwapIntervalEXT(1);
}

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    interRegular = io.Fonts->AddFontFromFileTTF("assets/Inter-Regular.otf", 20.0f, nullptr,
        io.Fonts->GetGlyphRangesCyrillic());
    interSemiBold = io.Fonts->AddFontFromFileTTF("assets/Inter-SemiBold.otf", 20.0f, nullptr,
        io.Fonts->GetGlyphRangesCyrillic());
    interBold = io.Fonts->AddFontFromFileTTF("assets/Inter-Bold.otf", 20.0f, nullptr,
        io.Fonts->GetGlyphRangesCyrillic());
    interHeader = io.Fonts->AddFontFromFileTTF("assets/Inter-SemiBold.otf", 16.0f, nullptr,
        io.Fonts->GetGlyphRangesCyrillic());
    playfairFont = io.Fonts->AddFontFromFileTTF("assets/PlayfairDisplay-SemiBold.ttf", 24.0f, nullptr,
        io.Fonts->GetGlyphRangesCyrillic());
    playfairBold = io.Fonts->AddFontFromFileTTF("assets/PlayfairDisplay-Bold.ttf", 30.0f, nullptr,
        io.Fonts->GetGlyphRangesCyrillic());
    playfairLarge = io.Fonts->AddFontFromFileTTF("assets/PlayfairDisplay-SemiBold.ttf", 48.0f, nullptr,
        io.Fonts->GetGlyphRangesCyrillic());
    io.FontDefault = interRegular;
    ImGui::StyleColorsLight();
    ImGuiStyle& style = ImGui::GetStyle();
    style.ScaleAllSizes(1.3f);
    style.CellPadding = ImVec2(12.0f, 8.0f);
    style.ItemSpacing = ImVec2(10.0f, 8.0f);
    style.FramePadding = ImVec2(10.0f, 6.0f);
    style.WindowRounding = 8.0f;
    style.ChildRounding = 8.0f;
    style.PopupRounding = 8.0f;
    style.FrameRounding = 6.0f;
    style.TabRounding = 6.0f;
    style.GrabRounding = 6.0f;
    style.Colors[ImGuiCol_WindowBg] = ImVec4(1.0f, 0.96f, 0.91f, 1.0f);
    style.Colors[ImGuiCol_ChildBg] = ImVec4(1.0f, 0.96f, 0.91f, 1.0f);
    style.Colors[ImGuiCol_PopupBg] = ImVec4(1.0f, 0.96f, 0.91f, 1.0f);
    style.Colors[ImGuiCol_TitleBg] = ImVec4(1.0f, 0.96f, 0.91f, 1.0f);
    style.Colors[ImGuiCol_TitleBgActive] = ImVec4(1.0f, 0.96f, 0.91f, 1.0f);
    style.Colors[ImGuiCol_FrameBg] = ImVec4(0.92f, 0.87f, 0.78f, 1.0f);
    style.Colors[ImGuiCol_FrameBgHovered] = ImVec4(0.90f, 0.84f, 0.74f, 1.0f);
    style.Colors[ImGuiCol_FrameBgActive] = ImVec4(0.88f, 0.82f, 0.70f, 1.0f);
    style.Colors[ImGuiCol_TableHeaderBg] = ImVec4(1.0f, 0.96f, 0.91f, 1.0f);
    style.Colors[ImGuiCol_Tab] = ImVec4(0.702f, 0.820f, 0.686f, 1.0f);
    style.Colors[ImGuiCol_TabHovered] = ImVec4(0.761f, 0.878f, 0.745f, 1.0f);
    style.Colors[ImGuiCol_TabSelected] = ImVec4(0.761f, 0.878f, 0.745f, 1.0f);
    style.Colors[ImGuiCol_Button] = ImVec4(0.702f, 0.820f, 0.686f, 1.0f);
    style.Colors[ImGuiCol_ButtonHovered] = ImVec4(0.761f, 0.878f, 0.745f, 1.0f);
    style.Colors[ImGuiCol_ButtonActive] = ImVec4(0.761f, 0.878f, 0.745f, 1.0f);
    style.Colors[ImGuiCol_Header] = ImVec4(0.702f, 0.820f, 0.686f, 1.0f);
    style.Colors[ImGuiCol_HeaderHovered] = ImVec4(0.761f, 0.878f, 0.745f, 1.0f);
    style.Colors[ImGuiCol_HeaderActive] = ImVec4(0.761f, 0.878f, 0.745f, 1.0f);
    style.Colors[ImGuiCol_Border] = ImVec4(0.702f, 0.820f, 0.686f, 1.0f);
    ImGui_ImplWin32_Init(hWnd);
    ImGui_ImplOpenGL3_Init("#version 130");
    auth.loadUsers();
    seedData();

    MSG msg;
    ZeroMemory(&msg, sizeof(msg));
    while (msg.message != WM_QUIT) {
        if (PeekMessage(&msg, nullptr, 0U, 0U, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
            continue;
        }
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        if (!auth.isLoggedIn()) {
            loginScreen.draw();
        } else {
            ImGui::SetNextWindowPos(ImVec2(0, 0));
            ImGui::SetNextWindowSize(io.DisplaySize);
            ImGui::Begin("Питомник растений", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoTitleBar);
            const char* adminTabs[] = { "Обзор", "Растения", "Сорта", "Партии", "Места", "Поставщики", "Заказы" };
            const char* buyerTabs[] = { "Каталог" };
            const char** tabs = auth.isAdmin() ? adminTabs : buyerTabs;
            int tabCount = auth.isAdmin() ? 7 : 1;
            if (currentTab >= tabCount) currentTab = 0;
            for (int i = 0; i < tabCount; ++i) {
                if (i > 0) ImGui::SameLine();
                bool selected = (currentTab == i);
                ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 0.0f);
                if (selected) {
                    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.18f, 0.35f, 0.15f, 1.0f));
                    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.22f, 0.42f, 0.19f, 1.0f));
                    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.15f, 0.31f, 0.13f, 1.0f));
                    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.98f, 0.97f, 0.95f, 1.0f));
                } else {
                    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.85f, 0.91f, 0.84f, 1.0f));
                    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.80f, 0.88f, 0.79f, 1.0f));
                    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.75f, 0.85f, 0.74f, 1.0f));
                    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.08f, 0.21f, 0.10f, 1.0f));
                }
                ImGui::PushFont(playfairFont);
                if (ImGui::Button(tabs[i])) currentTab = i;
                ImGui::PopFont();
                ImGui::PopStyleColor(4);
                ImGui::PopStyleVar();
            }
            ImGui::SameLine();
            float avail = ImGui::GetContentRegionAvail().x;
            ImGui::SetCursorPosX(ImGui::GetCursorPosX() + avail - 420.0f);
            ImGui::Text("%s (%s)", auth.getCurrentUserName().empty() ? auth.getCurrentUserLogin().c_str() : auth.getCurrentUserName().c_str(),
                        auth.isAdmin() ? "Администратор" : "Покупатель");
            ImGui::SameLine();
            if (ImGui::Button("Выйти")) endSession();
            ImGui::Separator();
            ImGui::BeginChild("PageCard", ImVec2(0, 0), false);
            if (auth.isAdmin()) {
                switch (currentTab) {
                    case 0: dashboardTab.draw(); break;
                    case 1: plantsTab.draw(); break;
                    case 2: varietiesTab.draw(); break;
                    case 3: batchesTab.draw(); break;
                    case 4: locationsTab.draw(); break;
                    case 5: suppliersTab.draw(); break;
                    case 6: ordersTab.draw(); break;
                }
            } else {
                buyerCatalogTab.draw();
            }
            ImGui::EndChild();
            ImGui::End();
        }

        drawPlantDetail();
        varietyDetailModal.draw();

        ImGui::Render();
        glViewport(0, 0, (int)io.DisplaySize.x, (int)io.DisplaySize.y);
        glClearColor(1.0f, 0.96f, 0.91f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        SwapBuffers(hDC);
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();
    wglMakeCurrent(nullptr, nullptr);
    wglDeleteContext(hRC);
    ReleaseDC(hWnd, hDC);
    DestroyWindow(hWnd);
    UnregisterClassW(wc.lpszClassName, wc.hInstance);
    nursery.clearAll();
    return 0;
}
