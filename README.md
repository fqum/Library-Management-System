# Library Management System

A C++ console project built with Object-Oriented Programming (OOP). It manages books, magazines, library users, and book borrowing and returning.

## Features

- Add books and magazines.
- Register library users.
- Borrow and return books.
- View library items and registered users.
- Record successful operations in `logs/transactions.txt`.

Magazines can be added to the library catalogue, but they cannot be borrowed.

## Requirements

- GCC or another C++17-compatible compiler
- Make

## Build and run

```bash
make
make run
```

To remove the compiled program:

```bash
make clean
```

## Project structure

```text
.
├── include/       Header files (.h)
├── src/           Source files (.cpp)
├── logs/          Transaction log (created when the program runs)
├── Makefile
├── README.md
└── LibraryProject_File_Explanations.docx
```

## Notes

The catalogue, user registrations, and borrowing status are kept in memory while the program is running. They reset when the program closes. The transaction log is saved to a file and remains available after closing the program.

The project is a console-based coursework example. It does not use a database or user passwords.

