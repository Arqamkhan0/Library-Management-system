#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <cstdlib>

using namespace std;

class Item {
protected:
    int id;
    string title;
public:
    Item() { id = 0; title = ""; }
    Item(int i, string t) { id = i; title = t; }
    int getId() { return id; }
    string getTitle() { return title; }
    virtual void display() {
        cout << "ID: " << id << " | Title: " << title;
    }
    virtual ~Item() {}
};

class Book : public Item {
private:
    string author;
    bool issued;
    string issuedTo;
public:
    Book() : Item() { author = ""; issued = false; issuedTo = ""; }
    Book(int i, string t, string a) : Item(i, t) {
        author = a;
        issued = false;
        issuedTo = "";
    }
    string getAuthor() { return author; }
    bool isIssued() { return issued; }
    string getIssuedTo() { return issuedTo; }
    void issueBook(string studentName) {
        issued = true;
        issuedTo = studentName;
    }
    void returnBook() {
        issued = false;
        issuedTo = "";
    }
    void setData(int i, string t, string a, bool s, string to) {
        id = i;
        title = t;
        author = a;
        issued = s;
        issuedTo = to;
    }
    void display() {
        cout << "ID: " << id << " | Title: " << title << " | Author: " << author;
        if (issued)
            cout << " | Status: Issued to " << issuedTo;
        else
            cout << " | Status: Available";
        cout << endl;
    }
};

class Library {
private:
    vector<Book> books;
    string fileName;

    int findIndexById(int id) {
        for (int i = 0; i < (int)books.size(); i++) {
            if (books[i].getId() == id)
                return i;
        }
        return -1;
    }

public:
    Library(string fname) {
        fileName = fname;
        loadFromFile();
    }

    void loadFromFile() {
        books.clear();
        ifstream fin(fileName.c_str());
        if (!fin)
            return;
        string line;
        while (getline(fin, line)) {
            if (line == "")
                continue;
            stringstream ss(line);
            string idStr, title, author, statusStr, issuedTo;
            getline(ss, idStr, '|');
            getline(ss, title, '|');
            getline(ss, author, '|');
            getline(ss, statusStr, '|');
            getline(ss, issuedTo, '|');
            Book b;
            b.setData(atoi(idStr.c_str()), title, author, statusStr == "1", issuedTo);
            books.push_back(b);
        }
        fin.close();
    }

    void saveToFile() {
        ofstream fout(fileName.c_str());
        for (int i = 0; i < (int)books.size(); i++) {
            fout << books[i].getId() << "|"
                 << books[i].getTitle() << "|"
                 << books[i].getAuthor() << "|"
                 << (books[i].isIssued() ? "1" : "0") << "|"
                 << books[i].getIssuedTo() << endl;
        }
        fout.close();
    }

    void addBook() {
        int id;
        string title, author;
        cout << "Enter Book ID: ";
        cin >> id;
        cin.ignore();
        if (findIndexById(id) != -1) {
            cout << "A book with this ID already exists." << endl;
            return;
        }
        cout << "Enter Title: ";
        getline(cin, title);
        cout << "Enter Author: ";
        getline(cin, author);
        Book b(id, title, author);
        books.push_back(b);
        saveToFile();
        cout << "Book added successfully." << endl;
    }

    void issueBook() {
        int id;
        string student;
        cout << "Enter Book ID to issue: ";
        cin >> id;
        cin.ignore();
        int idx = findIndexById(id);
        if (idx == -1) {
            cout << "Book not found." << endl;
            return;
        }
        if (books[idx].isIssued()) {
            cout << "Book is already issued to " << books[idx].getIssuedTo() << "." << endl;
            return;
        }
        cout << "Enter Student Name: ";
        getline(cin, student);
        books[idx].issueBook(student);
        saveToFile();
        cout << "Book issued successfully." << endl;
    }

    void returnBook() {
        int id;
        cout << "Enter Book ID to return: ";
        cin >> id;
        int idx = findIndexById(id);
        if (idx == -1) {
            cout << "Book not found." << endl;
            return;
        }
        if (!books[idx].isIssued()) {
            cout << "This book was not issued." << endl;
            return;
        }
        books[idx].returnBook();
        saveToFile();
        cout << "Book returned successfully." << endl;
    }

    void searchBook() {
        cin.ignore();
        string keyword;
        cout << "Enter title or author to search: ";
        getline(cin, keyword);
        bool found = false;
        for (int i = 0; i < (int)books.size(); i++) {
            if (books[i].getTitle().find(keyword) != string::npos ||
                books[i].getAuthor().find(keyword) != string::npos) {
                books[i].display();
                found = true;
            }
        }
        if (!found)
            cout << "No matching book found." << endl;
    }

    void displayAll() {
        if (books.empty()) {
            cout << "Library is empty." << endl;
            return;
        }
        cout << "\n----- All Books -----" << endl;
        for (int i = 0; i < (int)books.size(); i++)
            books[i].display();
        cout << "---------------------" << endl;
    }
};

int main() {
    Library lib("books.txt");
    int choice;

    while (true) {
        cout << "\n===== Library Management System =====" << endl;
        cout << "1. Add Book" << endl;
        cout << "2. Issue Book" << endl;
        cout << "3. Return Book" << endl;
        cout << "4. Search Book" << endl;
        cout << "5. Display All Books" << endl;
        cout << "6. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter a number." << endl;
            continue;
        }

        switch (choice) {
            case 1: lib.addBook(); break;
            case 2: lib.issueBook(); break;
            case 3: lib.returnBook(); break;
            case 4: lib.searchBook(); break;
            case 5: lib.displayAll(); break;
            case 6: cout << "Goodbye!" << endl; return 0;
            default: cout << "Invalid choice." << endl;
        }
    }
}
