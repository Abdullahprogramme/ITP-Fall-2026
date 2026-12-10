
#include <iostream>
#include <string>
using namespace std;

struct Song {
    string title;
    string artist;
    int duration;
    Song* next;
};

void insertSong(Song*& head, string title, string artist, int duration) {

    Song* newSong = new Song;

    newSong->title = title;
    newSong->artist = artist;
    newSong->duration = duration;
    newSong->next = nullptr;

    if (head == nullptr) {
        head = newSong;
        return;
    }

    Song* temp = head;

    while (temp->next != nullptr) {
        temp = temp->next;
    }

    temp->next = newSong;
}

void displayPlaylist(Song* head) {

    if (head == nullptr) {
        cout << "Playlist is empty.\n";
        return;
    }

    Song* temp = head;

    cout << "\n--- Music Playlist ---\n";

    while (temp != nullptr) {
        cout << "Title: " << temp->title << endl;
        cout << "Artist: " << temp->artist << endl;
        cout << "Duration: " << temp->duration
             << " seconds\n\n";

        temp = temp->next;
    }
}

void deleteLastSong(Song*& head) {

    if (head == nullptr) {
        cout << "Playlist is already empty.\n";
        return;
    }

    if (head->next == nullptr) {
        delete head;
        head = nullptr;
        cout << "Last song deleted.\n";
        return;
    }

    Song* temp = head;

    while (temp->next->next != nullptr) {
        temp = temp->next;
    }

    delete temp->next;
    temp->next = nullptr;

    cout << "Last song deleted.\n";
}

void freePlaylist(Song*& head) {

    while (head != nullptr) {
        Song* temp = head;
        head = head->next;
        delete temp;
    }
}

int main() {

    Song* head = nullptr;

    int n;

    cout << "How many songs do you want to add? ";
    cin >> n;

    for (int i = 0; i < n; i++) {

        string title, artist;
        int duration;

        cout << "\nEnter song title: ";
        getline(cin >> ws, title);

        cout << "Enter artist name: ";
        getline(cin, artist);

        cout << "Enter duration in seconds: ";
        cin >> duration;

        if (duration <= 0 || title.empty()) {
            cout << "Invalid song details. Try again.\n";
            i--;
            continue;
        }

        insertSong(head, title, artist, duration);
    }

    displayPlaylist(head);

    char choice;

    cout << "Do you want to delete the last song? (y/n): ";
    cin >> choice;

    if (choice == 'y' || choice == 'Y') {
        deleteLastSong(head);
    }

    displayPlaylist(head);

    freePlaylist(head);

    return 0;
}
