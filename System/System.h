#pragma once


// TODO - in the cpp or .h 
#include "../Utils/MyVector.hpp"
#include "../User/User.h"
#include "../User/Manager.h"
#include "../User/Cashier.h"
#include "../User/Warning.h"
#include "../Product/Product.h"
#include "../Product/ProductByUnit.h"
#include "../Product/ProductByWeight.h"
#include "../Product/Category.h"
#include "../Utils/MyQueue.hpp"
#include "../Utils/MyString.h"
#include "../GiftCard/GiftCard.h"
#include "../GiftCard/SingleCategory.h"
#include "../GiftCard/MultipleCategory.h"
#include "../GiftCard/AllProducts.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <ctime>
#include <cstring>

namespace SYSTEM_CONSTANTS {
    const int INITIAL_CAPACITY = 10;
}

struct TransactionItem {
    MyString productName;
    double quantity;
    double subtotal;
};

struct Transaction {
    int id;
    MyVector<TransactionItem> items;
    double totalPrice;
    MyString cashierName;
    MyString dateTime;
    MyString receiptFileName;
};



struct RegistrationRequest {
    MyString firstName;
    MyString lastName;
    MyString phone;
    int age;
    MyString password;
};

struct FeedEvent {
    MyString executor;      // Who performed the action
    MyString description;   // What happened
    MyString dateTime;      // When (as a string, e.g. "2024-05-20 14:33:12")
};

class System {
private:
    MyVector<User*> users;
    MyVector<Product*> products;
    MyVector<Category> categories;
    MyVector<Transaction> transactions;
    MyQueue<RegistrationRequest> pendingCashiers;
    MyVector<FeedEvent> feed; // all the events that happened
    MyVector<GiftCard*> giftCards;
    
    User* loggedIn = nullptr;   // ptr to the logged in user

public:
    System();

    ~System();

    void login(int id, const MyString& password);
    void registerUser(const MyString& role, const MyString& firstName, const MyString& lastName,
                      const MyString& phone, int age, const MyString& password);
    
    Category getCategoryByName(const MyString& name) const;
    
    void listUserData() const;
    void listWorkers() const;
    void listProducts() const;
    void listCategories() const;
    void listProductsByCategory(const MyString& categoryId) const;
    void listFeed() const;
    void listTransactions() const;
    void listGiftCards() const;
    
    void leave();
    void logout();

// Cashier
    void sell();

    // Manager
    void warnCashier(int cashierId, const MyString& criticalityStr, const MyString& description);
    void listWarningsForCashier(int cashierId) const;
    void fireCashier(int cashierId, const MyString& specialCode);
    void addCategory(const MyString& name, const MyString& description);
    void deleteCategory(const MyString& name);
    void addProduct(const MyString& type);
    void deleteProduct(int id);
    void approveNextCashier(const MyString& specialCode);
    void declineNextCashier(const MyString& specialCode);
    void promoteCashier(int id, const MyString& specialCode);
    void listWarnedCashiers(int minPoints) const;
    void loadGiftCards(const MyString& filename);
    void listPendingCashiers() const;
    void loadProducts(const MyString& filename);
    
    

    void savePendingCashiers();
    void saveTransactions();
    void saveSystem();//TODO - should call all the rest save functions
    void saveUsers();
    void saveProducts();
    void saveCategories(); 
    void saveFeed();    //TODO - should all be called by saveSystem
    
    void loadPendingCashiers();
    void loadTransactions();
    void loadSystem();//TODO - should call all the rest load functions
    void loadUsers();
    void loadProducts();
    void loadCategories();
    void loadFeed();

private:
    int nextUserId = 1;

    UserRole parseUserRole(const MyString& roleStr);
    MyString getCurrentDateTime();
    void logEvent(const MyString& executor, const MyString& description);

    
};
