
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

// Insert a new node at the end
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

// Release all dynamically allocated nodes
void clearList(Node*& head, Node*& tail) {
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }

    tail = nullptr;
}

int main() {
    Node* head = nullptr;
    Node* tail = nullptr;

    int numberOfStudents;
    int marks;
    int totalMarks = 0;
    int aboveAverage = 0;

    cout << "Enter number of students: ";
    cin >> numberOfStudents;

    // Read marks and insert them into the list
    for (int i = 1; i <= numberOfStudents; i++) {
        cout << "Enter marks for student " << i << ": ";
        cin >> marks;

        insertAtEnd(head, tail, marks);
    }

    // Display all marks
    cout << "\nStudent Marks:" << endl;
    print(head);

    // Calculate total marks
    Node* currentNode = head;

    while (currentNode != nullptr) {
        totalMarks += currentNode->data;
        currentNode = currentNode->next;
    }

    // Calculate average
    double average = (double)totalMarks / numberOfStudents;

    // Count students above average
    currentNode = head;

    while (currentNode != nullptr) {
        if (currentNode->data > average) {
            aboveAverage++;
        }

        currentNode = currentNode->next;
    }

    cout << "\nTotal Marks: " << totalMarks << endl;
    cout << "Average Marks: " << average << endl;
    cout << "Students Above Average: " << aboveAverage << endl;

    clearList(head, tail);

    return 0;
}
