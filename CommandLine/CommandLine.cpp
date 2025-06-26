#include "CommandLine.h"


void CommandLine::run() {
    std::cout << "=== Supermarket System ===" << std::endl;
    std::cout << "Type 'help' for a list of commands." << std::endl;

    while (true) {
         std::cout << "\n> ";

        char buffer[256];
        std::cin.getline(buffer, 256);          
        if (std::cin.fail()) {                  
            std::cin.clear();
            std::cin.ignore(256, '\n');
            continue;
        }

        MyString inputLine(buffer);
        if (inputLine.getSize() == 0) continue;

        MyVector<MyString> tokens = inputLine.split(' ');
        if (tokens.size() == 0) continue;

        MyString cmd = tokens[0];

        if (cmd == "exit" || cmd == "quit") {
            std::cout << "Exiting system. Goodbye!" << std::endl;
            break;
        }

        if (cmd == "help") {
            std::cout << "Available commands:\n"
                      << "  register <role> <first> <last> <phone> <age> <password>\n"
                      << "  login <id> <password>\n"
                      << "  list-user-data\n"
                      << "  list-workers\n"
                      << "  list-products\n"
                      << "  list-products <category>\n"
                      << "  list-feed\n"
                      << "  list-transactions\n"
                      << "  sell\n"
                      << "  leave\n"
                      << "  logout\n"
                      << "  exit\n";
            continue;
        }

        handleCommand(tokens);
    }
}

void CommandLine::handleCommand(const MyVector<MyString>& tokens) {
    if (tokens.size() == 0) return;

    MyString cmd = tokens[0];

    if (cmd == "login" && tokens.size() >= 3) {
        int id = tokens[1].toInt();
        system->login(id, tokens[2]);
    }
    else if (cmd == "register" && tokens.size() >= 7) {
        system->registerUser(tokens[1], tokens[2], tokens[3], tokens[4], tokens[5].toInt(), tokens[6]);
    }
    else if (cmd == "approve" && tokens.size() == 2) {
    system->approveNextCashier(tokens[1]);
}
    else if (cmd == "list-user-data") {
        system->listUserData();
    }
    else if (cmd == "list-workers") {
        system->listWorkers();
    }
    else if (cmd == "list-products" && tokens.size() == 1) {
        system->listProducts();
    }
    else if (cmd == "list-products" && tokens.size() > 1) {
        system->listProductsByCategory(tokens[1]);
    }
    else if (cmd == "list-feed") {
        system->listFeed();
    }
    else if (cmd == "list-transactions") {
        system->listTransactions();
    }
    else if (cmd == "sell") {
        system->sell();
    }
    else if (cmd == "leave") {
        system->leave();
    }
    else if (cmd == "logout") {
        system->logout();
    }

    else if (cmd == "warn-cashier" && tokens.size() >= 4) {
        int id = tokens[1].toInt();
        MyString criticality = tokens[2];

        MyString description;
        for (int i = 3; i < tokens.size(); ++i) {
            description += tokens[i];
            if (i != tokens.size() - 1) description += " ";
        }

        system->warnCashier(id, criticality, description);
    }

    else if (cmd == "list-warnings" && tokens.size() == 2) {
        int id = tokens[1].toInt();
        system->listWarningsForCashier(id);
    }

    else if (cmd == "fire-cashier" && tokens.size() == 3) {
        int id = tokens[1].toInt();
        MyString code = tokens[2];
        system->fireCashier(id, code);
    }

    else if (cmd == "add-category" && tokens.size() >= 3) {
        MyString name = tokens[1];
        MyString desc;
        for (int i = 2; i < tokens.size(); ++i) {
            desc += tokens[i];
            if (i != tokens.size() - 1) desc += " ";
        }
        system->addCategory(name, desc);
    }

    else if (cmd == "delete-category" && tokens.size() == 2) {
        system->deleteCategory(tokens[1]);
    }

    else if (cmd == "add-product" && tokens.size() == 2) {
        system->addProduct(tokens[1]); // tokens[1] = Unit or Weight
    }

    else if (cmd == "delete-product" && tokens.size() == 2) {
        int id = tokens[1].toInt();
        system->deleteProduct(id);
    }

    else if (cmd == "decline" && tokens.size() == 2) {
        system->declineNextCashier(tokens[1]);
    }

    else if (cmd == "promote-cashier" && tokens.size() == 3) {
        int id = tokens[1].toInt();
        system->promoteCashier(id, tokens[2]);
    }

    else if (cmd == "list-warned-cashiers" && tokens.size() == 2) {
        int minPoints = tokens[1].toInt();
        system->listWarnedCashiers(minPoints);
    }

    else if (cmd == "load-gift-cards" && tokens.size() == 2) {
        system->loadGiftCards(tokens[1]);
    }
    else if (cmd == "list-gift-cards") {
       system->listGiftCards();
    }

    else if (cmd == "list-pending-cashiers") {
        system->listPendingCashiers();
    }
    else if (cmd == "load-products" && tokens.size() == 2) {
        system->loadProducts(tokens[1]);
    }

    else if (cmd == "save-pending-cashiers") {
        system->savePendingCashiers();
    }


    else if (cmd == "load-pending-cashiers") {
        system->loadPendingCashiers();
    }

    else if (cmd == "save-transactions") {
        system->saveTransactions();
    }
    
    else if (cmd == "load-transactions") {
        system->loadTransactions();
    }
    else if (cmd == "load-users") {
        system->loadUsers();
    }

    else if (cmd == "save-users") {
        system->saveUsers();
    }
    else if (cmd == "save-products") {
        system->saveProducts();
    }
    else if (cmd == "save-categories") {
        system->saveCategories();
    }
    else if (cmd == "load-categories") {
        system->loadCategories();
    }

    else {
        std::cout << "Unknown or malformed command: " << cmd << std::endl;
    }
}
