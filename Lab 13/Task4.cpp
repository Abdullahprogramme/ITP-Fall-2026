
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

// Display the playlist
void print(Node* head) {
    Node* currentNode = head;

    while (currentNode != nullptr) {
        cout << currentNode->data << " -> ";
        currentNode = currentNode->next;
    }

    cout << "NULL" << endl;
}

// Insert at the beginning
void insertAtStart(Node*& head, Node*& tail, int value) {
    Node* newNode = new Node;

    newNode->data = value;
    newNode->next = head;

    head = newNode;

    if (tail == nullptr) {
        tail = newNode;
    }
}

// Insert at the end using traversal
void insertAtEnd(Node*& head, Node*& tail, int value) {
    Node* newNode = new Node;

    newNode->data = value;
    newNode->next = nullptr;

    if (head == nullptr) {
        head = newNode;
        tail = newNode;
        return;
    }

    Node* currentNode = head;

    while (currentNode->next != nullptr) {
        currentNode = currentNode->next;
    }

    currentNode->next = newNode;
    tail = newNode;
}

// Delete the first node
void deleteAtStart(Node*& head, Node*& tail) {
    if (head == nullptr) {
        cout << "Playlist is empty." << endl;
        return;
    }

    Node* temp = head;
    head = head->next;

    delete temp;

    if (head == nullptr) {
        tail = nullptr;
    }
}

// Delete the last node
void deleteFromEnd(Node*& head, Node*& tail) {
    if (head == nullptr) {
        cout << "Playlist is empty." << endl;
        return;
    }

    if (head == tail) {
        delete head;
        head = nullptr;
        tail = nullptr;
        return;
    }

    Node* currentNode = head;

    while (currentNode->next != tail) {
        currentNode = currentNode->next;
    }

    delete tail;

    tail = currentNode;
    tail->next = nullptr;
}

// Release all remaining nodes
void clearList(Node*& head, Node*& tail) {
    while (head != nullptr) {
        deleteAtStart(head, tail);
    }
}

int main() {
    Node* head = nullptr;
    Node* tail = nullptr;

    int songID;
    int favouriteSong;

    // Read and insert three songs
    for (int i = 1; i <= 3; i++) {
        cout << "Enter Song ID " << i << ": ";
        cin >> songID;

        insertAtEnd(head, tail, songID);
    }

    cout << "\nInitial Playlist:" << endl;
    print(head);

    // Insert favourite song at the beginning
    cout << "\nEnter your favourite Song ID: ";
    cin >> favouriteSong;

    insertAtStart(head, tail, favouriteSong);

    cout << "\nPlaylist After Adding Favourite Song:" << endl;
    print(head);

    // Remove the first song
    deleteAtStart(head, tail);

    cout << "\nPlaylist After Removing First Song:" << endl;
    print(head);

    // Remove the last song
    deleteFromEnd(head, tail);

    cout << "\nPlaylist After Removing Last Song:" << endl;
    print(head);

    clearList(head, tail);

    return 0;
}
