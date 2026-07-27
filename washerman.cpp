#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <ctime>
#include <map>
using namespace std;

enum SubscriptionPlan { NONE, BASIC, PREMIUM };
enum OrderStatus { PENDING, WASHING, IRONING, READY, DELIVERED };

string getPlanName(SubscriptionPlan plan) {
    switch (plan) {
        case BASIC: return "Basic (10%)";
        case PREMIUM: return "Premium (20%)";
        default: return "None";
    }
}

float getDiscountRate(SubscriptionPlan plan) {
    if (plan == BASIC) return 0.10;
    if (plan == PREMIUM) return 0.20;
    return 0.0;
}

string getStatusName(OrderStatus status) {
    switch (status) {
        case PENDING: return "Pending";
        case WASHING: return "Washing";
        case IRONING: return "Ironing";
        case READY: return "Ready for Pickup";
        case DELIVERED: return "Delivered";
        default: return "Unknown";
    }
}

struct Student {
    string name;
    int roomNumber;
    string hostelNumber;
    string scholarId;
    SubscriptionPlan subscription;
};

struct ClothItem {
    string type;
    int quantity;
    float pricePerItem;
};

float calculateTotal(const vector<ClothItem>& items) {
    float total = 0;
    for (auto& item : items)
        total += item.quantity * item.pricePerItem;
    return total;
}

Student loadStudent(const string& scholarId) {
    ifstream fin("users.txt");
    Student s;
    s.roomNumber = -1;
    string sub;
    while (fin >> s.roomNumber >> ws) {
        getline(fin, s.name);
        getline(fin, s.hostelNumber);
        getline(fin, s.scholarId);
        getline(fin, sub);
        if (s.scholarId == scholarId) {
            if (sub == "basic") s.subscription = BASIC;
            else if (sub == "premium") s.subscription = PREMIUM;
            else s.subscription = NONE;
            return s;
        }
    }
    s.roomNumber = -1;
    return s;
}

void saveStudent(const Student& s) {
    ofstream fout("users.txt", ios::app);
    string sub;
    if (s.subscription == BASIC) sub = "basic";
    else if (s.subscription == PREMIUM) sub = "premium";
    else sub = "none";
    fout << s.roomNumber << " | "
         << s.name << " | "
         << s.hostelNumber << " | "
         << s.scholarId << " | "
         << sub << " | " << endl;
    fout.close();
}

class LaundryRequest {
protected:
    Student student;
    vector<ClothItem> clothes;
    int requestId;
    OrderStatus status;
    time_t timestamp;

public:
    LaundryRequest(Student s, vector<ClothItem> c, int id)
        : student(s), clothes(c), requestId(id), status(PENDING) {
        time(&timestamp);
    }

    virtual void updateStatus(OrderStatus newStatus) {
        status = newStatus;
    }

    virtual void printReceipt() const {
        cout << "\n╔══════════════════════════════════════════════╗\n";
        cout << "║               LAUNDRY RECEIPT               ║\n";
        cout << "╚══════════════════════════════════════════════╝\n";
        cout << "Request ID     : " << requestId << "\n";
        cout << "Date/Time      : " << ctime(&timestamp);
        cout << "Status         : " << getStatusName(status) << "\n";
        cout << "----------------------------------------------\n";
        cout << "Name           : " << student.name << "\n";
        cout << "Room           : " << student.roomNumber << "\n";
        cout << "Hostel         : " << student.hostelNumber << "\n";
        cout << "Plan           : " << getPlanName(student.subscription) << "\n";
        cout << "----------------------------------------------\n";
        cout << left << setw(15) << "Cloth Type" << setw(10) << "Qty" << setw(15) << "Rate (₹)" << setw(15) << "Amount (₹)" << "\n";
        cout << "----------------------------------------------\n";

        for (auto &cloth : clothes) {
            cout << left << setw(15) << cloth.type
                 << setw(10) << cloth.quantity
                 << "₹" << setw(13) << fixed << setprecision(2) << cloth.pricePerItem
                 << "₹" << fixed << setprecision(2) << cloth.quantity * cloth.pricePerItem << "\n";
        }

        float originalTotal = calculateTotal(clothes);
        float discount = getDiscountRate(student.subscription);
        float discountAmount = originalTotal * discount;
        float finalTotal = originalTotal - discountAmount;

        cout << "----------------------------------------------\n";
        cout << left << setw(25) << "Total (before discount): " << "₹" << fixed << setprecision(2) << originalTotal << "\n";
        cout << left << setw(25) << ("Discount (" + to_string(int(discount * 100)) + "%):") << "- ₹" << fixed << setprecision(2) << discountAmount << "\n";
        cout << left << setw(25) << "Final Price: " << "₹" << fixed << setprecision(2) << finalTotal << "\n";
        cout << "==============================================\n";
    }

    virtual void showStatus() const {
        cout << "\n🧺 Laundry Status Tracker\n";
        cout << "----------------------------------------------\n";
        cout << left << setw(20) << "Request ID" << ": " << requestId << "\n";
        cout << left << setw(20) << "Current Status" << ": " << getStatusName(status) << "\n";
        cout << left << setw(20) << "Requested On" << ": " << ctime(&timestamp);
        cout << left << setw(20) << "Delivery Expected" << ": " << getExpectedDeliveryDate();
        cout << "----------------------------------------------\n";
    }

    string getExpectedDeliveryDate() const {
        time_t delivery = timestamp + 2 * 24 * 3600;
        return ctime(&delivery);
    }

    int getRequestId() const { return requestId; }
    OrderStatus getStatus() const { return status; }
};

class LaundrySystem {
    vector<LaundryRequest*> requests;
    int nextRequestId = 1;

public:
    void addRequest(Student student, vector<ClothItem> clothes) {
        LaundryRequest* request = new LaundryRequest(student, clothes, nextRequestId++);
        requests.push_back(request);
        cout << "\n✅ Request placed successfully! Your Request ID is: " << request->getRequestId() << "\n";
    }

    void showAllRequests() {
        cout << "\n📋 All Laundry Requests:\n";
        cout << "╔══════════════╦══════════════════════╗\n";
        cout << "║ Request ID   ║ Status               ║\n";
        cout << "╠══════════════╬══════════════════════╣\n";
        for (auto* req : requests) {
            cout << "║ " << setw(12) << left << req->getRequestId() << " ║ "
                 << setw(20) << left << getStatusName(req->getStatus()) << " ║\n";
        }
        cout << "╚══════════════╩══════════════════════╝\n";
    }

    void updateRequestStatus(int requestId, OrderStatus status) {
        for (auto* req : requests) {
            if (req->getRequestId() == requestId) {
                req->updateStatus(status);
                cout << "✅ Status updated to: " << getStatusName(status) << "\n";
                return;
            }
        }
        cout << "❌ Request ID not found.\n";
    }

    void printReceipt(int requestId) {
        for (auto* req : requests) {
            if (req->getRequestId() == requestId) {
                req->printReceipt();
                return;
            }
        }
        cout << "❌ Request ID not found.\n";
    }

    void trackStatus(int requestId) {
        for (auto* req : requests) {
            if (req->getRequestId() == requestId) {
                req->showStatus();
                return;
            }
        }
        cout << "❌ Request ID not found.\n";
    }

    ~LaundrySystem() {
        for (auto* req : requests)
            delete req;
    }
};

bool authenticateAdmin() {
    string username, password;
    cout << "\n🔒 Enter Admin Username: ";
    cin >> username;
    cout << "🔑 Enter Password: ";
    cin >> password;
    return (username == "admin" && password == "laundry123");
}

int main() {
    LaundrySystem system;
    int mainChoice, choice;
    map<string, SubscriptionPlan> planMap = {
        {"none", NONE}, {"basic", BASIC}, {"premium", PREMIUM}
    };

    do {
        cout << "\n=========== HOSTEL LAUNDRY SYSTEM ===========\n";
        cout << "1. User Panel\n2. Admin Panel\n3. Exit\n";
        cout << "Choose Mode: ";
        cin >> mainChoice;

        if (mainChoice == 1) {
            do {
                cout << "\n------------- USER PANEL -------------\n";
                cout << "1. Place Laundry Request\n2. Track Status\n3. Print Receipt\n4. Back\n";
                cout << "Enter your choice: ";
                cin >> choice;

                if (choice == 1) {
                    Student s;
                    cout << "Enter Room Number: ";
                    cin >> s.roomNumber; cin.ignore(); 
                    cout << "Enter Scholar ID: ";
                    cin >> s.scholarId; cin.ignore(); 
                    s = loadStudent(s.scholarId);
                    if (s.roomNumber == -1) {
                        string planInput;
                        cout << "New user! Please enter your details.\n";
                        cout << "Enter Name: "; getline(cin, s.name);
                        cout << "Enter Room Number: ";
                        cin >> s.roomNumber; cin.ignore(); 
                        cout << "Enter Scholar ID: ";
                        cin >> s.scholarId; cin.ignore(); 
                        cout << "Enter Hostel Number: ";
                        getline(cin, s.hostelNumber);
                        cout << "Enter Subscription Plan (none/basic/premium): ";
                        cin >> planInput; cin.ignore(); 
                        s.subscription = planMap[planInput];
                        saveStudent(s);
                        cout << "✅ Registration successful!\n";
                    } else {
                        cout << "✅ Welcome back, " << s.name << "!\n";
                    }

                    cout << "\n🧺 Available Cloth Types:\n";
                    cout << "╔══════════════╦════════════════╗\n";
                    cout << "║ Cloth Type   ║ Price per Item ║\n";
                    cout << "╠══════════════╬════════════════╣\n";
                    cout << "║ Shirt        ║ ₹10            ║\n";
                    cout << "║ Pant         ║ ₹15            ║\n";
                    cout << "║ Bedsheet     ║ ₹25            ║\n";
                    cout << "║ Other        ║ ₹20 (fixed)    ║\n";
                    cout << "╚══════════════╩════════════════╝\n";

                    int n;
                    cout << "How many clothing items? ";
                    cin >> n;
                    vector<ClothItem> clothes(n);
                    for (int i = 0; i < n; i++) {
                        cout << "\nEnter details for item " << i + 1 << ":\n";
                        cout << "Cloth Type (Shirt/Pant/Bedsheet/Other): ";
                        cin >> clothes[i].type;
                        cout << "Quantity: ";
                        cin >> clothes[i].quantity;

                        if (clothes[i].type == "Shirt") clothes[i].pricePerItem = 10;
                        else if (clothes[i].type == "Pant") clothes[i].pricePerItem = 15;
                        else if (clothes[i].type == "Bedsheet") clothes[i].pricePerItem = 25;
                        else clothes[i].pricePerItem = 20;
                    }

                    system.addRequest(s, clothes);
                } else if (choice == 2) {
                    int id;
                    cout << "Enter Request ID: "; cin >> id;
                    system.trackStatus(id);
                } else if (choice == 3) {
                    int id;
                    cout << "Enter Request ID: "; cin >> id;
                    system.printReceipt(id);
                }
            } while (choice != 4);

        } else if (mainChoice == 2) {
            if (!authenticateAdmin()) {
                cout << "❌ Authentication Failed. Returning to main menu.\n";
                continue;
            }
            do {
                cout << "\n------------- ADMIN PANEL -------------\n";
                cout << "1. Show All Requests\n2. Update Status\n3. Back\n";
                cout << "Enter your choice: ";
                cin >> choice;

                if (choice == 1) {
                    system.showAllRequests();
                } else if (choice == 2) {
                    int id, st;
                    cout << "Enter Request ID: "; cin >> id;
                    cout << "Status (0:Pending,1:Washing,2:Ironing,3:Ready,4:Delivered): ";
                    cin >> st;
                    system.updateRequestStatus(id, static_cast<OrderStatus>(st));
                }
            } while (choice != 3);
        }
    } while (mainChoice != 3);

    return 0;
}