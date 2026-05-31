#include "warehouse.h"
#include <iostream>
#include <sstream>

using namespace std;

int main() {
    Warehouse warehouse;
    string line;
    
    cout << "=== Складская система ===\n";
    cout << "Команды: ADD <товар> <кол-во> <адрес> | REMOVE <товар> <кол-во> <адрес> | INFO | EXIT\n\n";
    
    while (true) {
        cout << "> ";
        getline(cin, line);
        
        if (line == "EXIT" || line == "exit") break;
        if (line.empty()) continue;
        
        istringstream iss(line);
        string cmd;
        iss >> cmd;
        
        if (cmd == "ADD" || cmd == "add") {
            string name, addr;
            int qty;
            iss >> name >> qty >> addr;
            
            string err;
            if (warehouse.addProduct(name, qty, addr, err))
                cout << "OK\n";
            else
                cout << err << "\n";
        }
        else if (cmd == "REMOVE" || cmd == "remove") {
            string name, addr;
            int qty;
            iss >> name >> qty >> addr;
            
            string err;
            if (warehouse.removeProduct(name, qty, addr, err))
                cout << "OK\n";
            else
                cout << err << "\n";
        }
        else if (cmd == "INFO" || cmd == "info") {
            warehouse.printInfo();
        }
        else {
            cout << "Неизвестная команда\n";
        }
    }
    
    return 0;
}