#pragma once

#include "AuthService.h"
#include "imgui.h"

class GuiApp;

class LoginScreen {
public:
    LoginScreen(GuiApp& app, AuthService& auth);
    void draw();
    void resetAfterLogin();
    void resetAfterLogout();

private:
    GuiApp& app;
    AuthService& auth;

    char loginBuf[256] = "";
    char passwordBuf[256] = "";
    bool authRegisterMode = false;
    bool authShowPassword = false;
    bool authShowPassword2 = false;
    char regNameBuf[256] = "";
    char regPhoneBuf[256] = "";
    char regEmailBuf[256] = "";
    char regPasswordBuf[256] = "";
    char regPassword2Buf[256] = "";
    char authError[512] = "";
    char authInfo[512] = "";
    int authFailedAttempts = 0;
};
