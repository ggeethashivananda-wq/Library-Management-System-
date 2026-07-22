#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

using namespace std;

class Book {
private:
    int bookId;
    string title;
    string author;
    bool isIssued;

public:
    Book(int id = 0, string t = "", string a = "", bool issued = false) {
        bookId = id;
        title = t;
        author = a;
        isIssued = issued;
    }

    int getBookId() const { return bookId; }
    string getTitle() const { return title; }
    string getAuthor() const { return author; }
    bool getIsIssued() const { return isIssued; }

    void issueBook() { isIssued = true; }
    void returnBook() { isIssued = false; }

    void saveToFile() const {
        ofstream file("books.txt", ios::app);
        file << bookId << "," << title << "," << author << "," << isIssued << "\n";
        file.close();
    }
};

void addBook();
void searchBook();
void issueBook();
void returnBook();

int main() {
    int choice;
    do {
        cout << "\n==================================\n";
        cout << "     LIBRARY MANAGEMENT SYSTEM    \n";
        cout << "==================================\n";
        cout << "1. Add New Book\n";
        cout << "2. Search Book by Title/Author\n";
        cout << "3. Issue Book\n";
        cout << "4. Return Book\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addBook(); break;
            case 2: searchBook(); break;
            case 3: issueBook(); break;
            case 4: returnBook(); break;
            case 5: cout << "Exiting system. Thank you!\n"; break;
            default: cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 5);

    return 0;
}

void addBook() {
    int id;
    string title, author;

    cout << "\nEnter Book ID: ";
    cin >> id;
    cin.ignore();
    cout << "Enter Book Title: ";
    getline(cin, title);
    cout << "Enter Book Author: ";
    getline(cin, author);

    Book b(id, title, author, false);
    b.saveToFile();
    cout << "Book added successfully!\n";
}

void searchBook() {
    string query;
    cout << "\nEnter Book Title or Author to search: ";
    cin.ignore();
    getline(cin, query);

    ifstream file("books.txt");
    string line;
    bool found = false;

    while (getline(file, line)) {
        stringstream ss(line);
        string idStr, title, author, issuedStr;
        getline(ss, idStr, ',');
        getline(ss, title, ',');
        getline(ss, author, ',');
        getline(ss, issuedStr, ',');

        if (title.find(query) != string::npos || author.find(query) != string::npos) {
            cout << "\n--- Book Found ---\n";
            cout << "ID: " << idStr << "\n";
            cout << "Title: " << title << "\n";
            cout << "Author: " << author << "\n";
            cout << "Status: " << (stoi(issuedStr) ? "Issued" : "Available") << "\n";
            found = true;
        }
    }
    file.close();
    if (!found) cout << "No matching books found!\n";
}

void issueBook() {
    int searchId;
    cout << "\nEnter Book ID to issue: ";
    cin >> searchId;

    ifstream file("books.txt");
    ofstream temp("temp.txt");
    string line;
    bool found = false;

    while (getline(file, line)) {
        stringstream ss(line);
        string idStr, title, author, issuedStr;
        getline(ss, idStr, ',');
        getline(ss, title, ',');
        getline(ss, author, ',');
        getline(ss, issuedStr, ',');

        int id = stoi(idStr);
        bool issued = stoi(issuedStr);

        if (id == searchId) {
            if (!issued) {
                issued = true;
                cout << "Book issued successfully!\n";
            } else {
                cout << "Book is already issued!\n";
            }
            found = true;
        }
        temp << id << "," << title << "," << author << "," << issued << "\n";
    }
    file.close();
    temp.close();

    remove("books.txt");
    rename("temp.txt", "books.txt");

    if (!found) cout << "Book ID not found!\n";
}

void returnBook() {
    int searchId;
    cout << "\nEnter Book ID to return: ";
    cin >> searchId;

    ifstream file("books.txt");
    ofstream temp("temp.txt");
    string line;
    bool found = false;

    while (getline(file, line)) {
        stringstream ss(line);
        string idStr, title, author, issuedStr;
        getline(ss, idStr, ',');
        getline(ss, title, ',');
        getline(ss, author, ',');
        getline(ss, issuedStr, ',');

        int id = stoi(idStr);
        bool issued = stoi(issuedStr);

        if (id == searchId) {
            if (issued) {
                issued = false;
                cout << "Book returned successfully!\n";
            } else {
                cout << "Book was not issued!\n";
            }
            found = true;
        }
        temp << id << "," << title << "," << author << "," << issued << "\n";
    }
    file.close();
    temp.close();

    remove("books.txt");
    rename("temp.txt", "books.txt");

    if (!found) cout << "Book ID not found!\n";
}
