#ifndef MENU_CPP
#define MENU_CPP
#include <iostream>
#include <string>
#include <limits>
#include "Input.cpp"
#include "FileStorage.cpp"
#include "Authentication.cpp"
using namespace std;

class Menu {
private:
    Bank& bank;
    FileStorage storage;
    Authentication auth;
    void saveSafely() {
        try { storage.save(bank); }
        catch(const BankException& e) { cout<<"SAVE WARNING: "<<e.what()<<"\n"; }
    }
    void customerSession() {
        User* user=auth.getCurrentUser();
        string username=user->getUsername();
        bool running=true;
        while(running) {
            cout<<"\n===== CUSTOMER MENU ("<<user->getName()<<") =====\n"
                <<"1. View my accounts\n2. Deposit\n3. Withdraw\n4. Transfer\n"
                <<"5. Transaction history\n0. Logout\n";
            int choice=readInt("Choose: ",0,5);
            try {
                switch(choice) {
                case 1: auth.requireAccess("view"); bank.listAccountsFor(username); break;
                case 2: {
                    auth.requireAccess("deposit");
                    string no=readRequiredLine("Account number: ");
                    double amount=readDouble("Deposit amount: ",0.01,1000000000.0);
                    Account* a=bank.findAccount(no);
                    if(!a || a->getOwner()->getUsername()!=username) throw PermissionDeniedException("That account does not belong to you.");
                    bank.deposit(no,amount); saveSafely(); cout<<"Deposit successful.\n"; break;
                }
                case 3: {
                    auth.requireAccess("withdraw");
                    string no=readRequiredLine("Account number: ");
                    double amount=readDouble("Withdrawal amount: ",0.01,1000000000.0);
                    Account* a=bank.findAccount(no);
                    if(!a || a->getOwner()->getUsername()!=username) throw PermissionDeniedException("That account does not belong to you.");
                    bank.withdraw(no,amount); saveSafely(); cout<<"Withdrawal successful.\n"; break;
                }
                case 4: {
                    auth.requireAccess("transfer");
                    string from=readRequiredLine("Your account number: ");
                    string to=readRequiredLine("Receiver account number: ");
                    Account* a=bank.findAccount(from);
                    if(!a || a->getOwner()->getUsername()!=username) throw PermissionDeniedException("The source account does not belong to you.");
                    double amount=readDouble("Transfer amount: ",0.01,1000000000.0);
                    bank.transfer(from,to,amount); saveSafely(); cout<<"Transfer successful.\n"; break;
                }
                case 5: auth.requireAccess("history"); bank.showHistory(username); break;
                case 0: running=false; auth.logout(); cout<<"Logged out.\n"; break;
                }
            } catch(const BankException& e) { cout<<"ERROR: "<<e.what()<<"\n"; }
        }
    }
    void adminSession() {
        bool running=true;
        while(running) {
            cout<<"\n===== ADMIN MENU =====\n"
                <<"1. View all accounts\n2. Search account\n3. View all transactions\n"
                <<"4. Close account\n5. Add branch\n6. Open account for customer\n"
                <<"7. Apply month-end interest\n8. Bank summary\n0. Logout\n";
            int choice=readInt("Choose: ",0,8);
            try {
                switch(choice) {
                case 1: bank.listAllAccounts(); break;
                case 2: {
                    string no=readRequiredLine("Account number: ");
                    Account* a=bank.findAccount(no);
                    if(!a) throw AccountNotFoundException("Account number does not exist.");
                    bank.showAccount(a); break;
                }
                case 3: bank.showAllHistory(); break;
                case 4: {
                    string no=readRequiredLine("Account number to close: ");
                    bank.closeAccount(no); saveSafely(); cout<<"Account closed.\n"; break;
                }
                case 5: {
                    string id=readRequiredLine("New branch ID: ");
                    string name=readRequiredLine("Branch name: ");
                    string loc=readRequiredLine("Branch location: ");
                    bank.addBranch(id,name,loc); saveSafely(); cout<<"Branch added.\n"; break;
                }
                case 6: {
                    string username=readRequiredLine("Customer username: ");
                    bank.listBranches();
                    string branch=readRequiredLine("Branch ID: ");
                    int type=readInt("1. Savings  2. Checking: ",1,2);
                    double opening=readDouble("Opening deposit: ",0,1000000000.0);
                    cout<<"Account created: "<<bank.openAccount(username,branch,to_string(type),opening)<<"\n";
                    saveSafely(); break;
                }
                case 7: bank.applyMonthEnd(); saveSafely(); cout<<"Month-end processing completed.\n"; break;
                case 8: bank.showSummary(); break;
                case 0: running=false; auth.logout(); cout<<"Admin logged out.\n"; break;
                }
            } catch(const BankException& e) { cout<<"ERROR: "<<e.what()<<"\n"; }
        }
    }
public:
    explicit Menu(Bank& b) : bank(b), storage("data"), auth(b) {}
    void run() {
        bool running=true;
        while(running) {
            cout<<"\n====================================\n"
                <<"       BANK ACCOUNT MANAGER\n"
                <<"====================================\n"
                <<"1. Customer registration\n2. Customer login\n3. Admin login\n0. Exit\n";
            int choice=readInt("Choose: ",0,3);
            try {
                if(choice==1) {
                    string name=readRequiredLine("Full name: ");
                    string username=readRequiredLine("Choose username: ");
                    string password=readRequiredLine("Choose password: ");
                    if(password.length()<4) throw BankException("Password must contain at least 4 characters.");
                    bank.addCustomer(name,username,password);
                    string number=bank.openAccount(username,"B01","1",0);
                    saveSafely();
                    cout<<"Registration successful. Your first savings account number is "<<number<<".\n";
                } else if(choice==2 || choice==3) {
                    string username=readRequiredLine("Username: ");
                    string password=readRequiredLine("Password: ");
                    User* user=auth.login(username,password);
                    if(choice==2 && user->getRole()!="Customer") throw PermissionDeniedException("Please use the admin login option.");
                    if(choice==3 && user->getRole()!="Admin") throw PermissionDeniedException("This login is for administrators only.");
                    cout<<"Welcome, "<<user->getName()<<"!\n";
                    if(user->getRole()=="Admin") adminSession(); else customerSession();
                } else if(choice==0) {
                    saveSafely(); running=false; cout<<"Thank you for using the bank system.\n";
                }
            } catch(const BankException& e) { cout<<"ERROR: "<<e.what()<<"\n"; }
        }
    }
};
#endif
