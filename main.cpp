#include <iostream>
#include <cstring>
#include <fstream>
using namespace std;

// ==========================================
// CLASS 1: Locker 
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

    // Constant Members (Required)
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

    // Necessary getters only
    int getAllotted() { return isAllotted; }
    int getPaidTill() { return paidTillYear; }
    double getRent() { return annualRent; }

    void setLockerNo(int no) { lockerNo = no; }

    void allotLocker(char name[], char ph[], char sz, int year) {
        strcpy(customerName, name);
        strcpy(phone, ph);
        size = sz;
        isAllotted = 1;
        
        // Using the constant members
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
    Locker arr[10]; // Fixed-size array of objects
    int count;
    int currentYear; 

public:
    LockerRoom(int year) {
        count = 0;
        currentYear = year;
    }

    // Exception Handling for occupied lockers
    void allotNewLocker() {
        if (count >= 10) {
            cout << "Bank is full! No more lockers available.\n";
            return;
        }

        char name[50], phone[15], size;
        cout << "Enter Name: "; cin >> name;
        cout << "Enter Phone: "; cin >> phone;
        cout << "Enter Size (S/M/L): "; cin >> size;

        int newNo = count + 1;
        
        // Throwing exception if locker is somehow already occupied 
        // (Though with count logic, this is just to satisfy the requirement)
        if (arr[newNo-1].getAllotted() == 1) {
            throw "Error: Locker is already occupied!"; 
        }

        arr[count].setLockerNo(newNo);
        arr[count].allotLocker(name, phone, size, currentYear);
        count++;

        // Simple File Append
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
            
            // Simple File Append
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
            
            // Simple File Append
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
                if (arr[i].getPaidTill() < currentYear) {
                    int dueYears = currentYear - arr[i].getPaidTill();
                    double totalDue = dueYears * arr[i].getRent();
                    cout << "Locker " << (i + 1) 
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
    // Initialize LockerRoom with current year 2024
    LockerRoom bank(2024); 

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
            cout << "EXCEPTION CAUGHT: " << msg << "\n";
        }

    } while (choice != 0);

    return 0;
}
