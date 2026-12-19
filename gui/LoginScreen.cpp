#include "LoginScreen.h"
#include "GuiApp.h"
#include "GuiUtils.h"
#include "Utils.h"
#include <cstdio>
#include <string>

LoginScreen::LoginScreen(GuiApp& app_, AuthService& auth_) : app(app_), auth(auth_) {}

void LoginScreen::draw() {
    ImGui::SetNextWindowSize(ImVec2(460, 0), ImGuiCond_Always);
    ImGui::Begin("Вход в питомник", nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_AlwaysAutoResize);
    {
        const char* title = "Питомник растений";
        ImGui::PushFont(app.getPlayfairLarge());
        ImVec2 titleSize = ImGui::CalcTextSize(title);
        float availW = ImGui::GetContentRegionAvail().x;
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (availW - titleSize.x) * 0.5f);
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.18f, 0.35f, 0.15f, 1.0f));
        ImGui::Text("%s", title);
        ImGui::PopStyleColor();
        ImGui::PopFont();
        float lineW = titleSize.x * 0.72f;
        float lineX = ImGui::GetCursorPosX() + (availW - lineW) * 0.5f;
        ImVec2 p1 = ImGui::GetCursorScreenPos();
        ImDrawList* dl = ImGui::GetWindowDrawList();
        dl->AddLine(ImVec2(p1.x + lineX - ImGui::GetCursorPosX(), p1.y + 4.0f),
                    ImVec2(p1.x + lineX - ImGui::GetCursorPosX() + lineW, p1.y + 4.0f),
                    IM_COL32(179, 209, 175, 255), 3.0f);
        ImGui::Dummy(ImVec2(0, 10));
    }
    ImGui::TextDisabled("Войдите или создайте аккаунт покупателя");
    ImGui::Separator();

    float tabW = (ImGui::GetContentRegionAvail().x - ImGui::GetStyle().ItemSpacing.x) * 0.5f;
    auto authTabButton = [&](const char* label, bool active) {
        if (active) {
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
        ImGui::PushFont(app.getPlayfairBold());
        bool clicked = ImGui::Button(label, ImVec2(tabW, 46));
        ImGui::PopFont();
        ImGui::PopStyleColor(4);
        return clicked;
    };
    if (authTabButton("Вход", !authRegisterMode)) {
        authRegisterMode = false;
        authError[0] = '\0';
        authInfo[0] = '\0';
    }
    ImGui::SameLine();
    if (authTabButton("Регистрация", authRegisterMode)) {
        authRegisterMode = true;
        authError[0] = '\0';
        authInfo[0] = '\0';
    }
    ImGui::Dummy(ImVec2(0, 6));

    const ImVec4 errColor(0.620f, 0.165f, 0.169f, 1.0f);
    const ImVec4 okColor(0.118f, 0.337f, 0.133f, 1.0f);
    const ImVec4 hintColor(0.55f, 0.58f, 0.52f, 1.0f);
    bool submit = false;

    if (!authRegisterMode) {
        ImGui::Text("Логин");
        ImGui::SetNextItemWidth(-1);
        if (ImGui::InputTextWithHint("##login", "Введите логин", loginBuf, sizeof(loginBuf), ImGuiInputTextFlags_EnterReturnsTrue)) submit = true;
        ImGui::Text("Пароль");
        ImGui::SetNextItemWidth(-1);
        ImGuiInputTextFlags pwFlags = authShowPassword ? 0 : ImGuiInputTextFlags_Password;
        if (ImGui::InputTextWithHint("##password", "Введите пароль", passwordBuf, sizeof(passwordBuf), pwFlags | ImGuiInputTextFlags_EnterReturnsTrue)) submit = true;
        ImGui::Checkbox("Показать пароль", &authShowPassword);
        if (authFailedAttempts >= 3) {
            ImGui::TextColored(errColor, "Слишком много неудачных попыток. Проверьте логин и пароль.");
        }
        if (authError[0] != '\0') ImGui::TextColored(errColor, "%s", authError);
        if (authInfo[0] != '\0') ImGui::TextColored(okColor, "%s", authInfo);
        ImGui::Dummy(ImVec2(0, 4));
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.18f, 0.35f, 0.15f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.22f, 0.42f, 0.19f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.15f, 0.31f, 0.13f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.98f, 0.97f, 0.95f, 1.0f));
        if (ImGui::Button("Войти", ImVec2(-1, 44))) submit = true;
        ImGui::PopStyleColor(4);
        ImGui::TextColored(hintColor, "Администратор: admin / 1234");
        if (submit) {
            std::string login = GuiUtils::trimStr(loginBuf);
            std::string password = passwordBuf;
            authError[0] = '\0';
            authInfo[0] = '\0';
            if (login.empty() || password.empty()) {
                snprintf(authError, sizeof(authError), "Введите логин и пароль.");
            } else {
                const UserAccount* u = auth.findUser(login);
                if (!u) {
                    ++authFailedAttempts;
                    snprintf(authError, sizeof(authError), "Пользователь не найден. Зарегистрируйтесь или проверьте логин.");
                } else if (u->passwordHash != AuthService::hashToString(AuthService::hashPassword(u->login, password))) {
                    ++authFailedAttempts;
                    snprintf(authError, sizeof(authError), "Неверный пароль.");
                } else {
                    app.startSession(*u);
                }
            }
        }
    } else {
        ImGui::Text("Имя");
        ImGui::SetNextItemWidth(-1);
        ImGui::InputTextWithHint("##regName", "Как к вам обращаться", regNameBuf, sizeof(regNameBuf));
        ImGui::Text("Логин");
        ImGui::SetNextItemWidth(-1);
        ImGui::InputTextWithHint("##regLogin", "Минимум 3 символа: буквы, цифры, _ . -", loginBuf, sizeof(loginBuf));
        if (loginBuf[0] != '\0' && !AuthService::isValidLogin(GuiUtils::trimStr(loginBuf))) {
            ImGui::TextColored(errColor, "Логин: 3-32 символа, только буквы, цифры, _ . -");
        } else if (loginBuf[0] != '\0' && auth.findUser(GuiUtils::trimStr(loginBuf))) {
            ImGui::TextColored(errColor, "Такой логин уже занят");
        }
        ImGui::Text("Телефон");
        ImGui::SetNextItemWidth(-1);
        ImGui::InputTextWithHint("##regPhone", "+375-29-123-45-67", regPhoneBuf, sizeof(regPhoneBuf));
        if (regPhoneBuf[0] != '\0' && !isValidPhone(regPhoneBuf)) {
            ImGui::TextColored(errColor, "Неверный формат телефона. Пример: +375-29-123-45-67");
        }
        ImGui::Text("Email");
        ImGui::SetNextItemWidth(-1);
        ImGui::InputTextWithHint("##regEmail", "you@example.com", regEmailBuf, sizeof(regEmailBuf));
        if (regEmailBuf[0] != '\0' && !AuthService::isValidEmail(GuiUtils::trimStr(regEmailBuf))) {
            ImGui::TextColored(errColor, "Неверный формат email");
        }
        ImGui::Text("Пароль");
        ImGui::SetNextItemWidth(-1);
        ImGuiInputTextFlags pwFlags = authShowPassword ? 0 : ImGuiInputTextFlags_Password;
        ImGui::InputTextWithHint("##regPassword", "Минимум 4 символа", regPasswordBuf, sizeof(regPasswordBuf), pwFlags);
        ImGui::Text("Повторите пароль");
        ImGui::SetNextItemWidth(-1);
        ImGuiInputTextFlags pw2Flags = authShowPassword2 ? 0 : ImGuiInputTextFlags_Password;
        ImGui::InputTextWithHint("##regPassword2", "Повторите пароль", regPassword2Buf, sizeof(regPassword2Buf), pw2Flags);
        if (regPassword2Buf[0] != '\0' && std::string(regPasswordBuf) != std::string(regPassword2Buf)) {
            ImGui::TextColored(errColor, "Пароли не совпадают");
        }
        ImGui::Checkbox("Показать пароль", &authShowPassword);
        ImGui::SameLine();
        ImGui::Checkbox("Показать повтор", &authShowPassword2);
        if (authError[0] != '\0') ImGui::TextColored(errColor, "%s", authError);
        if (authInfo[0] != '\0') ImGui::TextColored(okColor, "%s", authInfo);
        ImGui::Dummy(ImVec2(0, 4));
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.18f, 0.35f, 0.15f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.22f, 0.42f, 0.19f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.15f, 0.31f, 0.13f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.98f, 0.97f, 0.95f, 1.0f));
        if (ImGui::Button("Создать аккаунт", ImVec2(-1, 44))) submit = true;
        ImGui::PopStyleColor(4);
        if (submit) {
            std::string name = GuiUtils::trimStr(regNameBuf);
            std::string login = GuiUtils::trimStr(loginBuf);
            std::string phone = GuiUtils::trimStr(regPhoneBuf);
            std::string email = GuiUtils::trimStr(regEmailBuf);
            std::string password = regPasswordBuf;
            std::string password2 = regPassword2Buf;
            authError[0] = '\0';
            authInfo[0] = '\0';
            if (name.empty()) {
                snprintf(authError, sizeof(authError), "Укажите имя.");
            } else if (!AuthService::isValidLogin(login)) {
                snprintf(authError, sizeof(authError), "Логин: 3-32 символа, только буквы, цифры, _ . -");
            } else if (auth.findUser(login)) {
                snprintf(authError, sizeof(authError), "Такой логин уже занят. Выберите другой.");
            } else if (!isValidPhone(phone)) {
                snprintf(authError, sizeof(authError), "Неверный формат телефона. Пример: +375-29-123-45-67");
            } else if (!AuthService::isValidEmail(email)) {
                snprintf(authError, sizeof(authError), "Неверный формат email.");
            } else if (password.size() < 4) {
                snprintf(authError, sizeof(authError), "Пароль должен быть не короче 4 символов.");
            } else if (password != password2) {
                snprintf(authError, sizeof(authError), "Пароли не совпадают.");
            } else {
                UserAccount u;
                u.login = login;
                u.passwordHash = AuthService::hashToString(AuthService::hashPassword(login, password));
                u.name = name;
                u.phone = phone;
                u.email = email;
                u.isAdmin = false;
                auth.registerUser(u);
                if (!auth.saveUsers()) {
                    auth.unregisterLast();
                    snprintf(authError, sizeof(authError), "Не удалось сохранить аккаунт в users.txt");
                } else {
                    regNameBuf[0] = regPhoneBuf[0] = regEmailBuf[0] = '\0';
                    app.startSession(auth.lastUser());
                }
            }
        }
    }
    ImGui::End();
}


void LoginScreen::resetAfterLogin() {
    authFailedAttempts = 0;
    authError[0] = '\0';
    authInfo[0] = '\0';
    passwordBuf[0] = '\0';
    regPasswordBuf[0] = '\0';
    regPassword2Buf[0] = '\0';
}

void LoginScreen::resetAfterLogout() {
    loginBuf[0] = '\0';
    passwordBuf[0] = '\0';
    regPasswordBuf[0] = '\0';
    regPassword2Buf[0] = '\0';
    authError[0] = '\0';
    authInfo[0] = '\0';
    authFailedAttempts = 0;
    authRegisterMode = false;
}

