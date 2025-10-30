#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

class Book {
private:
    int id;
    string title;
    string author;
    bool isBorrowed;
public:
    void setBookDetails(int _id, string _title, string _author, bool status) {
        id = _id;
        title = _title;
        author = _author;
        isBorrowed = status;
    }

    void display() {
        cout << "ID: " << id << endl;
        cout << "Title: " << title << endl;
        cout << "Author: " << author << endl;
        cout << "Status: " << (isBorrowed ? "Borrowed" : "Available") << endl;
        cout << "----------------------" << endl;
    }

    void borrowBook() { isBorrowed = true; }
    void returnBook() { isBorrowed = false; }
    bool isAvailable() { return !isBorrowed; }
    int getID() { return id; }

    string getSaveFormat() {
        return to_string(id) + "," + title + "," + author + "," + (isBorrowed ? "1" : "0");
    }
};

class Library {
private:
    Book bookCatalog[50];
    int bookCount;
    string bookFileName;
public:
    Library(string filename) {
        bookFileName = filename;
        bookCount = 0;
        loadBooksFromFile();
    }

    void loadBooksFromFile() {
        ifstream file(bookFileName);
        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string idStr, title, author, statusStr;
            getline(ss, idStr, ',');
            getline(ss, title, ',');
            getline(ss, author, ',');
            getline(ss, statusStr, ',');

            bookCatalog[bookCount].setBookDetails(stoi(idStr), title, author, statusStr == "1");
            bookCount++;
        }
        file.close();
    }

    void saveBooksToFile() {
        ofstream file(bookFileName);
        for (int i = 0; i < bookCount; i++)
            file << bookCatalog[i].getSaveFormat() << endl;
        file.close();
    }

    void listAllBooks() {
        if (bookCount == 0) {
            cout << "No books available in the library." << endl;
            return;
        }
        for (int i = 0; i < bookCount; i++)
            bookCatalog[i].display();
    }

    void borrowBook(int bookID) {
        for (int i = 0; i < bookCount; i++) {
            if (bookCatalog[i].getID() == bookID) {
                if (bookCatalog[i].isAvailable()) {
                    bookCatalog[i].borrowBook();
                    cout << "Book borrowed successfully." << endl;
                }
                else {
                    cout << "Error: Book is already borrowed." << endl;
                }
                return;
            }
        }
        cout << "Error: Book not found." << endl;
    }

    void returnBook(int bookID) {
        for (int i = 0; i < bookCount; i++) {
            if (bookCatalog[i].getID() == bookID) {
                if (!bookCatalog[i].isAvailable()) {
                    bookCatalog[i].returnBook();
                    cout << "Book returned successfully." << endl;
                }
                else {
                    cout << "Error: Book was not borrowed." << endl;
                }
                return;
            }
        }
        cout << "Error: Book not found." << endl;
    }
};

int main() {
    ifstream infile("books.txt");
        ofstream file("books.txt");
        file << "1,Call of the Wild,Jack London,0\n";
        file << "2,Martin Eden,Jack London,0\n";
        file << "3,To Kill a Mockingbird,Harper Lee,1\n";
        file << "4,1984,George Orwell,0\n";
        file << "5,The Great Gatsby,F. Scott Fitzgerald,0\n";
        file << "6,War and Peace,Leo Tolstoy,0\n";
        file << "7,Moby Dick,Herman Melville,1\n";
        file << "8,Crime and Punishment,Fyodor Dostoevsky,0\n";
        file << "9,The Lord of the Rings,J.R.R. Tolkien,0\n";
        file << "10,Don Quixote,Miguel de Cervantes,0\n";
        file.close();
        cout << "books.txt created" << endl;  
    infile.close();

    Library myLibrary("books.txt");

    int choice;
    do {
        cout << endl;
        cout << "1. List All Books" << endl;
        cout << "2. Borrow a Book" << endl;
        cout << "3. Return a Book" << endl;
        cout << "4. Save and Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            myLibrary.listAllBooks();
        }
        else if (choice == 2) {
            int id;
            cout << "Enter Book ID to borrow: ";
            cin >> id;
            myLibrary.borrowBook(id);
        }
        else if (choice == 3) {
            int id;
            cout << "Enter Book ID to return: ";
            cin >> id;
            myLibrary.returnBook(id);
        }
        else if (choice == 4) {
            myLibrary.saveBooksToFile();
            cout << "Saving changes..." << endl;
        }
        else {
            cout << "Invalid choice." << endl;
        }

    } while (choice != 4);

    return 0;
}
