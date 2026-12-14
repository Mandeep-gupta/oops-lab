#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

class Locker {
private:
    int lockerNo;
    char customerName[50];
    char size;
    double annualRent;
    int paidTillYear;
    int isAllotted;

    const double RENT_SMALL;
    const double RENT_MEDIUM;
    const double RENT_LARGE;

public:
    Locker() : RENT_SMALL(2000), RENT_MEDIUM(3500), RENT_LARGE(6000) {
        lockerNo = 0;
        isAllotted = 0;
        strcpy(customerName, "Empty");
        size = '-';
        annualRent = 0;
        paidTillYear = 0;
    }

    int getAllotted() { return isAllotted; }
    int getPaidTill() { return paidTillYear; }
    double getRent() { return annualRent; }
    int getLockerNo() { return lockerNo; }

    void allot(int no, char name[], char sz, int year) {
        lockerNo = no;
        strcpy(customerName, name);
        size = sz;
        isAllotted = 1;
        
        if (size == 'S') annualRent = RENT_SMALL;
        else if (size == 'M') annualRent = RENT_MEDIUM;
        else annualRent = RENT_LARGE;
        
        paidTillYear = year - 1; 
    }

    void release() {
        isAllotted = 0;
        strcpy(customerName, "Empty");
        size = '-';
        annualRent = 0;
        paidTillYear = 0;
    }

    void payRent(int yrs) {
        paidTillYear += yrs;
    }

    void display() {
        if (isAllotted == 0)
            cout << lockerNo << "\tEmpty\n";
        else
            cout << lockerNo << "\t" << customerName << "\t" << size 
                 << "\tRs." << annualRent << "\tPaid till: " << paidTillYear << "\n";
    }

    void saveToFile(ofstream &fout) {
        fout << lockerNo << " " << isAllotted << " " << customerName << " " 
             << size << " " << annualRent << " " << paidTillYear << "\n";
    }

    void loadFromFile(ifstream &fin) {
        fin >> lockerNo >> isAllotted >> customerName >> size >> annualRent >> paidTillYear;
    }
};

class LockerRoom {
private:
    Locker arr[10];
    int count;
    int currentYear;

public:
    LockerRoom() {
        count = 0;
        currentYear = 2024;
        loadAllFromFile();
    }

    void allotLocker() {
        if (count >= 10) { cout << "Bank is full!\n"; return; }

        char name[50], size;
        cout << "Enter Name: "; cin >> name;
        cout << "Enter Size (S/M/L): "; cin >> size;

        int newNo = count + 1;

        if (arr[newNo-1].getAllotted() == 1) {
            throw "Locker is already occupied!";
        }

        arr[count].allot(newNo, name, size, currentYear);
        count++;

        ofstream fout("lockers.txt", ios::app);
        fout << "Allotted Locker " << newNo << " to " << name << "\n";
        fout.close();

        saveAllToFile();
        cout << "Allotted Successfully!\n";
    }

    void releaseLocker() {
        int no;
        cout << "Enter Locker No: "; cin >> no;
        if (no > 0 && no <= count && arr[no-1].getAllotted() == 1) {
            arr[no-1].release();
            
            ofstream fout("lockers.txt", ios::app);
            fout << "Released Locker " << no << "\n";
            fout.close();
            
            saveAllToFile();
            cout << "Released successfully.\n";
        } else {
            cout << "Invalid locker.\n";
        }
    }

    void payRent() {
        int no, yrs;
        cout << "Enter Locker No: "; cin >> no;
        if (no > 0 && no <= count && arr[no-1].getAllotted() == 1) {
            cout << "Enter years to pay: "; cin >> yrs;
            arr[no-1].payRent(yrs);
            
            ofstream fout("lockers.txt", ios::app);
            fout << "Paid rent for Locker " << no << " for " << yrs << " years\n";
            fout.close();
            
            saveAllToFile();
            cout << "Rent paid.\n";
        } else {
            cout << "Invalid locker.\n";
        }
    }

    void showOverdue() {
        cout << "\n--- OVERDUE RENTS ---\n";
        for (int i = 0; i < count; i++) {
            if (arr[i].getAllotted() == 1 && arr[i].getPaidTill() < currentYear) {
                int dueYears = currentYear - arr[i].getPaidTill();
                cout << "Locker " << arr[i].getLockerNo() 
                     << " | Due: Rs." << (dueYears * arr[i].getRent()) << "\n";
            }
        }
    }

    void showAll() {
        cout << "\nNo\tName\tSize\tRent\tStatus\n";
        cout << "--------------------------------------\n";
        for (int i = 0; i < count; i++) {
            arr[i].display();
        }
    }

    void saveAllToFile() {
        ofstream fout("lockers.txt");
        fout << count << "\n";
        for (int i = 0; i < count; i++) {
            arr[i].saveToFile(fout);
        }
        fout.close();
    }

    void loadAllFromFile() {
        ifstream fin("lockers.txt");
        if (!fin) return;
        
        fin >> count;
        for (int i = 0; i < count; i++) {
            arr[i].loadFromFile(fin);
        }
        fin.close();
    }
};

int main() {
    LockerRoom bank;
    int choice;

    do { cout << "\n--------------------------";
        cout << "\n   BANK LOCKER SYSTEM   \n";
      cout << "--------------------------\n\n";
        cout << "1. Allot Locker\n";
        cout << "2. Release Locker (Surrender)\n";
        cout << "3. Pay Rent\n";
        cout << "4. Display All\n";
        cout << "5. List Overdue Rents\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;


        try {
            if (choice == 1) bank.allotLocker();
            else if (choice == 2) bank.releaseLocker();
            else if (choice == 3) bank.payRent();
            else if (choice == 4) bank.showAll();
            else if (choice == 5) bank.showOverdue();
        } 
        catch (const char* msg) {
            cout << "EXCEPTION: " << msg << "\n";
        }

    } while (choice != 0);

    return 0;
}
