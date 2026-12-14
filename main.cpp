#include <iostream>
#include <cstring>
#include <fstream>
using namespace std;

// ==========================================
// CLASS 1: Locker (Array of Objects)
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

    // Constant Members (As requested in syllabus Unit 4)
    const double RENT_SMALL;
    const double RENT_MEDIUM;
    const double RENT_LARGE;

public:
    // Constructor initializing constant members
    Locker() : RENT_SMALL(2000.0), RENT_MEDIUM(3500.0), RENT_LARGE(6000.0) {
        lockerNo = 0;
        isAllotted = 0;
        strcpy(customerName, "Empty");
        strcpy(phone, "-");
        size = '-';
        annualRent = 0;
        paidTillYear = 0;
    }

    // Getters
    int getLockerNo() { return lockerNo; }
    int getAllotted() { return isAllotted; }
    int getPaidTill() { return paidTillYear; }
    double getRent() { return annualRent; }
    char getSize() { return size; }

    void setLockerNo(int no) { lockerNo = no; }

    // Operator Overloading for safe copying during dynamic memory expansion
    void operator=(Locker &obj) {
        lockerNo = obj.lockerNo;
        isAllotted = obj.isAllotted;
        strcpy(customerName, obj.customerName);
        strcpy(phone, obj.phone);
        size = obj.size;
        annualRent = obj.annualRent;
        paidTillYear = obj.paidTillYear;
    }

    void allotLocker(char name[], char ph[], char sz, int year) {
        strcpy(customerName, name);
        strcpy(phone, ph);
        size = sz;
        isAllotted = 1;
        
        // Using the constant members for rent calculation
        if (size == 'S') annualRent = RENT_SMALL;
        else if (size == 'M') annualRent = RENT_MEDIUM;
        else if (size == 'L') annualRent = RENT_LARGE;
        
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

    void payRent(int years) {
        paidTillYear += years;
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
};

// ==========================================
// CLASS 2: LockerRoom (Bank Manager)
// ==========================================
class LockerRoom {
private:
    Locker* arr;        // Dynamic array of objects
    int capacity;
    int count;
    int currentYear; 

    void expandArray() {
        int newCap = capacity * 2;
        Locker* newArr = new Locker[newCap]; 

        for (int i = 0; i < count; i++) {
            newArr[i] = arr[i]; // Uses overloaded = operator
        }

        delete[] arr; 
        arr = newArr;
        capacity = newCap;
        cout << "[System] Memory expanded to " << capacity << " lockers.\n";
    }

public:
    LockerRoom(int cap, int year) {
        capacity = cap;
        count = 0;
        currentYear = year;
        arr = new Locker[capacity]; 
    }

    ~LockerRoom() {
        delete[] arr;
        cout << "\nDestructor called: Dynamic memory cleared.\n";
    }

    // Exception Handling for occupied lockers
    void allotNewLocker() {
        if (count == capacity) {
            expandArray();
        }

        char name[50], phone[15], size;
        cout << "Enter Name: "; cin >> name;
        cout << "Enter Phone: "; cin >> phone;
        cout << "Enter Size (S/M/L): "; cin >> size;

        // Simulating trying to allot an existing locker (e.g. if locker 1 is requested)
        // For this logic, we just append to the end.
        int newNo = count + 1;
        if (arr[newNo-1].getAllotted() == 1) {
            throw "Error: Locker is already occupied!"; // Throwing exception
        }

        arr[count].setLockerNo(newNo);
        arr[count].allotLocker(name, phone, size, currentYear);
        count++;

        // File Append (Allotment)
        ofstream fout("lockers.txt", ios::app);
        fout << "ALLOTMENT: Locker " << newNo << " to " << name << " (Size " << size << ")\n";
        fout.close();

        cout << "Locker Allotted Successfully!\n";
    }

    void releaseLocker() {
        int no;
        cout << "Enter Locker No to release: "; cin >> no;
        if (no > 0 && no <= count && arr[no-1].getAllotted() == 1) {
            arr[no-1].releaseLocker();
            
            // File Append (Surrender)
            ofstream fout("lockers.txt", ios::app);
            fout << "SURRENDER: Locker " << no << " released.\n";
            fout.close();
            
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
            arr[no-1].payRent(yrs);
            
            // File Append (Rent Payment)
            ofstream fout("lockers.txt", ios::app);
            fout << "RENT PAYMENT: Locker " << no << " paid for " << yrs << " years.\n";
            fout.close();
            
            cout << "Rent paid successfully.\n";
        } else {
            cout << "Invalid locker.\n";
        }
    }

    void displayOverdue() {
        cout << "\n--- OVERDUE RENTS (As of Year " << currentYear << ") ---\n";
        bool found = false;
        for (int i = 0; i < count; i++) {
            if (arr[i].getAllotted() == 1) {
                // If paidTillYear is less than current year, it's overdue
                if (arr[i].getPaidTill() < currentYear) {
                    int dueYears = currentYear - arr[i].getPaidTill();
                    double totalDue = dueYears * arr[i].getRent();
                    cout << "Locker " << arr[i].getLockerNo() 
                         << " | Due: Rs." << totalDue 
                         << " (" << dueYears << " years)\n";
                    found = true;
                }
            }
        }
        if (!found) cout << "No overdue rents.\n";
    }

    void displayAll() {
        cout << "\nNo.\tName\tPhone\tSize\tRent\tStatus\n";
        cout << "----------------------------------------------------\n";
        for (int i = 0; i < count; i++) {
            arr[i].display();
        }
    }
};

// ==========================================
// MAIN FUNCTION
// ==========================================
int main() {
    // Initialize with capacity 2 and current year 2024
    LockerRoom bank(2, 2024); 

    int choice;
    do {
        cout << "\n--- BANK LOCKER SYSTEM ---\n";
        cout << "1. Allot Locker\n";
        cout << "2. Release Locker (Surrender)\n";
        cout << "3. Pay Rent\n";
        cout << "4. Display All\n";
        cout << "5. List Overdue Rents\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        // Exception handling block
        try {
            if (choice == 1) bank.allotNewLocker();
            else if (choice == 2) bank.releaseLocker();
            else if (choice == 3) bank.payRent();
            else if (choice == 4) bank.displayAll();
            else if (choice == 5) bank.displayOverdue();
            else if (choice == 0) cout << "Exiting...\n";
            else cout << "Invalid choice!\n";
        } 
        catch (const char* msg) {
            // Catching the exception thrown from allotNewLocker
            cout << "EXCEPTION CAUGHT: " << msg << "\n";
        }

    } while (choice != 0);

    return 0;
}
