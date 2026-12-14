#include <iostream>
#include <cstring>   // For strcpy and strlen
#include <fstream>   // For file handling (Unit 5)
using namespace std;

// ==========================================
// CLASS 1: Locker (Unit 1, 2, 4)
// ==========================================
class Locker {
private:
    int lockerNo;
    int isAllotted;
    char customerName[50];
    char phone[15];
    char size;          // 'S', 'M', 'L'
    double annualRent;
    int paidTillYear;

public:
    // Default Constructor (Unit 2)
    Locker() {
        lockerNo = 0;
        isAllotted = 0;
        strcpy(customerName, "Empty");
        strcpy(phone, "-");
        size = '-';
        annualRent = 0;
        paidTillYear = 0;
    }

    // Member functions inside class (Unit 1)
    int getLockerNo() { return lockerNo; }
    int getAllotted() { return isAllotted; }
    char getSize() { return size; }
    
    void setLockerNo(int no) { lockerNo = no; }

    // Operator Overloading for assignment (Unit 4)
    // Required to copy objects when the array expands
    void operator=(Locker &obj) {
        lockerNo = obj.lockerNo;
        isAllotted = obj.isAllotted;
        strcpy(customerName, obj.customerName);
        strcpy(phone, obj.phone);
        size = obj.size;
        annualRent = obj.annualRent;
        paidTillYear = obj.paidTillYear;
    }

    // Function to allot locker
    void allotLocker(char name[], char ph[], char sz, int year) {
        strcpy(customerName, name);
        strcpy(phone, ph);
        size = sz;
        isAllotted = 1;
        
        if (size == 'S') annualRent = 2000;
        else if (size == 'M') annualRent = 3500;
        else annualRent = 6000;
        
        paidTillYear = year - 1; // Rent pending for current year
    }

    void releaseLocker() {
        isAllotted = 0;
        strcpy(customerName, "Empty");
        strcpy(phone, "-");
        size = '-';
        annualRent = 0;
        paidTillYear = 0;
    }

    void payRent(int years, int currentYear) {
        paidTillYear += years;
        cout << "Rent paid successfully. Paid till year: " << paidTillYear << "\n";
    }

    void display() {
        if (isAllotted == 0) {
            cout << lockerNo << "\tEmpty\n";
        } else {
            cout << lockerNo << "\t" << customerName << "\t" << phone 
                 << "\t" << size << "\tRs." << annualRent 
                 << "\tPaid till: " << paidTillYear << "\n";
        }
    }
    
    // For file handling
    void saveToFile(ofstream &fout) {
        fout << lockerNo << " " << isAllotted << " " << customerName << " " 
             << phone << " " << size << " " << annualRent << " " << paidTillYear << "\n";
    }
    
    void loadFromFile(ifstream &fin) {
        fin >> lockerNo >> isAllotted >> customerName >> phone >> size >> annualRent >> paidTillYear;
    }
};

// ==========================================
// CLASS 2: BankManager (Unit 1, 2, 4)
// ==========================================
class BankManager {
private:
    Locker* arr;        // Dynamic array of objects (Unit 2)
    int capacity;
    int count;
    static int currentYear; // Static data member (Unit 4)

    // Function to increase array size dynamically
    void expandArray() {
        int newCap = capacity * 2;
        Locker* newArr = new Locker[newCap]; // new operator (Unit 2)

        for (int i = 0; i < count; i++) {
            newArr[i] = arr[i]; // Uses overloaded = operator
        }

        delete[] arr; // delete operator (Unit 2)
        arr = newArr;
        capacity = newCap;
        cout << "[System] Memory expanded to " << capacity << " lockers.\n";
    }

public:
    // Static member function (Unit 4)
    static void setYear(int y) { currentYear = y; }
    static int getYear() { return currentYear; }

    // Constructor (Unit 2)
    BankManager(int cap) {
        capacity = cap;
        count = 0;
        arr = new Locker[capacity]; // Dynamic allocation
    }

    // Destructor (Unit 2)
    ~BankManager() {
        delete[] arr;
        cout << "\nDestructor called: Dynamic memory cleared.\n";
    }

    void allotNewLocker() {
        if (count == capacity) {
            expandArray();
        }

        char name[50], phone[15], size;
        cout << "Enter Name: "; cin >> name;
        cout << "Enter Phone: "; cin >> phone;
        cout << "Enter Size (S/M/L): "; cin >> size;

        arr[count].setLockerNo(count + 1);
        arr[count].allotLocker(name, phone, size, currentYear);
        count++;
        cout << "Locker Allotted!\n";
    }

    void releaseLocker() {
        int no;
        cout << "Enter Locker No to release: "; cin >> no;
        if (no > 0 && no <= count && arr[no-1].getAllotted() == 1) {
            arr[no-1].releaseLocker();
            cout << "Locker released.\n";
        } else {
            cout << "Invalid or empty locker.\n";
        }
    }

    void payRent() {
        int no, yrs;
        cout << "Enter Locker No: "; cin >> no;
        if (no > 0 && no <= count && arr[no-1].getAllotted() == 1) {
            cout << "Enter years to pay: "; cin >> yrs;
            arr[no-1].payRent(yrs, currentYear);
        } else {
            cout << "Invalid locker.\n";
        }
    }

    void displayAll() {
        cout << "\nNo.\tName\tPhone\tSize\tRent\tStatus\n";
        cout << "----------------------------------------------------\n";
        for (int i = 0; i < count; i++) {
            arr[i].display();
        }
    }

    // File Handling (Unit 5)
    void saveToFile() {
        ofstream fout("lockers.txt");
        fout << count << "\n";
        for (int i = 0; i < count; i++) {
            arr[i].saveToFile(fout);
        }
        fout.close();
        cout << "Data saved to lockers.txt\n";
    }

    void loadFromFile() {
        ifstream fin("lockers.txt");
        if (!fin) {
            cout << "No previous data found.\n";
            return;
        }
        fin >> count;
        delete[] arr;
        capacity = count + 5; // Extra space
        arr = new Locker[capacity];
        
        for (int i = 0; i < count; i++) {
            arr[i].loadFromFile(fin);
        }
        fin.close();
        cout << "Data loaded from lockers.txt\n";
    }
};

// Initialize static member
int BankManager::currentYear = 2024; 

// ==========================================
// MAIN FUNCTION
// ==========================================
int main() {
    BankManager bank(2); // Start with a small capacity of 2 to test dynamic memory
    bank.loadFromFile();

    int choice;
    do {
        cout << "\n--- BANK LOCKER SYSTEM ---\n";
        cout << "1. Allot Locker\n";
        cout << "2. Release Locker\n";
        cout << "3. Pay Rent\n";
        cout << "4. Display All\n";
        cout << "5. Save Data\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) bank.allotNewLocker();
        else if (choice == 2) bank.releaseLocker();
        else if (choice == 3) bank.payRent();
        else if (choice == 4) bank.displayAll();
        else if (choice == 5) bank.saveToFile();
        else if (choice == 0) cout << "Exiting...\n";
        else cout << "Invalid choice!\n";

    } while (choice != 0);

    return 0;
}
