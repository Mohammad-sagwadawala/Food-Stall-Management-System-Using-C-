#include <iostream>
#include <string>
#include <vector>
#include <limits>
using namespace std;

// ---------------- FOOD ITEM ----------------
struct FoodItem {
    string name;
    int price;
};

// ---------------- FOOD STALL ----------------
class FoodStall {
private:
    string stallName;
    string stallId;
    string mobile;
    vector<FoodItem> menu;

public:
    FoodStall() = default;

    void inputStallDetails() {
        cout << "Enter stall name: ";
        getline(cin, stallName);

        cout << "Enter stall ID: ";
        getline(cin, stallId);

        cout << "Enter mobile number: ";
        getline(cin, mobile);

        int total;
        cout << "Enter total number of food items: ";
        cin >> total;
        cin.ignore();

        for (int i = 0; i < total; i++) {
            FoodItem item;
            cout << "Enter food item " << i + 1 << " name: ";
            getline(cin, item.name);

            cout << "Enter price: ";
            cin >> item.price;
            cin.ignore();

            menu.push_back(item);
        }
    }

    void displayStall() const {
        cout << "\n=== Stall Details ===\n";
        cout << "Name: " << stallName << "\n";
        cout << "ID: " << stallId << "\n";
        cout << "Mobile: " << mobile << "\n";
        cout << "Total Items: " << menu.size() << "\n";

        for (size_t i = 0; i < menu.size(); i++) {
            cout << "  " << i + 1 << ". " << menu[i].name
                 << " — " << menu[i].price << "₹\n";
        }
    }

    void displayMenu() const {
        cout << "\n=== Menu of " << stallName << " ===\n";
        for (size_t i = 0; i < menu.size(); i++) {
            cout << "  " << i + 1 << ". " << menu[i].name
                 << " — " << menu[i].price << "₹\n";
        }
    }

    string getId() const {
        return stallId;
    }

    const vector<FoodItem>& getMenu() const {
        return menu;
    }

    string getStallName() const {
        return stallName;
    }
};

// ---------------- SYSTEM CONTROL ----------------
class SystemControl {
private:
    vector<FoodStall> stalls;

public:
    const string adminUser = "mohammad";
    const string adminPass = "password";

    bool adminLogin() {
        string user, pass;

        cout << "\n--- ADMIN LOGIN ---\n";
        cout << "Username: ";
        cin >> user;

        cout << "Password: ";
        cin >> pass;
        cin.ignore();

        return (user == adminUser && pass == adminPass);
    }

    void addStall() {
        FoodStall fs;
        cin.ignore();
        fs.inputStallDetails();
        stalls.push_back(fs);
        cout << "\nStall added successfully!\n";
    }

    void viewAllStalls() {
        if (stalls.empty()) {
            cout << "\nNo stalls available.\n";
            return;
        }
        for (const auto& s : stalls) {
            s.displayStall();
        }
    }

    void deleteStall() {
        string id;
        cout << "Enter stall ID to delete: ";
        cin >> id;

        for (size_t i = 0; i < stalls.size(); i++) {
            if (stalls[i].getId() == id) {
                stalls.erase(stalls.begin() + i);
                cout << "\nStall deleted!\n";
                return;
            }
        }
        cout << "Stall not found!\n";
    }

    // ---------------- CUSTOMER ORDERING SYSTEM ----------------
    void takeOrder(const FoodStall& stall) {
        const vector<FoodItem>& menu = stall.getMenu();

        vector<int> selectedItems;
        vector<int> quantity;

        cout << "\n=== Ordering from " << stall.getStallName() << " ===\n";

        while (true) {
            stall.displayMenu();

            int choice;
            cout << "\nEnter item number to order (0 to finish): ";
            cin >> choice;

            if (choice == 0) break;

            if (choice < 1 || choice > (int)menu.size()) {
                cout << "Invalid item!\n";
                continue;
            }

            int qty;
            cout << "Enter quantity: ";
            cin >> qty;

            selectedItems.push_back(choice - 1);
            quantity.push_back(qty);

            cout << "Item added!\n";
        }

        if (selectedItems.empty()) {
            cout << "\nNo items selected. Returning...\n";
            return;
        }

        // ---------------- PRINT BILL ----------------
        int grandTotal = 0;

        cout << "\n================= BILL =================\n";
        cout << "Stall: " << stall.getStallName() << "\n\n";
        cout << "Item\t\tQty\tPrice\tTotal\n";
        cout << "-----------------------------------------\n";

        for (size_t i = 0; i < selectedItems.size(); i++) {
            const FoodItem& item = menu[selectedItems[i]];
            int qty = quantity[i];
            int total = item.price * qty;

            cout << item.name << "\t\t"
                 << qty << "\t"
                 << item.price << "\t"
                 << total << "\n";

            grandTotal += total;
        }

        cout << "-----------------------------------------\n";
        cout << "Grand Total:\t\t\t" << grandTotal << "₹\n";
        cout << "=========================================\n\n";
    }

    // ---------------- CUSTOMER MODE ----------------
    void customerMode() {
        cout << "\n--- CUSTOMER MODE ---\n";

        if (stalls.empty()) {
            cout << "No stalls available.\n";
            return;
        }

        cout << "\nAvailable Food Stalls:\n";
        for (const auto& s : stalls)
            s.displayStall();

        string id;
        cout << "\nEnter stall ID to view menu & order: ";
        cin >> id;

        for (const auto& s : stalls) {
            if (s.getId() == id) {
                takeOrder(s);
                return;
            }
        }
        cout << "Invalid stall ID!\n";
    }

    // ---------------- ADMIN PANEL ----------------
    void adminPanel() {
        int choice;

        while (true) {
            cout << "\n===== ADMIN PANEL =====\n";
            cout << "1. Add Stall\n";
            cout << "2. View All Stalls\n";
            cout << "3. Delete Stall\n";
            cout << "4. Logout\n";
            cout << "Enter choice: ";
            cin >> choice;

            switch (choice) {
                case 1: addStall(); break;
                case 2: viewAllStalls(); break;
                case 3: deleteStall(); break;
                case 4: return;
                default: cout << "Invalid choice!\n";
            }
        }
    }

    // ---------------- MAIN MENU ----------------
    void mainMenu() {
        int choice;

        while (true) {
            cout << "\n===== MAIN MENU =====\n";
            cout << "1. Admin Login\n";
            cout << "2. Customer Mode\n";
            cout << "3. Exit\n";
            cout << "Enter choice: ";
            cin >> choice;

            switch (choice) {
                case 1:
                    if (adminLogin()) adminPanel();
                    else cout << "Invalid login!\n";
                    break;

                case 2:
                    customerMode();
                    break;

                case 3:
                    cout << "Goodbye!\n";
                    return;

                default:
                    cout << "Invalid choice!\n";
            }
        }
    }
};

// ---------------- MAIN ----------------
int main() {
    SystemControl system;
    system.mainMenu();
    return 0;
}