
#include <iostream>
#include <string>
using namespace std;

struct Patient {
    int patientID;
    string name;
    int age;
    Patient* next;
};

void insertPatientAtPosition(Patient*& head, int id, string name, int age, int position) {

    if (position < 1) {
        cout << "Invalid position.\n";
        return;
    }

    Patient* newPatient = new Patient;

    newPatient->patientID = id;
    newPatient->name = name;
    newPatient->age = age;
    newPatient->next = nullptr;

    // Case 1: Insert at the beginning
    if (position == 1) {

        newPatient->next = head;
        head = newPatient;

        cout << "Patient inserted successfully.\n";
        return;
    }

    Patient* temp = head;
    int currentPosition = 1;

    // Reach the node before the required position
    while (temp != nullptr &&
           currentPosition < position - 1) {

        temp = temp->next;
        currentPosition++;
    }

    // Invalid position
    if (temp == nullptr) {

        delete newPatient;

        cout << "Invalid position.\n";
        return;
    }

    // Insert the new node
    newPatient->next = temp->next;
    temp->next = newPatient;

    cout << "Patient inserted successfully.\n";
}

void removePatient(Patient*& head, int id) {

    if (head == nullptr) {
        cout << "Waiting list is empty.\n";
        return;
    }

    // Case 1: Delete the first patient
    if (head->patientID == id) {

        Patient* temp = head;
        head = head->next;

        delete temp;

        cout << "Patient removed successfully.\n";
        return;
    }

    Patient* temp = head;

    // Search for the patient
    while (temp->next != nullptr &&
           temp->next->patientID != id) {

        temp = temp->next;
    }

    if (temp->next == nullptr) {
        cout << "Patient ID not found.\n";
        return;
    }

    // Delete the matching patient
    Patient* toDelete = temp->next;

    temp->next = toDelete->next;

    delete toDelete;

    cout << "Patient removed successfully.\n";
}

void displayWaitingList(Patient* head) {

    if (head == nullptr) {
        cout << "Waiting list is empty.\n";
        return;
    }

    Patient* temp = head;
    int position = 1;

    cout << "\n--- Hospital Waiting List ---\n";

    while (temp != nullptr) {

        cout << "Position: " << position << endl;
        cout << "Patient ID: " << temp->patientID << endl;
        cout << "Name: " << temp->name << endl;
        cout << "Age: " << temp->age << endl;

        cout << "----------------------\n";

        temp = temp->next;
        position++;
    }
}

void freePatients(Patient*& head) {

    while (head != nullptr) {

        Patient* temp = head;
        head = head->next;

        delete temp;
    }
}

int main() {

    Patient* head = nullptr;

    int choice;

    do {

        cout << "\n===== Hospital Patient System =====\n";
        cout << "1. Insert Patient\n";
        cout << "2. Remove Patient\n";
        cout << "3. Display Waiting List\n";
        cout << "4. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {

            int id, age, position;
            string name;

            cout << "Enter patient ID: ";
            cin >> id;

            cout << "Enter patient name: ";
            getline(cin >> ws, name);

            cout << "Enter patient age: ";
            cin >> age;

            cout << "Enter insertion position: ";
            cin >> position;

            if (id <= 0 || age <= 0 || name.empty()) {
                cout << "Invalid patient details.\n";
                continue;
            }

            insertPatientAtPosition(head, id, name, age, position);

            displayWaitingList(head);
        }

        else if (choice == 2) {

            int id;

            cout << "Enter patient ID to remove: ";
            cin >> id;

            removePatient(head, id);

            displayWaitingList(head);
        }

        else if (choice == 3) {

            displayWaitingList(head);
        }

        else if (choice == 4) {

            cout << "Exiting program.\n";
        }

        else {

            cout << "Invalid choice.\n";
        }

    } while (choice != 4);

    freePatients(head);

    return 0;
}
