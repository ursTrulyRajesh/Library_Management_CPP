#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>

using namespace std;

// Class to represent a Book record
class Book {
private:
    int bookID;
    string title;
    string author;
    bool isIssued;

public:
    Book(int id, string t, string a) {
        bookID = id;
        title = t;
        author = a;
        isIssued = false;
    }

    int getBookID() const { return bookID; }
    string getTitle() const { return title; }
    string getAuthor() const { return author; }
    bool getIssueStatus() const { return isIssued; }

    void issueBook() { isIssued = true; }
    void returnBook() { isIssued = false; }

    void displayBookRow() const {
        cout << left << setw(10) << bookID 
             << setw(25) << title 
             << setw(20) << author 
             << (isIssued ? "Issued" : "Available") << endl;
    }
};

// Library Management System Class
class LibrarySystem {
private:
    vector<Book> books;

public:
    // 1. Add a new book to the library stock
    void addBook() {
        int id;
        string title, author;

        cout << "\n=============================================" << endl;
        cout << "               ADD NEW BOOK RECORD           " << endl;
        cout << "=============================================" << endl;
        cout << "Enter Book ID: ";
        cin >> id;
        cin.ignore();

        for (const auto& b : books) {
            if (b.getBookID() == id) {
                cout << " Error: Book ID already exists!" << endl;
                return;
            }
        }

        cout << "Enter Book Title: ";
        getline(cin, title);
        cout << "Enter Author Name: ";
        getline(cin, author);

        books.push_back(Book(id, title, author));
        cout << " Book Added Successfully!" << endl;
    }

    // 2. Display all books available in the inventory
    void displayAllBooks() const {
        if (books.empty()) {
            cout << " No books available in the library inventory." << endl;
            return;
        }

        cout << "\n=============================================================" << endl;
        cout << "                      LIBRARY INVENTORY                      " << endl;
        cout << "=============================================================" << endl;
        cout << left << setw(10) << "Book ID" << setw(25) << "Title" << setw(20) << "Author" << "Status" << endl;
        cout << "-------------------------------------------------------------" << endl;
        for (const auto& b : books) {
            b.displayBookRow();
        }
        cout << "-------------------------------------------------------------" << endl;
    }

    // 3. Search functionality by Title or Author
    void searchBook() const {
        if (books.empty()) {
            cout << " Library inventory is empty." << endl;
            return;
        }

        int choice;
        cout << "\nSearch By:\n1. Title\n2. Author\nEnter choice: ";
        cin >> choice;
        cin.ignore();

        string query;
        cout << "Enter search keyword: ";
        getline(cin, query);

        // Convert query to lowercase for case-insensitive search
        transform(query.begin(), query.end(), query.begin(), ::tolower);

        bool found = false;
        cout << "\n-------------------------------------------------------------" << endl;
        cout << left << setw(10) << "Book ID" << setw(25) << "Title" << setw(20) << "Author" << "Status" << endl;
        cout << "-------------------------------------------------------------" << endl;

        for (const auto& b : books) {
            string tempTitle = b.getTitle();
            string tempAuthor = b.getAuthor();
            transform(tempTitle.begin(), tempTitle.end(), tempTitle.begin(), ::tolower);
            transform(tempAuthor.begin(), tempAuthor.end(), tempAuthor.begin(), ::tolower);

            if ((choice == 1 && tempTitle.find(query) != string::npos) || 
                (choice == 2 && tempAuthor.find(query) != string::npos)) {
                b.displayBookRow();
                found = true;
            }
        }
        cout << "-------------------------------------------------------------" << endl;

        if (!found) {
            cout << " No matching records found." << endl;
        }
    }

    // 4. Issue a book to a member
    void issueLibraryBook() {
        int id;
        cout << "\nEnter Book ID to Issue: ";
        cin >> id;

        for (auto& b : books) {
            if (b.getBookID() == id) {
                if (b.getIssueStatus()) {
                    cout << " Error: Book is already issued to someone else." << endl;
                } else {
                    b.issueBook();
                    cout << " Book Issued Successfully!" << endl;
                }
                return;
            }
        }
        cout << " Error: Book ID not found." << endl;
    }

    // 5. Return a borrowed book
    void returnLibraryBook() {
        int id;
        cout << "\nEnter Book ID to Return: ";
        cin >> id;

        for (auto& b : books) {
            if (b.getBookID() == id) {
                if (!b.getIssueStatus()) {
                    cout << " Error: This book was not issued from the library." << endl;
                } else {
                    b.returnBook();
                    cout << " Book Returned Successfully to Inventory!" << endl;
                }
                return;
            }
        }
        cout << "Error: Book ID not found." << endl;
    }
};

int main() {
    LibrarySystem library;
    int choice;

    while (true) {
        cout << "\n========= LIBRARY MANAGEMENT SYSTEM =========" << endl;
        cout << "1. Add New Book" << endl;
        cout << "2. Display All Books" << endl;
        cout << "3. Search Book (Title/Author)" << endl;
        cout << "4. Issue Book" << endl;
        cout << "5. Return Book" << endl;
        cout << "6. Exit" << endl;
        cout << "=============================================" << endl;
        cout << "Enter your choice (1-6): ";
        cin >> choice;

        switch (choice) {
            case 1: library.addBook(); break;
            case 2: library.displayAllBooks(); break;
            case 3: library.searchBook(); break;
            case 4: library.issueLibraryBook(); break;
            case 5: library.returnLibraryBook(); break;
            case 6: 
                cout << "\nExiting Library System. Thank you!" << endl;
                return 0;
            default: 
                cout << "Invalid choice! Please enter a number between 1 and 6." << endl;
        }
    }
    return 0;
}