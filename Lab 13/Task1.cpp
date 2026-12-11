
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

// Display the linked list
void print(Node* head) {
    Node* currentNode = head;

    while (currentNode != nullptr) {
        cout << currentNode->data << " -> ";
        currentNode = currentNode->next;
    }

    cout << "NULL" << endl;
}

// Insert a node at the beginning
void insertAtStart(Node*& head, Node*& tail, int value) {
    Node* newNode = new Node;

    newNode->data = value;
    newNode->next = head;

    head = newNode;

    if (tail == nullptr) {
        tail = newNode;
    }
}

// Delete the first node
void deleteAtStart(Node*& head, Node*& tail) {
    if (head == nullptr) {
        cout << "List is empty. Nothing to delete." << endl;
        return;
    }

    Node* temp = head;
    head = head->next;

    delete temp;

    if (head == nullptr) {
        tail = nullptr;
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

// Delete the last node
void deleteFromEnd(Node*& head, Node*& tail) {
    if (head == nullptr) {
        cout << "List is empty. Nothing to delete." << endl;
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

// Insert at the end using the tail pointer
void insertFromEnd(Node*& head, Node*& tail, int value) {
    Node* newNode = new Node;

    newNode->data = value;
    newNode->next = nullptr;

    if (head == nullptr) {
        head = newNode;
        tail = newNode;
        return;
    }

    tail->next = newNode;
    tail = newNode;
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

    cout << "Initial List:" << endl;
    print(head);

    cout << "\nInserting 10 at the beginning:" << endl;
    insertAtStart(head, tail, 10);
    print(head);

    cout << "\nInserting 20 at the end using traversal:" << endl;
    insertAtEnd(head, tail, 20);
    print(head);

    cout << "\nInserting 30 at the end using tail:" << endl;
    insertFromEnd(head, tail, 30);
    print(head);

    cout << "\nDeleting the first node:" << endl;
    deleteAtStart(head, tail);
    print(head);

    cout << "\nDeleting the last node:" << endl;
    deleteFromEnd(head, tail);
    print(head);

    cout << "\nDeleting the remaining node:" << endl;
    deleteFromEnd(head, tail);
    print(head);

    cout << "\nTrying to delete from an empty list:" << endl;
    deleteAtStart(head, tail);

    clearList(head, tail);

    return 0;
}
