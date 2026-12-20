#include "AuthService.h"
#include "GuiUtils.h"
#include <cctype>
#include <cstdio>
#include <fstream>

uint64_t AuthService::hashPassword(const std::string& login, const std::string& password) {
    uint64_t h = 1469598103934665603ULL;
    auto mix = [&h](unsigned char c) {
        h ^= (uint64_t)c;
        h *= 1099511628211ULL;
    };
    for (char c : login) mix((unsigned char)c);
    mix(0);
    for (char c : password) mix((unsigned char)c);
    return h;
}

std::string AuthService::hashToString(uint64_t h) {
    char buf[32];
    snprintf(buf, sizeof(buf), "%016llx", (unsigned long long)h);
    return buf;
}

bool AuthService::isValidLogin(const std::string& login) {
    if (login.size() < 3 || login.size() > 32) return false;
    for (char c : login) {
        auto u = static_cast<unsigned char>(c);
        if (!(std::isalnum(u) || c == '_' || c == '.' || c == '-')) return false;
    }
    return true;
}

bool AuthService::isValidEmail(const std::string& email) {
    size_t at = email.find('@');
    if (at == std::string::npos || at == 0 || at + 1 >= email.size()) return false;
    if (email.find('@', at + 1) != std::string::npos) return false;
    size_t dot = email.find('.', at + 1);
    if (dot == std::string::npos || dot == at + 1 || dot + 1 >= email.size()) return false;
    for (char c : email) if (std::isspace((unsigned char)c)) return false;
    return true;
}

const UserAccount* AuthService::findUser(const std::string& login) const {
    std::string key = GuiUtils::toLowerStr(GuiUtils::trimStr(login));
    for (const auto& u : users) {
        if (GuiUtils::toLowerStr(u.login) == key) return &u;
    }
    return nullptr;
}

bool AuthService::saveUsers() const {
    std::ofstream out("users.txt");
    if (!out) return false;
    for (const auto& u : users) {
        out << '"' << u.login << "\" \"" << u.passwordHash << "\" \"" << u.name << "\" \""
            << u.phone << "\" \"" << u.email << "\" " << (u.isAdmin ? 1 : 0) << "\n";
    }
    return true;
}

static std::vector<std::string> SplitQuoted(const std::string& s) {
    std::vector<std::string> tokens;
    std::string cur;
    bool inQuotes = false;
    for (size_t i = 0; i < s.size(); ++i) {
        char c = s[i];
        if (c == '"') {
            if (inQuotes && i + 1 < s.size() && s[i + 1] == '"') {
                cur += '"';
                ++i;
            } else {
                inQuotes = !inQuotes;
            }
        } else if (c == ' ' && !inQuotes) {
            if (!cur.empty()) {
                tokens.push_back(cur);
                cur.clear();
            }
        } else {
            cur += c;
        }
    }
    if (!cur.empty()) tokens.push_back(cur);
    return tokens;
}

void AuthService::loadUsers() {
    users.clear();
    users.push_back({"admin", hashToString(hashPassword("admin", "1234")), "Администратор", "", "", true});
    std::ifstream in("users.txt");
    if (!in) return;
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        auto p = SplitQuoted(line);
        if (p.size() < 6) continue;
        UserAccount u;
        u.login = p[0];
        u.passwordHash = p[1];
        u.name = p[2];
        u.phone = p[3];
        u.email = p[4];
        u.isAdmin = (p[5] == "1");
        if (GuiUtils::toLowerStr(u.login) == "admin") continue;
        users.push_back(u);
    }
}

void AuthService::startSession(const UserAccount& u) {
    loggedIn = true;
    admin = u.isAdmin;
    currentUserLogin = u.login;
    currentUserName = u.name;
    currentUserPhone = u.phone;
    currentUserEmail = u.email;
    
    
    
    
    
    
    
}

void AuthService::endSession() {
    loggedIn = false;
    admin = false;
    currentUserLogin.clear();
    currentUserName.clear();
    currentUserPhone.clear();
    currentUserEmail.clear();
    
    
    
    
    
    
    
    
    
    
    
}

bool AuthService::registerUser(const UserAccount& u) {
    users.push_back(u);
    return true;
}

void AuthService::unregisterLast() {
    if (!users.empty()) users.pop_back();
}

const UserAccount& AuthService::lastUser() const {
    return users.back();
}

