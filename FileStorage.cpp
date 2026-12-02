#ifndef FILE_STORAGE_CPP
#define FILE_STORAGE_CPP
#include <fstream>
#include <iomanip>
#include <string>
#include "Bank.cpp"
using namespace std;

class FileStorage {
private:
    string directory;
public:
    explicit FileStorage(const string& dir="data") : directory(dir) {}
    void save(const Bank& bank) const {
        ofstream out(directory+"/bank_data.txt");
        if(!out) throw FileException("Cannot open data/bank_data.txt for writing. Make sure the data folder exists.");
        out<<setprecision(10);
        for(int i=0;i<bank.getUserCount();i++) {
            User* u=bank.getUserAt(i);
            out<<"USER "<<quoted(u->getRole())<<" "<<quoted(u->getId())<<" "
               <<quoted(u->getName())<<" "<<quoted(u->getUsername())<<" "
               <<quoted(u->getPasswordHash())<<"\n";
        }
        for(int i=0;i<bank.getBranchCount();i++) {
            Branch* b=bank.getBranchAt(i);
            out<<"BRANCH "<<quoted(b->getId())<<" "<<quoted(b->getName())<<" "
               <<quoted(b->getLocation())<<"\n";
        }
        for(int i=0;i<bank.getAccountCount();i++) {
            Account* a=bank.getAccountAt(i);
            out<<"ACCOUNT "<<quoted(a->getType())<<" "<<quoted(a->getNumber())<<" "
               <<quoted(a->getOwner()->getUsername())<<" "<<quoted(a->getBranch()->getId())
               <<" "<<a->getBalance()<<" "<<a->isActive()<<" "<<quoted(a->extraField())<<"\n";
            for(int j=0;j<a->getHistoryCount();j++) {
                const Transaction& t=a->getHistory(j);
                out<<"TRANSACTION "<<quoted(a->getNumber())<<" "<<quoted(t.getType())
                   <<" "<<t.getAmount()<<" "<<t.getBalanceAfter()<<" "<<quoted(t.getTimestamp())<<"\n";
            }
        }
        if(!out) throw FileException("An error occurred while writing the bank data.");
    }
    void load(Bank& bank) const {
        ifstream in(directory+"/bank_data.txt");
        if(!in) return; // First run: there is no saved file yet.
        string record;
        while(in>>record) {
            if(record=="USER") {
                string role,id,name,username,password;
                if(in>>quoted(role)>>quoted(id)>>quoted(name)>>quoted(username)>>quoted(password))
                    bank.loadUser(role,id,name,username,password);
                else break;
            } else if(record=="BRANCH") {
                string id,name,location;
                if(in>>quoted(id)>>quoted(name)>>quoted(location)) bank.loadBranch(id,name,location);
                else break;
            } else if(record=="ACCOUNT") {
                string type,number,username,branch,extra; double balance; bool active;
                if(in>>quoted(type)>>quoted(number)>>quoted(username)>>quoted(branch)>>balance>>active>>quoted(extra))
                    bank.loadAccount(type,number,username,branch,balance,active,extra);
                else break;
            } else if(record=="TRANSACTION") {
                string number,type,timestamp; double amount,after;
                if(in>>quoted(number)>>quoted(type)>>amount>>after>>quoted(timestamp))
                    bank.loadTransaction(number,type,amount,after,timestamp);
                else break;
            } else {
                string rest; getline(in,rest);
            }
        }
        if(in.bad()) throw FileException("An error occurred while reading bank_data.txt.");
    }
};
#endif
