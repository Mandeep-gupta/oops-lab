# Bank Locker Allotment & Rent Tracker

## 📌 Project Overview
The Bank Locker Allotment & Rent Tracker is a menu-driven C++ application designed to manage bank lockers and their rental payments.

It allows bank staff to allot lockers to customers, release lockers, manage rent payments, and view locker details. The system also uses file handling to save and retrieve records.

## ✨ Features
- **Locker Allotment:** Allot lockers to customers in Small, Medium, and Large sizes.
- **Rent Management:** Manage annual locker rent payments.
- **Locker Release:** Release an occupied locker.
- **Display Records:** View all locker details and payment status.
- **File Handling:** Save and load locker records using `lockers.txt`.
- **Dynamic Memory Allocation:** Automatically increases array capacity when required.
- **Input Validation:** Prevents releasing or paying rent for invalid or empty lockers.

## 💰 Annual Locker Rent

| Locker Size | Annual Rent |
|---|---:|
| Small (S) | ₹2,000 |
| Medium (M) | ₹3,500 |
| Large (L) | ₹6,000 |

## 🛠️ Concepts Used
This project demonstrates important C++ concepts:

- Classes and Objects
- Encapsulation
- Constructors and Destructors
- Static Data Members and Functions
- Operator Overloading
- Dynamic Memory Allocation (`new` and `delete`)
- File Handling (`ifstream` and `ofstream`)
- Arrays of Objects
- Member Functions

## 💻 Technologies Used
- Programming Language: C++
- Compiler: GCC / MinGW
- Header Files: `iostream`, `cstring`, `fstream`

## ▶️ How to Run

**1. Clone the repository**
```bash
git clone <repository-url>
```

**2. Open the project folder**
```bash
cd bank-locker-system
```

**3. Compile the program**
```bash
g++ main.cpp -o locker
```

**4. Run the program**

Windows:
```bash
locker.exe
```

Linux / macOS:
```bash
./locker
```

## 📋 Menu Options

| Option | Operation |
|---|---|
| 1 | Allot Locker |
| 2 | Release Locker |
| 3 | Pay Rent |
| 4 | Display All Lockers |
| 5 | Save Data |
| 0 | Exit |

## 📁 Project Structure
```text
Bank-Locker-System/
│
├── main.cpp
├── lockers.txt
└── README.md
```

`lockers.txt` is generated when the program saves data.

## 🚀 Future Improvements
- Add customer search functionality.
- Add overdue rent detection.
- Add exception handling for occupied lockers.
- Add automatic rent calculation based on the current year.
- Improve input validation.

## 👨‍💻 Author
**Mandeep Gupta**

B.Tech – Computer Science Engineering

## 📄 License
This project is created for educational and academic purposes.
