# Library Management System (C++)

# Developed as part of Virtual Internship Project (Thrinex)

## Description

This project is a console-based Library Management System developed using C++. It manages books, members, and borrowing records efficiently using object-oriented programming and file handling. The system allows users to add books, issue and return them, and search for books by title or author.

## Features

* Add new books to the library
* Store book details such as title, author, and ID
* Issue books to members
* Return issued books
* Search books by title or author
* Persistent storage using file handling

## Technologies Used

* C++ Programming Language
* Object-Oriented Programming (OOP)
* File Handling

## File Structure

* `library.dat` → Stores book records
* `main.cpp` → Main source code file

## How to Run

1. Compile the program:

   ```
   g++ main.cpp -o library
   ```
2. Run the executable:

   ```
   ./library
   ```

## Functional Overview

* Books are stored as objects in a file
* Issue and return operations update the book status
* Search functionality allows quick lookup by title or author
* File handling ensures data is saved permanently

## Author

Kamlesh

## Note

This project is developed for academic and virtual internship purposes. It demonstrates the use of object-oriented programming and file handling concepts in C++ for real-world applications.
