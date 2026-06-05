#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

class Book {
    int bookID;
    char title[50];
    char author[50];
    bool issued;

public:
    void addBook() {
        cout << "\nEnter Book ID: ";
        cin >> bookID;
        cin.ignore();
        cout << "Enter Title: ";
        cin.getline(title, 50);
        cout << "Enter Author: ";
        cin.getline(author, 50);
        issued = false;
    }

    void display() const {
        cout << "\nID: " << bookID;
        cout << "\nTitle: " << title;
        cout << "\nAuthor: " << author;
        cout << "\nStatus: " << (issued ? "Issued" : "Available") << endl;
    }

    int getID() const {
        return bookID;
    }

    bool isIssued() const {
        return issued;
    }

    void issueBook() {
        issued = true;
    }

    void returnBook() {
        issued = false;
    }

    bool matchTitle(const char* t) {
        return strcmp(title, t) == 0;
    }

    bool matchAuthor(const char* a) {
        return strcmp(author, a) == 0;
    }
};

// ================= FILE OPERATIONS =================

void addNewBook() {
    Book b;
    ofstream file("library.dat", ios::binary | ios::app);

    b.addBook();
    file.write((char*)&b, sizeof(b));

    file.close();
    cout << "Book added successfully.\n";
}

void displayAll() {
    Book b;
    ifstream file("library.dat", ios::binary);

    cout << "\n--- Library Records ---\n";

    while (file.read((char*)&b, sizeof(b))) {
        b.display();
    }

    file.close();
}

void issueBook() {
    int id;
    Book b;
    bool found = false;

    cout << "Enter Book ID to issue: ";
    cin >> id;

    fstream file("library.dat", ios::binary | ios::in | ios::out);

    while (file.read((char*)&b, sizeof(b))) {
        if (b.getID() == id) {
            if (!b.isIssued()) {
                b.issueBook();

                int pos = -sizeof(b);
                file.seekp(pos, ios::cur);
                file.write((char*)&b, sizeof(b));

                cout << "Book issued successfully.\n";
            } else {
                cout << "Book is already issued.\n";
            }
            found = true;
            break;
        }
    }

    file.close();

    if (!found)
        cout << "Book not found.\n";
}

void returnBook() {
    int id;
    Book b;
    bool found = false;

    cout << "Enter Book ID to return: ";
    cin >> id;

    fstream file("library.dat", ios::binary | ios::in | ios::out);

    while (file.read((char*)&b, sizeof(b))) {
        if (b.getID() == id) {
            if (b.isIssued()) {
                b.returnBook();

                int pos = -sizeof(b);
                file.seekp(pos, ios::cur);
                file.write((char*)&b, sizeof(b));

                cout << "Book returned successfully.\n";
            } else {
                cout << "Book was not issued.\n";
            }
            found = true;
            break;
        }
    }

    file.close();

    if (!found)
        cout << "Book not found.\n";
}

void searchByTitle() {
    char t[50];
    Book b;
    bool found = false;

    cout << "Enter title to search: ";
    cin.ignore();
    cin.getline(t, 50);

    ifstream file("library.dat", ios::binary);

    while (file.read((char*)&b, sizeof(b))) {
        if (b.matchTitle(t)) {
            b.display();
            found = true;
        }
    }

    file.close();

    if (!found)
        cout << "No book found with this title.\n";
}

void searchByAuthor() {
    char a[50];
    Book b;
    bool found = false;

    cout << "Enter author to search: ";
    cin.ignore();
    cin.getline(a, 50);

    ifstream file("library.dat", ios::binary);

    while (file.read((char*)&b, sizeof(b))) {
        if (b.matchAuthor(a)) {
            b.display();
            found = true;
        }
    }

    file.close();

    if (!found)
        cout << "No book found for this author.\n";
}

// ================= MENU =================

void menu() {
    int choice;

    do {
        cout << "\n====== Library Management System ======\n";
        cout << "1. Add Book\n";
        cout << "2. Display All Books\n";
        cout << "3. Issue Book\n";
        cout << "4. Return Book\n";
        cout << "5. Search by Title\n";
        cout << "6. Search by Author\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addNewBook(); break;
            case 2: displayAll(); break;
            case 3: issueBook(); break;
            case 4: returnBook(); break;
            case 5: searchByTitle(); break;
            case 6: searchByAuthor(); break;
            case 0: cout << "Exiting program.\n"; break;
            default: cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

// ================= MAIN =================

int main() {
    menu();
    return 0;
}