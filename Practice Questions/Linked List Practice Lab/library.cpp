
#include <iostream>
#include <string>
using namespace std;

struct Book {
    int bookID;
    string title;
    string author;
    Book* next;
};

void insertBook(Book*& head, int id, string title, string author) {

    Book* newBook = new Book;

    newBook->bookID = id;
    newBook->title = title;
    newBook->author = author;

    // Insert at the beginning
    newBook->next = head;
    head = newBook;
}

void deleteBook(Book*& head, int id) {

    if (head == nullptr) {
        cout << "No returned books available.\n";
        return;
    }

    // Case 1: Book is the first node
    if (head->bookID == id) {

        Book* temp = head;
        head = head->next;

        delete temp;

        cout << "Book deleted successfully.\n";
        return;
    }

    // Search for the book
    Book* temp = head;

    while (temp->next != nullptr &&
           temp->next->bookID != id) {

        temp = temp->next;
    }

    // Book not found
    if (temp->next == nullptr) {
        cout << "Book ID not found.\n";
        return;
    }

    // Delete the matching node
    Book* toDelete = temp->next;

    temp->next = toDelete->next;

    delete toDelete;

    cout << "Book deleted successfully.\n";
}

void displayReturnedBooks(Book* head) {

    if (head == nullptr) {
        cout << "No returned books available.\n";
        return;
    }

    Book* temp = head;

    cout << "\n--- Returned Books ---\n";

    while (temp != nullptr) {

        cout << "Book ID: " << temp->bookID << endl;
        cout << "Title: " << temp->title << endl;
        cout << "Author: " << temp->author << endl;
        cout << "----------------------\n";

        temp = temp->next;
    }
}

void freeBooks(Book*& head) {

    while (head != nullptr) {

        Book* temp = head;
        head = head->next;

        delete temp;
    }
}

int main() {

    Book* head = nullptr;

    int n;

    cout << "How many returned books? ";
    cin >> n;

    for (int i = 0; i < n; i++) {

        int id;
        string title, author;

        cout << "\nEnter book ID: ";
        cin >> id;

        cout << "Enter book title: ";
        getline(cin >> ws, title);

        cout << "Enter author name: ";
        getline(cin, author);

        if (id <= 0 || title.empty()) {
            cout << "Invalid details. Try again.\n";
            i--;
            continue;
        }

        insertBook(head, id, title, author);
    }

    displayReturnedBooks(head);

    int searchID;

    cout << "\nEnter book ID to delete: ";
    cin >> searchID;

    deleteBook(head, searchID);

    displayReturnedBooks(head);

    freeBooks(head);

    return 0;
}
