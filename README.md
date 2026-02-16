# 🚆 MY IRCTC TICKET BOOKING SYSTEM

> Console-Based Railway Reservation Application  
> Developed using C (GCC) on Linux Platform  

---

## 📌 Project Overview

**MY IRCTC TICKET BOOKING SYSTEM** is a console-based railway reservation application developed in C language using modular programming principles.

This system simulates basic functionalities of the IRCTC ticket booking platform in a terminal-based environment.

The application supports user authentication, ticket booking, cancellation, waiting list management, and train administration.

---

## ✨ Features

- 📝 User Registration (Sign Up)
- 🔐 Secure Login (Sign In)
- 🎫 Train Ticket Reservation
- ❌ Ticket Cancellation
- 📋 View Booking Details
- ⏳ Waiting List Management
- 🛠 Admin Train Management (Add / Remove / View Trains)
- 💾 File-Based Persistent Data Storage
- 🖥 ASCII Styled Professional Console UI

---

## 🛠 Technologies Used

| Component              | Technology |
|------------------------|------------|
| Programming Language   | C          |
| Compiler               | GCC        |
| Platform               | Linux / Unix |
| Build System           | Makefile   |

### Core Programming Concepts

- Structures (`struct`)
- Linked Lists
- File Handling (`fread`, `fwrite`)
- Modular Programming (.c + .h files)
- Switch-Case Control Flow
- Menu-Driven Application Design

---
## 📂 Project Structure
```

MY-IRCTC/
|
├── myirctc.c
├── signup.c
├── signin.c
├── addtrain_info.c
├── addtrain.c
├── remove_train.c
├── print_trains.c
├── train_file.c
├── reserve_ticket.c
├── cancel_ticket.c
├── booking_details.c
│
├── struct.h
├── login.h
├── train.h
├── booking.h
│
├── Makefile
├── booking_list.txt
├── usr_logins.txt
├── waiting_list.txt
├── train_list.txt
└── .github/
    └── workflows/
        └── main.yml

```
---

## 💾 Data Files Used

| File Name           | Purpose |
|---------------------|----------|
| `usr_logins.txt`    | Stores user credentials |
| `train_list.txt`    | Stores train details |
| `booking_list.txt`  | Stores confirmed bookings |
| `waiting_list.txt`  | Stores waiting list bookings |

All data is stored locally in text files.

---

### ⚙️ How to Compile

Using Makefile:

```bash
make
```

### ▶️ How to Run
```bash
./a.out

```
---

## 🔑 Password Requirements

During user registration, the password must satisfy the following conditions:

- Minimum 8 characters
- At least one uppercase letter (A–Z)
- At least one lowercase letter (a–z)
- At least one digit (0–9)
- At least one special character (e.g., @, #, $, %, etc.)

If the password does not meet these criteria, the system will prompt the user to re-enter a valid password.

---

## 🛡 Admin Access

The system supports role-based access control.

Admin login provides additional privileges, including:

-  Add new trains  
-  Remove existing trains  
-  View complete train list  

Admin credentials are validated during login.  
Upon successful authentication, the admin is redirected to the Train Management Menu.

---


## 🎯 Learning Outcomes

This project helps in understanding and applying the following concepts:

- Modular C Programming
- File-Based Data Persistence
- Linked List Manipulation
- Real-World System Simulation
- Menu-Driven Console Application Design
- Memory Management using Dynamic Allocation

Through this project, practical knowledge of struct-based design and multi-file architecture is strengthened.

---

## 🚀 Future Enhancements

The system can be further improved by implementing:

- GUI Version (Using GTK / Qt / Web Interface)
- Database Integration (MySQL / PostgreSQL)
- Password Encryption & Hashing
- Online Payment Simulation
- Real-Time Seat Map Visualization
- User Profile Management System
- Multi-User Concurrency Handling
- Ticket PDF Generation

---

## 👨‍💻 Author Details

**Name:** Palthyavath Shailesh  
**Role:** Embedded Systems Trainee | ECE Graduate  
  

---

## 📌 Notes

- This is a console-based academic project.
- Designed for learning and demonstration purposes.
- No encryption or external database is implemented.
- Data is stored locally in text files.
- Best suited for Linux-based systems.

---

## ⭐ Thank You

Thank you for exploring the **MY IRCTC TICKET BOOKING SYSTEM** project.



