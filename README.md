# Bank Locker Allotment & Rent Tracker

## 📌 Project Overview
The Bank Locker Allotment & Rent Tracker is a menu-driven C++ application used to manage bank lockers and their annual rental payments.

The system allows users to allot lockers, release lockers, pay rent, view locker details, and check overdue rent. It uses file handling to store locker information and maintain transaction records.

## ✨ Features
- **Locker Allotment:** Allot lockers to customers.
- **Locker Categories:** Small, Medium, and Large lockers.
- **Fixed Annual Rent:** Different rental charges for each locker size.
- **Locker Surrender:** Release an occupied locker.
- **Rent Payment:** Update the rent payment period.
- **Overdue Rent:** Calculate and display pending rent.
- **File Handling:** Save and retrieve locker records using `lockers.txt`.
- **Exception Handling:** Handle attempts to allot an occupied locker.

## 💰 Annual Locker Rent

| Locker Size | Annual Rent |
|---|---:|
| Small (S) | ₹2,000 |
| Medium (M) | ₹3,500 |
| Large (L) | ₹6,000 |

## 🛠️ Concepts Used
This project demonstrates the following C++ concepts:

- Classes and Objects
- Encapsulation
- Constructors
- Array of Objects
- Constant Data Members
- Member Functions
- File Handling (`ifstream`, `ofstream`)
- File Append Mode (`ios::app`)
- Exception Handling (`try`, `throw`, `catch`)
- Conditional Statements and Loops

## 💻 Technologies Used
- **Language:** C++
- **Compiler:** GCC / MinGW
- **Header Files:** `iostream`, `fstream`, `cstring`

## ▶️ How to Run

### 1. Clone the Repository
```bash
git clone <repository-url>
```

### 2. Open the Project Folder
```bash
cd Bank-Locker-System
```

### 3. Compile the Program
```bash
g++ main.cpp -o locker
```

### 4. Run the Program

**Windows:**
```bash
locker.exe
```

**Linux / macOS:**
```bash
./locker
```

## 📋 Menu Options

| Option | Operation |
|---|---|
| 1 | Allot Locker |
| 2 | Release Locker (Surrender) |
| 3 | Pay Rent |
| 4 | Display All Lockers |
| 5 | List Overdue Rents |
| 0 | Exit |

## 📁 Project Structure

```text
Bank-Locker-System/
│
├── main.cpp
├── lockers.txt
└── README.md
```

- `main.cpp`: Contains the complete C++ source code.
- `lockers.txt`: Stores locker information and transaction records.

The data file is created automatically when the program saves information.

## 🚀 Future Improvements
- Add customer phone number details.
- Allow released lockers to be allotted again.
- Add input validation for locker size and rent payment.
- Add customer search functionality.
- Support more than 10 lockers.

## 👨‍💻 Author
**Mandeep Gupta**

B.Tech – Computer Science Engineering

## 📄 Purpose
This project is developed for academic purposes under the P155 Banking Applications assignment. It demonstrates the practical implementation of object-oriented programming, arrays of objects, constant members, file handling, and exception handling in C++.






                 +------------------+
                 |      START       |
                 +------------------+
                          |
                          v
              +------------------------+
              | Create LockerRoom       |
              | Object and Load File    |
              +------------------------+
                          |
                          v
              +------------------------+
              |     DISPLAY MENU       |
              +------------------------+
                          |
                          v
              +------------------------+
              |     Enter Choice       |
              +------------------------+
                          |
                          v
                 +----------------+
                 |  Choice?       |
                 +----------------+
                   /   |   |   \
                  /    |   |    \
                 v     v   v     v
              [ 1 ]  [ 2 ][ 3 ] [ 4 ]
                |      |    |     |
                v      v    v     v
           +--------+ +------+ +------+ +----------+
           | Allot  | |Release| | Pay  | | Display  |
           | Locker | |Locker | | Rent | | All      |
           +--------+ +------+ +------+ +----------+
                |       |       |          |
                v       v       v          |
          +----------+ +------+ +------+   |
          | Check    | |Check | |Check |   |
          | Capacity | |Locker| |Locker|   |
          +----------+ +------+ +------+   |
                |       |       |          |
                v       v       v          |
          +----------+ +------+ +------+   |
          | Enter    | |Release| |Enter |   |
          | Details  | |Locker | |Years |   |
          +----------+ +------+ +------+   |
                |       |       |          |
                v       v       v          |
          +----------+ +------+ +------+   |
          | Allot    | |Append| |Update|   |
          | Locker   | |File  | |Rent  |   |
          +----------+ +------+ +------+   |
                |       |       |          |
                +-------+-------+----------+
                          |
                          v
              +------------------------+
              |      SAVE DATA         |
              +------------------------+
                          |
                          v
              +------------------------+
              |     DISPLAY MENU       |
              +------------------------+
                          |
                          v
                 +----------------+
                 |  Choice = 5?   |
                 +----------------+
                          |
                          v
              +------------------------+
              |   CHECK OVERDUE RENT   |
              +------------------------+
                          |
                          v
              +------------------------+
              |   DISPLAY OVERDUE     |
              +------------------------+
                          |
                          v
                 +----------------+
                 |   Choice = 0?  |
                 +----------------+
                    |         |
                   No        Yes
                    |         |
                    v         v
               MAIN MENU  +----------+
                          |   END    |
                          +----------+
