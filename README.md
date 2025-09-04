# 📒 Address Book in C

![C](https://img.shields.io/badge/Language-C-blue.svg)  
![Status](https://img.shields.io/badge/Status-Completed-brightgreen.svg)  
![Platform](https://img.shields.io/badge/Platform-Linux%20%7C%20Windows-lightgrey.svg)

## 🚀 Overview
The **Address Book** is a menu-driven C application that helps manage contacts (Name, Phone Number, Email).  
It demonstrates **file handling, modular programming, and structured design** in C while storing data persistently in a CSV file.

---

## ✨ Features
- ➕ Add new contacts  
- 🔍 Search by name or phone number  
- ✏️ Edit existing contact details  
- ❌ Delete contacts  
- 📜 Display all saved contacts  
- ✅ Input validation (phone, email)  
- 💾 Persistent storage in `contacts.csv`

---

## 📂 Project Structure
```bash
AddressBook/
├── main.c            # Entry point with menu
├── contact.c / .h    # Contact structure & validation
├── file.c / .h       # File I/O for CSV
├── populate.c / .h   # Populate & manage data
├── contacts.csv      # Persistent contact storage
└── a.out             # Compiled output (Linux)
```

---

## ⚙️ Build & Run

### On Linux / WSL
```bash
gcc main.c contact.c file.c populate.c -o addressbook
./addressbook
```

### On Windows (MinGW / VS Code)
```bash
gcc main.c contact.c file.c populate.c -o addressbook.exe
addressbook.exe
```

---

## 🖥️ Sample Run
```
===== Address Book =====
1. Add Contact
2. Search Contact
3. Edit Contact
4. Delete Contact
5. List Contacts
6. Exit
Enter your choice:
```

**Sample `contacts.csv` after adding entries:**
```csv
Name,Phone,Email
Alice,9876543210,alice@example.com
Bob,9123456780,bob@example.com
```

---

## 🛠️ Concepts Demonstrated
- Modular C programming (`.h` + `.c`)  
- File handling (CSV read/write)  
- String manipulation & validation  
- Error handling for invalid input  

---  
