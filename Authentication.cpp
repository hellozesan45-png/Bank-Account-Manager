#ifndef AUTHENTICATION_CPP
#define AUTHENTICATION_CPP
#include <string>
#include "Bank.cpp"
using namespace std;
class Authentication {
private:
    Bank& bank;
    User* currentUser;
public:
    explicit Authentication(Bank& b) : bank(b), currentUser(nullptr) {}
    User* login(const string& username,const string& password) {
        User* user=bank.findUser(username);
        if(!user || !user->checkPassword(password))
            throw AuthenticationException("Incorrect username or password.");
        currentUser=user; return currentUser;
    }
    void logout() { currentUser=nullptr; }
    bool isLoggedIn() const { return currentUser!=nullptr; }
    User* getCurrentUser() const { return currentUser; }
    void requireAccess(const string& action) const {
        if(!currentUser) throw AuthenticationException("Please log in first.");
        if(!currentUser->canAccess(action)) throw PermissionDeniedException("You do not have permission to do that.");
    }
};
#endif
