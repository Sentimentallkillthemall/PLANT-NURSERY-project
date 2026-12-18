#pragma once

#include <cstdint>
#include <string>
#include <vector>

struct UserAccount {
    std::string login;
    std::string passwordHash;
    std::string name;
    std::string phone;
    std::string email;
    bool isAdmin = false;
};

class AuthService {
public:
    void loadUsers();
    bool saveUsers() const;
    bool registerUser(const UserAccount& u);
    void unregisterLast();
    const UserAccount& lastUser() const;
    const UserAccount* findUser(const std::string& login) const;

    void startSession(const UserAccount& u);
    void endSession();
    bool isLoggedIn() const { return loggedIn; }
    bool isAdmin() const { return admin; }
    const std::string& getCurrentUserLogin() const { return currentUserLogin; }
    const std::string& getCurrentUserName() const { return currentUserName; }
    const std::string& getCurrentUserPhone() const { return currentUserPhone; }
    const std::string& getCurrentUserEmail() const { return currentUserEmail; }

    static uint64_t hashPassword(const std::string& login, const std::string& password);
    static std::string hashToString(uint64_t h);
    static bool isValidLogin(const std::string& login);
    static bool isValidEmail(const std::string& email);

private:
    std::vector<UserAccount> users;
    bool loggedIn = false;
    bool admin = false;
    std::string currentUserLogin;
    std::string currentUserName;
    std::string currentUserPhone;
    std::string currentUserEmail;
};
