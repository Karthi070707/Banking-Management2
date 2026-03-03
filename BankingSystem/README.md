# BankingSystem

A C++ based **Banking Management System** with CLI interface, supporting users, accounts, deposits, withdrawals, and loans. The project uses `.dat` files for data persistence and can be run locally or inside Docker.

---

## Features

- User registration and management  
- Account creation and management  
- Deposit and withdrawal operations  
- Loan application and tracking  
- Transaction history  
- Thread-safe operations using `std::mutex`  
- Data persisted in `.dat` files  

---

## Folder Structure


BankingSystem/
├── Dockerfile
├── docker-compose.yml
├── CMakeLists.txt
├── README.md
├── config/
├── data/ # .dat files will be stored here
├── docs/
├── include/ # headers
├── scripts/
├── src/ # C++ source code
└── tests/


---

## Running Locally (without Docker)

1. Build the project:

```bash
mkdir -p build
cd build
cmake ..
cmake --build .

Run the application:

./BankingSystem
Docker Setup

Make sure your docker-compose.yml has this volume mount to persist data:

services:
  app:
    build: .
    container_name: bankingsystem
    stdin_open: true
    tty: true
    volumes:
      - ./data:/app/data

Build and start the container:

docker-compose up --build

The CLI interface will appear:

--- BankingSystem CLI ---
1) Register user
2) Create account for user
3) Deposit
4) Withdraw
5) View user
6) View account
7) List accounts
8) List users
9) Apply loan
10) List loans
11) Exit

Data is persisted in the host folder ./data/:

users.dat

accounts.dat

transactions.dat

loans.dat