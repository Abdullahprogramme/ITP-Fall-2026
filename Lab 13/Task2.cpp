
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

struct Node {
    int data;
    Node* next;
};

// Display a linked list
void print(Node* head) {
    Node* currentNode = head;

    while (currentNode != nullptr) {
        cout << currentNode->data << " -> ";
        currentNode = currentNode->next;
    }

    cout << "NULL" << endl;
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

// Count the number of nodes
int countNodes(Node* head) {
    int count = 0;
    Node* currentNode = head;

    while (currentNode != nullptr) {
        count++;
        currentNode = currentNode->next;
    }

    return count;
}

// Delete all nodes
void clearList(Node*& head, Node*& tail) {
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }

    tail = nullptr;
}

int main() {
    Node* originalHead = nullptr;
    Node* originalTail = nullptr;

    Node* evenHead = nullptr;
    Node* evenTail = nullptr;

    Node* oddHead = nullptr;
    Node* oddTail = nullptr;

    int evenNodeCount = 0;
    int oddNodeCount = 0;

    srand(time(0));

    // Generate exactly 20 random values
    for (int i = 0; i < 20; i++) {
        int value = rand() % 100 + 1;

        insertAtEnd(originalHead, originalTail, value);
    }

    cout << "Original Linked List:" << endl;
    print(originalHead);

    // Split the original list
    Node* splitCurrent = originalHead;

    while (splitCurrent != nullptr) {

        if (splitCurrent->data % 2 == 0) {
            insertAtEnd(evenHead, evenTail, splitCurrent->data);
            evenNodeCount++;
        }
        else {
            insertAtEnd(oddHead, oddTail, splitCurrent->data);
            oddNodeCount++;
        }

        splitCurrent = splitCurrent->next;
    }

    cout << "\nEven Numbers List:" << endl;
    print(evenHead);

    cout << "\nOdd Numbers List:" << endl;
    print(oddHead);

    cout << "\nNumber of Even Nodes: " << evenNodeCount << endl;
    cout << "Number of Odd Nodes: " << oddNodeCount << endl;

    cout << "Total Nodes: "
         << evenNodeCount + oddNodeCount << endl;

    // Release dynamically allocated memory
    clearList(originalHead, originalTail);
    clearList(evenHead, evenTail);
    clearList(oddHead, oddTail);

    return 0;
}
