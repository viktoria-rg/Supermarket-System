#include "System.h"

using std::cout;
using std::endl;

System::System(): users(SYSTEM_CONSTANTS::INITIAL_CAPACITY), 
                products(SYSTEM_CONSTANTS::INITIAL_CAPACITY),      
                categories(SYSTEM_CONSTANTS::INITIAL_CAPACITY), 
                transactions(SYSTEM_CONSTANTS::INITIAL_CAPACITY),
                pendingCashiers(),
                feed(SYSTEM_CONSTANTS::INITIAL_CAPACITY),
                giftCards(SYSTEM_CONSTANTS::INITIAL_CAPACITY) {
    //loadUsers();
    //listWorkers();
    //loadCategories();
    //listCategories();
    // load pending cashiers
    loadPendingCashiers();

    //loadCategories();   
    //loadProducts();
    //listProducts();
}

System::~System() {
    for (int i = 0; i < users.size(); ++i){
        delete users[i];
    }
    for (int i = 0; i < products.size(); ++i){
        delete products[i];
    }
    for (int i = 0; i < giftCards.size(); ++i){
        delete giftCards[i];
    }
}


void System::login(int id, const MyString& password) {
    if(loggedIn != nullptr){
        cout << "You are already logged in." << endl;
        return;
    }

    if (id > 0 && users.size() >= id) {
        User* currUser = users[id - 1];
        if (currUser && currUser->getId() == id){
            if(currUser->checkPassword(password)) {
                loggedIn = currUser;
                cout << "Login successful. Welcome, " << currUser->getFullName() << "!" << endl;
                
                // log the event
                logEvent(currUser->getFullName(), "Logged in");
                
                // get a message if there are pending cashier registration requests
                if (loggedIn->getRole() == UserRole::Manager && !pendingCashiers.isEmpty()) {
                    cout << "You have " << pendingCashiers.getSize() << " pending cashier registration requests." << endl;
                }
                
                return;
            }
            else{
                cout << "Login failed: Invalid password" << endl;
            }
        }
        else{
            cout << "Login failed: Invalid ID" << endl;
        }
    }
    else{
        cout << "Login failed: ID out of range" << endl;
    }
}

void System::registerUser(const MyString& roleStr,
                          const MyString& firstName,
                          const MyString& lastName,
                          const MyString& phone,
                          int age,
                          const MyString& password) {

    for (int i = 0; i < users.size(); ++i) {
        if (users[i] && users[i]->getPhone() == phone) {
            cout << "Phone already used." << endl;
            return;
        }
    }

    UserRole role = parseUserRole(roleStr);


    if (role == UserRole::Manager) {
        Manager* manager = new Manager(users.size() + 1, firstName, lastName, phone, age, password);
        users.push_back(manager);

        cout << "Manager registered successfully." << endl;
        cout << "Special code has been saved to file." << endl;

        logEvent(firstName + " " + lastName, "Registered as manager");

        cout << "Your special code is: " << manager->getSpecialCode() << endl;

        return;
    }

    if (role == UserRole::Cashier) {
        RegistrationRequest request{firstName, lastName, phone, age, password};
        pendingCashiers.push(request);
        cout << "Cashier registration request sent. Awaiting manager approval." << endl;
        return;
    }

    cout << "Unknown role. Use 'manager' or 'cashier'." << endl;
}


void System::approveNextCashier(const MyString& specialCode) {
    if (!loggedIn || loggedIn->getRole() != UserRole::Manager) {
        cout << "Only managers can approve requests." << endl;
        return;
    }

    Manager* mgr = dynamic_cast<Manager*>(loggedIn);
    if (!mgr || mgr->getSpecialCode() != specialCode) {
        cout << "Invalid special code." << endl;
        return;
    }

    if (pendingCashiers.isEmpty()) {
        cout << "No pending cashier requests." << endl;
        return;
    }

    const RegistrationRequest& req = pendingCashiers.front();

    int id = users.size() + 1;
    Cashier* cashier = new Cashier(id, req.firstName, req.lastName, req.phone, req.age, req.password);
    users.push_back(cashier);
    pendingCashiers.pop();

    logEvent(loggedIn->getFullName(), "Approved new cashier: " + req.firstName + " " + req.lastName);
    cout << "Cashier approved and added to the system." << endl;
}

void System::declineNextCashier(const MyString& specialCode) {
    if (!loggedIn || loggedIn->getRole() != UserRole::Manager) {
        cout << "Only managers can decline requests." << endl;
        return;
    }

    Manager* mgr = dynamic_cast<Manager*>(loggedIn);
    if (!mgr || mgr->getSpecialCode() != specialCode) {
        cout << "Invalid special code." << endl;
        return;
    }

    if (pendingCashiers.isEmpty()) {
        cout << "No pending cashier requests to decline." << endl;
        return;
    }

    const RegistrationRequest& req = pendingCashiers.front();
    pendingCashiers.pop();

    logEvent(loggedIn->getFullName(), "Declined cashier request from " + req.firstName + " " + req.lastName);
    cout << "Cashier request declined." << endl;
}


void System::listWorkers() const {
    for (int i = 0; i < users.size(); ++i) {
        if (users[i] != nullptr){
            users[i]->printInfo();
        }
    }
}

void System::listProducts() const {
    for (int i = 0; i < products.size(); ++i){
        if (products[i] != nullptr){
            products[i]->printInfo();
        }
    }
}

void System::listProductsByCategory(const MyString& categoryName) const {
    bool found = false;

    for (int i = 0; i < products.size(); ++i) {
        if(products[i] != nullptr){
            if (products[i]->getCategory().getName() == categoryName) {
                products[i]->printInfo();
                found = true;
            }
        }
    }

    if (!found) {
        cout << "No products found in category: " << categoryName << endl;
    }
}


void System::listFeed() const {
    for (int i = 0; i < feed.size(); ++i) {
        const FeedEvent& e = feed[i];
        cout << "[" << e.dateTime << "] " << e.executor << ": " << e.description << endl;
    }
}

void System::listTransactions() const {
    if (transactions.size() == 0) {
        cout << "No transactions found." << endl;
        return;
    }

    for (int i = 0; i < transactions.size(); ++i) {
        const Transaction& t = transactions[i];
        cout << "Transaction ID: " << t.id << endl;
        cout << "Total Price: " << t.totalPrice << endl;
        cout << "Cashier: " << t.cashierName << endl;
        cout << "Date/Time: " << t.dateTime << endl;
        cout << "Receipt File: " << t.receiptFileName << endl;
        cout << "Items:" << endl;
        
        for (int j = 0; j < t.items.size(); ++j) {
            const TransactionItem& item = t.items[j];
            cout << "  " << item.productName << " x" << item.quantity << " @ " << item.subtotal << endl;
        }
    }
    cout << "-----------------------------" << endl;
}


void System::leave() {
    // TODO remove from files

    if (loggedIn != nullptr) {    
        // find the user's index in the vector
        int id = loggedIn->getId();
        int index = id - 1; 

        // if the user is a manager, delete their special code file
        if (loggedIn->getRole() == UserRole::Manager) {
            MyString filename = MyString(id) + "_special_code.txt";
            std::remove(filename.c_str());
        }

        // delete the user
        delete loggedIn;

        // remove from vector (set to nullptr to keep ids consistent)
        users[index] = nullptr;

        loggedIn = nullptr;
        cout << "User has left the system and their data has been deleted." << endl;
    } 
    
    else {
        cout << "No user is currently logged in." << endl;
    }
}

void System::promoteCashier(int id, const MyString& specialCode) {
    if (!loggedIn || loggedIn->getRole() != UserRole::Manager) {
        cout << "Only managers can promote cashiers." << endl;
        return;
    }

    Manager* mgr = dynamic_cast<Manager*>(loggedIn);
    if (!mgr || mgr->getSpecialCode() != specialCode) {
        cout << "Invalid special code." << endl;
        return;
    }

    if (id < 1 || id > users.size() || !users[id - 1]) {
        cout << "Invalid user ID." << endl;
        return;
    }

    if (users[id - 1]->getRole() != UserRole::Cashier) {
        cout << "User is not a cashier." << endl;
        return;
    }

    Cashier* old = dynamic_cast<Cashier*>(users[id - 1]);
    Manager* promoted = new Manager(
        id,
        old->getFirstName(),
        old->getLastName(),
        old->getPhone(),
        old->getAge(),
        old->getPassword()
    );

    delete users[id - 1];
    users[id - 1] = promoted;

    cout << "Cashier #" << id << " has been promoted to manager." << endl;
    logEvent(loggedIn->getFullName(), "Promoted cashier #" + MyString(id));
}


void System::logout() {
    logEvent(loggedIn->getFullName(), "Logged out.");
    loggedIn = nullptr;
}


UserRole System::parseUserRole(const MyString& roleStr) {
        if (roleStr == "Manager") return UserRole::Manager;
        if (roleStr == "Cashier") return UserRole::Cashier;
        return UserRole::None;
}

void System::sell() {
    if (!loggedIn || loggedIn->getRole() != UserRole::Cashier) {
        cout << "Only cashiers can perform sales." << endl;
        return;
    }

    GiftCard* selectedCard = nullptr;

    // ask for gift card code
    std::cout << "Do you have a gift card code? (enter code or NONE): ";
    MyString voucherInput;
    std::cin >> voucherInput;

    if (voucherInput != "NONE") {
        for (int i = 0; i < giftCards.size(); ++i) {
            if (giftCards[i]->getCode() == voucherInput) {
                if (!giftCards[i]->isUsed()) {
                    selectedCard = giftCards[i];
                    break;
                } else {
                    std::cout << "This gift card has already been used." << std::endl;
                }
            }
        }

        if (!selectedCard) {
            std::cout << "Invalid or used gift card." << std::endl;
        } else {
            std::cout << "Gift card accepted. Discount: "
                      << selectedCard->getDiscount() << "% ("
                      << selectedCard->getName() << ")\n";
        }
    }

    double totalPrice = 0.0;
    int transactionId = transactions.size() + 1;

    MyVector<TransactionItem> soldItems;

    while (true) {
        cout << "Products:\n";
        for (int i = 0; i < products.size(); ++i) {
            if (products[i]) {
                cout << (i + 1) << ". " << products[i]->getName()
                     << " : " << products[i]->getPrice()
                     << " : " << products[i]->getAvailable() << "\n";
            }
        }

        cout << "\nTransaction ID: " << transactionId << "\n";
        cout << "Price: " << totalPrice << "\n";

        cout << "Enter product ID to sell. Enter END to end the transaction:> ";
        MyString input;
        std::cin >> input;
        if (input == "END") break;

        int prodId = input.toInt();
        if (prodId < 1 || prodId > products.size() || !products[prodId - 1]) {
            cout << "Invalid product ID.\n";
            continue;
        }

        cout << "Enter quantity:> ";
        double qty;
        std::cin >> qty;

        Product* prod = products[prodId - 1];
        if (qty <= 0 || qty > prod->getAvailable()) {
            cout << "Invalid quantity.\n";
            continue;
        }

        if (!prod->removeAmount(qty)) {
            cout << "Could not remove quantity.\n";
            continue;
        }

        double price = prod->getPrice();
        double subtotal = price * qty;

        // apply discount if applicable
        if (selectedCard && selectedCard->isApplicable(prod->getCategory().getName())) {
            double discountFactor = 1.0 - selectedCard->getDiscount() / 100.0;
            subtotal *= discountFactor;
        }

        totalPrice += subtotal;
        soldItems.push_back({ prodId - 1, qty, subtotal });
    }

    if (soldItems.size() == 0) {
        cout << "No products sold. Transaction canceled.\n";
        return;
    }

    // Receipt
    MyString fileName = "receipt_" + MyString(transactionId) + ".txt";
    std::ofstream file(fileName.c_str());
    if (!file) {
        cout << "Warning: Failed to open receipt file properly.\n";
        return;
    }

    file << "RECEIPT\n";
    file << "TRANSACTION_ID:" << transactionId << "\n";
    file << "CASHIER_ID:" << loggedIn->getId() << "\n";
    file << getCurrentDateTime().c_str() << "\n";
    file << "------------------------------\n";

    for (int i = 0; i < soldItems.size(); ++i) {
        int idx = soldItems[i].productName.toInt();
        double qty = soldItems[i].quantity;
        double finalSubtotal = soldItems[i].subtotal;

        file << products[idx]->getName() << "\n";
        file << qty << "*" << products[idx]->getPrice()
             << " - " << finalSubtotal << "\n";
    }

    file << "###\n";
    file << "TOTAL: " << totalPrice << "\n";

    if (selectedCard) {
        file << "DISCOUNT CODE USED: " << selectedCard->getCode()
             << " (" << selectedCard->getDiscount() << "% off)\n";
    }

    file.close();

    // create transaction object
    Transaction t;
    t.id = transactionId;
    t.totalPrice = totalPrice;
    t.cashierName = loggedIn->getFullName();
    t.dateTime = getCurrentDateTime();
    t.receiptFileName = fileName;

    for (int i = 0; i < soldItems.size(); ++i) {
        int idx = soldItems[i].productName.toInt();
        t.items.push_back({ products[idx]->getName(), soldItems[i].quantity, soldItems[i].subtotal });
    }

    transactions.push_back(t);

    if (selectedCard) {
        selectedCard->markUsed();
        logEvent(loggedIn->getFullName(), "Used gift card " + selectedCard->getCode());
    }

    loggedIn->incrementTransactionCount();
    logEvent(loggedIn->getFullName(), "Completed sale worth " + MyString(totalPrice));

    cout << "Transaction complete. Receipt saved to file.\n";
}



MyString System::getCurrentDateTime() {
    char buffer[20];
    time_t now = time(0);
    tm* tm_info = localtime(&now);
    strftime(buffer, 20, "%Y-%m-%d %H:%M:%S", tm_info);
    return MyString(buffer);
}


void System::logEvent(const MyString& executor, const MyString& description) {
    MyString dateTime = getCurrentDateTime();
    feed.push_back({executor, description, dateTime});
}

void System::saveUsers() {
    std::ofstream file("users.txt");
    if (!file.is_open()) {
        cout << "Error: Could not open users file for saving." << endl;
        return;
    }

    file << users.size() << std::endl;

    for (int i = 0; i < users.size(); ++i) {
        int id = i + 1;

        if (users[i]) {
            file << id << " "
                 << (users[i]->getRole() == UserRole::Manager ? "Manager" : "Cashier") << " "
                 << users[i]->getFirstName() << " "
                 << users[i]->getLastName() << " "
                 << users[i]->getPhone() << " "
                 << users[i]->getAge() << " "
                 << users[i]->getPassword() << std::endl;
        } else {
            file << id << " null" << std::endl;
        }
    }

    file.close();
}


/*
void System::loadUsers() {
    std::ifstream file("users.txt");

    if (!file.is_open()) {
        cout << "Error: Could not open users file for loading." << endl;
        return;
    }

    char line[256];

    int size = 0;
    file >> size;
    file.ignore(); 

    users.resize(size);


    while (file.getline(line, 256)) {
        if (strcmp(line, "null") == 0) {
            users.push_back(nullptr);
            continue;
        }

        std::stringstream ss(line); 

        int id, age;
        char role[16], first[32], last[32], phone[32], password[64];

        ss >> id >> role >> first >> last >> phone >> age >> password;

        MyString mRole(role), mFirst(first), mLast(last), mPhone(phone), mPass(password);

        User* user = nullptr;
        if (mRole == "Manager") {
            user = new Manager(mFirst, mLast, mPhone, age, mPass);
        } 
        else if (mRole == "Cashier") {
            user = new Cashier(mFirst, mLast, mPhone, age, mPass);
        }

        if (user != nullptr) {
            user->setId(id); 
            users.push_back(user);
        } else {
            users.push_back(nullptr);
        }
    }

    file.close();
}
*/

void System::loadUsers() {
    std::ifstream file("users.txt");

    if (!file.is_open()) {
        cout << "DEBUG: Error: Could not open users file for loading." << endl;
        return;
    } else {
        cout << "DEBUG: Opened users.txt for reading." << endl;
    }

    int size;
    file >> size;
    file.ignore();
    cout << "DEBUG: Expecting to load " << size << " users." << endl;

    char line[256];
    int lastUsedId = 0;

    for (int i = 0; i < size; ++i) {
        file.getline(line, 256);
        cout << "DEBUG: Read line: [" << line << "]" << endl;

        int id;
        char role[16];
        std::stringstream ss(line);
        ss >> id >> role;
        cout << "DEBUG: Parsed id = " << id << ", role = " << role << endl;

        if (strcmp(role, "null") == 0) {    
            users.push_back(nullptr);
            lastUsedId = id;
            cout << "DEBUG: User #" << id << " is null." << endl;
            continue;
        }

        int age;
        char first[32], last[32], phone[32], password[64];
        ss >> first >> last >> phone >> age >> password;
        cout << "DEBUG: Parsed first = " << first << ", last = " << last
             << ", phone = " << phone << ", age = " << age << ", password = " << password << endl;

        MyString mRole(role), mFirst(first), mLast(last), mPhone(phone), mPass(password);
        User* user = nullptr;

        if (mRole == "Manager") {
            user = new Manager(id, mFirst, mLast, mPhone, age, mPass);
            cout << "DEBUG: Created Manager: " << mFirst << " " << mLast << endl;
        } 
        else if (mRole == "Cashier") {
            user = new Cashier(id, mFirst, mLast, mPhone, age, mPass);
            cout << "DEBUG: Created Cashier: " << mFirst << " " << mLast << endl;
        }

        if (user != nullptr) {
            users.push_back(user);
            lastUsedId = id;
            cout << "DEBUG: Set user ID to " << id << " and pushed to users." << endl;
        } else {
            users.push_back(nullptr);
            cout << "DEBUG: Unknown role, pushed nullptr." << endl;
        }
    }

    nextUserId = lastUsedId + 1;
    cout << "DEBUG: Finished loading users. nextUserId = " << nextUserId << endl;
    file.close();
}


void System::saveCategories() {
    std::ofstream file("categories.txt");
    file << categories.size() << "\n";
    for (int i = 0; i < categories.size(); ++i) {
        file << categories[i].getName() << "|" << categories[i].getDescription() << "\n";
    }
    file.close();
}

void System::loadCategories() {
    std::ifstream file("categories.txt");
    if (!file.is_open()) return;

    int size;
    file >> size;
    file.ignore();

    char line[256];
    for (int i = 0; i < size; ++i) {
        if (!file.getline(line, 256)) break;

        char* separator = strchr(line, '|');
        if (!separator) continue;

        *separator = '\0';
        char* name = line;
        char* description = separator + 1;

        categories.push_back(Category(MyString(name), MyString(description)));
    }

    file.close();
}

void System::listCategories() const {
    for (int i = 0; i < categories.size(); ++i) {
        std::cout << "[" << i << "] " 
                  << categories[i].getName() << " - " 
                  << categories[i].getDescription() << "\n";
    }
}


void System::saveProducts() {
    std::ofstream file("products.txt");
    file << products.size() << "\n";

    for (int i = 0; i < products.size(); ++i) {
        if (!products[i]) {
            file << "null\n";
            continue;
        }

        Product* p = products[i];
        MyString type = dynamic_cast<ProductByUnit*>(p) ? "Unit" : "Weight";

        file << type << " "
             << p->getName() << " "
             << p->getCategory().getName() << " "
             << p->getPrice() << " ";

        if (auto* u = dynamic_cast<ProductByUnit*>(p)) {
            file << u->getQuantity();
        } else if (auto* w = dynamic_cast<ProductByWeight*>(p)) {
            file << w->getKilograms();
        }

        file << "\n";
    }

    file.close();
}

void System::loadProducts(const MyString& filename) {
    std::ifstream file(filename.c_str());
    if (!file.is_open()) {
        std::cout << "Failed to open stock file: " << filename << std::endl;
        return;
    }

    char line[256];
    while (file.getline(line, 256)) {
        std::stringstream ss(line);
        char token[64];
        ss.getline(token, 64, ':');
        MyString type(token);

        if (type == "NEW") {
            ss.getline(token, 64, ':');
            MyString productType(token);

            ss.getline(token, 64, ':');
            MyString name(token);

            ss.getline(token, 64, ':');
            MyString categoryName(token);

            ss.getline(token, 64, ':');
            double price = atof(token);

            ss.getline(token, 64, ':');
            double quantity = atof(token);

            Category cat = getCategoryByName(categoryName);

            if (productType == "Unit") {
                products.push_back(new ProductByUnit(name, cat, price, (int)quantity));
            } else if (productType == "Weight") {
                products.push_back(new ProductByWeight(name, cat, price, quantity));
            } else {
                std::cout << "Unknown product type: " << productType << std::endl;
            }
        }
        else {
            // format: Unit:<id>:<quantity>
            MyString productType = type;
            ss.getline(token, 64, ':');
            int id = atoi(token);

            ss.getline(token, 64, ':');
            double qty = atof(token);

            if (id < 1 || id > products.size() || !products[id - 1]) {
                std::cout << "Invalid product ID in stock file: " << id << std::endl;
                continue;
            }

            if (productType == "Unit") {
                products[id - 1]->addAmount((int)qty);
            } else if (productType == "Weight") {
                products[id - 1]->addAmount(qty);
            } else {
                std::cout << "Unknown product type: " << productType << std::endl;
            }
        }
    }

    file.close();
    std::cout << "Products loaded successfully from " << filename << std::endl;
}


Category System::getCategoryByName(const MyString& name) const {
    for (int i = 0; i < categories.size(); ++i) {
        if (categories[i].getName() == name) {
            return categories[i];
        }
    }

    return Category(name, "Unknown category");
}


void System::warnCashier(int cashierId, const MyString& criticalityStr, const MyString& description) {
    if (!loggedIn || loggedIn->getRole() != UserRole::Manager) {
        cout << "Only managers can issue warnings." << endl;
        return;
    }

    Criticality crit;
    if (criticalityStr == "Low") crit = Criticality::Low;
    else if (criticalityStr == "Medium") crit = Criticality::Medium;
    else if (criticalityStr == "High") crit = Criticality::High;
    else {
        cout << "Invalid criticality level. Use Low, Medium or High." << endl;
        return;
    }

    for (int i = 0; i < users.size(); ++i) {
        if (users[i] && users[i]->getId() == cashierId && users[i]->getRole() == UserRole::Cashier) {
            Cashier* cashier = dynamic_cast<Cashier*>(users[i]);
            if (!cashier) {
                cout << "Error casting user to cashier." << endl;
                return;
            }

            Warning warning(loggedIn->getFullName(), description, crit);
            cashier->addWarning(warning);

            cout << "Warning added to cashier #" << cashierId << "." << endl;

            // log to feed
            logEvent(loggedIn->getFullName(), "Issued warning to cashier #" + MyString(cashierId));
            return;
        }
    }

    cout << "Cashier with ID " << cashierId << " not found." << endl;
}

void System::listWarningsForCashier(int cashierId) const {
    if (!loggedIn) {
        cout << "You must be logged in to view warnings." << endl;
        return;
    }

    for (int i = 0; i < users.size(); ++i) {
        User* u = users[i];
        if (u && u->getId() == cashierId && u->getRole() == UserRole::Cashier) {
            if (loggedIn->getRole() == UserRole::Manager || loggedIn->getId() == cashierId) {
                Cashier* cashier = dynamic_cast<Cashier*>(u);
                if (cashier) {
                    cashier->printWarnings();
                    return;
                }
            } else {
                cout << "You do not have permission to view these warnings." << endl;
                return;
            }
        }
    }

    cout << "Cashier with ID " << cashierId << " not found." << endl;
}


void System::fireCashier(int cashierId, const MyString& specialCode) {
    if (!loggedIn || loggedIn->getRole() != UserRole::Manager) {
        cout << "Only managers can fire cashiers." << endl;
        return;
    }

    Manager* mgr = dynamic_cast<Manager*>(loggedIn);
    if (!mgr || mgr->getSpecialCode() != specialCode) {
        cout << "Invalid special code." << endl;
        return;
    }

    for (int i = 0; i < users.size(); ++i) {
        if (users[i] && users[i]->getId() == cashierId && users[i]->getRole() == UserRole::Cashier) {
            delete users[i];
            users[i] = nullptr;

            cout << "Cashier #" << cashierId << " has been fired." << endl;

            logEvent(loggedIn->getFullName(), "Fired cashier #" + MyString(cashierId));
            return;
        }
    }

    cout << "Cashier with ID " << cashierId << " not found." << endl;
}

void System::addCategory(const MyString& name, const MyString& description) {
    if (!loggedIn || loggedIn->getRole() != UserRole::Manager) {
        cout << "Only managers can add categories." << endl;
        return;
    }

    // check if category already exists
    for (int i = 0; i < categories.size(); ++i) {
        if (categories[i].getName() == name) {
            cout << "Category with this name already exists." << endl;
            return;
        }
    }

    categories.push_back(Category(name, description));
    cout << "Category \"" << name << "\" added successfully." << endl;

    logEvent(loggedIn->getFullName(), "Added category \"" + name + "\"");
}

void System::deleteCategory(const MyString& name) {
    if (!loggedIn || loggedIn->getRole() != UserRole::Manager) {
        cout << "Only managers can delete categories." << endl;
        return;
    }

    // check if there are products in the category
    for (int i = 0; i < products.size(); ++i) {
        if (products[i] && products[i]->getCategory().getName() == name) {
            cout << "Cannot delete category \"" << name << "\" – it contains products." << endl;
            return;
        }
    }

    // find the index of the category
    for (int i = 0; i < categories.size(); ++i) {
        if (categories[i].getName() == name) {
            categories.removeAt(i);
            cout << "Category \"" << name << "\" deleted successfully." << endl;

            logEvent(loggedIn->getFullName(), "Deleted category \"" + name + "\"");
            return;
        }
    }

    cout << "Category \"" << name << "\" not found." << endl;
}


void System::addProduct(const MyString& type) {
    if (!loggedIn || loggedIn->getRole() != UserRole::Manager) {
        cout << "Only managers can add products." << endl;
        return;
    }

    if (type != "Unit" && type != "Weight") {
        cout << "Invalid product type. Use 'Unit' or 'Weight'." << endl;
        return;
    }

    MyString name, categoryName;
    double price = 0.0;

    cout << "Enter product name: ";
    std::cin >> name;

    cout << "Enter category name: ";
    std::cin >> categoryName;

    Category cat = getCategoryByName(categoryName);
    if (cat.getDescription() == "Unknown category") {
        cout << "Category not found. Please create it first." << endl;
        return;
    }

    cout << "Enter price: ";
    std::cin >> price;

    if (type == "Unit") {
        int qty;
        cout << "Enter quantity (units): ";
        std::cin >> qty;
        products.push_back(new ProductByUnit(name, cat, price, qty));
    } 
    else if (type == "Weight") {
        double kg;
        cout << "Enter weight (kg): ";
        std::cin >> kg;
        products.push_back(new ProductByWeight(name, cat, price, kg));
    }
    else {
        cout << "Invalid product type. Use 'Unit' or 'Weight'." << endl;
        return;
    }

    cout << "Product \"" << name << "\" added successfully." << endl;
    logEvent(loggedIn->getFullName(), "Added product \"" + name + "\"");
}


void System::deleteProduct(int id) {
    if (!loggedIn || loggedIn->getRole() != UserRole::Manager) {
        cout << "Only managers can delete products." << endl;
        return;
    }

    if (id < 1 || id > products.size()) {
        cout << "Invalid product ID." << endl;
        return;
    }

    int index = id - 1;

    if (!products[index]) {
        cout << "Product already deleted or not found." << endl;
        return;
    }

    cout << "Deleting product: " << products[index]->getName() << endl;
    delete products[index];
    products[index] = nullptr;

    logEvent(loggedIn->getFullName(), "Deleted product ID #" + MyString(id));
    cout << "Product #" << id << " deleted successfully." << endl;
}

void System::listUserData() const {
    if (!loggedIn) {
        cout << "No user is currently logged in." << endl;
        return;
    }

    loggedIn->printInfo();
}

void System::listWarnedCashiers(int minPoints) const {
    if (!loggedIn) {
        cout << "You must be logged in to view warned cashiers." << endl;
        return;
    }

    bool found = false;

    for (int i = 0; i < users.size(); ++i) {
        User* user = users[i];
        if (user && user->getRole() == UserRole::Cashier) {
            const Cashier* cashier = dynamic_cast<Cashier*>(user);
            int totalPoints = cashier->getTotalWarningPoints();
            if (totalPoints > minPoints) {
                cout << "[Cashier #" << cashier->getId() << "] "
                     << cashier->getFullName()
                     << " Warning Points: " << totalPoints << endl;
                found = true;
            }
        }
    }

    if (!found) {
        cout << "No cashiers found with more than " << minPoints << " warning points." << endl;
    }
}

void System::listGiftCards() const {
    for (int i = 0; i < giftCards.size(); ++i) {
        giftCards[i]->print();
    }
}


void System::loadGiftCards(const MyString& filename) {
    std::ifstream file(filename.c_str());
    if (!file.is_open()) {
        std::cout << "Could not open gift card file: " << filename << std::endl;
        return;
    }

    char line[256];
    while (file.getline(line, 256)) {
        std::stringstream ss(line);
        char token[64];

        // type
        ss.getline(token, 64, ':');
        MyString type(token);

        // code
        ss.getline(token, 64, ':');
        MyString code(token);

        if (type == "SingleCategory") {
            ss.getline(token, 64, ':');
            MyString categoryName(token);

            ss.getline(token, 64, ':');
            int percent = atoi(token);

            Category cat = getCategoryByName(categoryName);
            giftCards.push_back(new SingleCategory(code, cat, percent));
        }

        else if (type == "MultipleCategory") {
            ss.getline(token, 64, ':');
            int count = atoi(token);

            MyVector<Category> categories;
            for (int i = 0; i < count; ++i) {
                ss.getline(token, 64, ':');
                categories.push_back(getCategoryByName(token));
            }

            ss.getline(token, 64, ':');
            int percent = atoi(token);

            giftCards.push_back(new MultipleCategory(code, categories, percent));
        }

        else if (type == "AllProducts") {
            ss.getline(token, 64, ':');
            int percent = atoi(token);

            giftCards.push_back(new AllProducts(code, percent));
        }

        else {
            std::cout << "Unknown gift card type: " << type << std::endl;
        }
    }

    file.close();
    std::cout << "Gift cards loaded from " << filename << std::endl;
}


void System::listPendingCashiers() const {
    if (pendingCashiers.isEmpty()) {
        std::cout << "No pending cashiers." << std::endl;
        return;
    }

    std::cout << "Pending cashiers:" << std::endl;

    MyQueue<RegistrationRequest> temp = pendingCashiers;
    int index = 1;

    while (!temp.isEmpty()) {
        const RegistrationRequest& c = temp.front();

        std::cout << "[" << index++ << "] "
                  << c.firstName << " " << c.lastName
                  << ", Age: " << c.age
                  << ", Phone: " << c.phone
                  << ", Pending Code: " << c.password
                  << std::endl;

        temp.pop();
    }
}


void System::savePendingCashiers() {
    std::ofstream file("pending_cashiers.txt");
    if (!file.is_open()) {
        std::cout << "Failed to open pending_cashiers.txt for writing.\n";
        return;
    }

    MyQueue<RegistrationRequest> temp = pendingCashiers;
    file << temp.getSize() << "\n";

    while (!temp.isEmpty()) {
        const RegistrationRequest& r = temp.front();

        file << r.firstName << " "
             << r.lastName << " "
             << r.phone << " "
             << r.age << " "
             << r.password << "\n";

        temp.pop();
    }

    file.close();
}


void System::loadPendingCashiers() {
    std::ifstream file("pending_cashiers.txt");
    if (!file.is_open()) {
        std::cout << "No pending_cashiers.txt found. Skipping load.\n";
        return;
    }

    int size;
    file >> size;
    file.ignore();

    for (int i = 0; i < size; ++i) {
        char firstName[64], lastName[64], phone[32], password[64];
        int age;

        file >> firstName >> lastName >> phone >> age >> password;

        RegistrationRequest req;
        req.firstName = MyString(firstName);
        req.lastName = MyString(lastName);
        req.phone = MyString(phone);
        req.age = age;
        req.password = MyString(password);

        pendingCashiers.push(req);
    }

    file.close();
}


void System::saveTransactions() {
    std::ofstream file("transactions.txt");
    if (!file.is_open()) {
        std::cout << "Failed to open transactions.txt for writing.\n";
        return;
    }

    file << transactions.size() << "\n"; 

    for (int i = 0; i < transactions.size(); ++i) {
        const Transaction& t = transactions[i];

        file << "ID:" << t.id << "\n";
        file << "Cashier: " << t.cashierName << "\n";
        file << "Date: " << t.dateTime << "\n";
        file << "Total: " << t.totalPrice << "\n";

        for (int j = 0; j < t.items.size(); ++j) {
            const TransactionItem& item = t.items[j];
            file << "Item: " << item.productName << " "
                 << item.quantity << " "
                 << item.subtotal << "\n";
        }

        file << "###\n";
    }

    file.close();
}

void System::loadTransactions() {
    std::ifstream file("transactions.txt");
    if (!file.is_open()) {
        std::cout << "No transactions.txt found. Skipping load.\n";
        return;
    }

    int count;
    file >> count;
    file.ignore();

    for (int i = 0; i < count; ++i) {
        Transaction t;
        MyString line;

        // ID:<number>
        getline(file, line);
        t.id = line.split(':')[1].toInt();

        // Cashier: <full name>
        getline(file, line);
        t.cashierName = line.split(':')[1];

        // Date: <datetime>
        getline(file, line);
        t.dateTime = line.split(':')[1];

        // Total: <sum>
        getline(file, line);
        t.totalPrice = line.split(':')[1].toInt(); 

        // Items until ###
        while (getline(file, line)) {
            if (line == "###") break;

            if (line.split(':')[0] == "Item") {
                MyVector<MyString> parts = line.split(':')[1].split(' ');
                TransactionItem item;
                item.productName = parts[0];
                item.quantity = parts[1].toInt();    
                item.subtotal = parts[2].toInt();  
                t.items.push_back(item);
            }
        }

        transactions.push_back(t);
    }

    file.close();
}

