#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Room {
    int roomNo;
    string guestName;
    bool occupied;

public:
    Room(int no = 0, string name = "", bool occ = false)
        : roomNo(no), guestName(name), occupied(occ) {}

    void input(int no) {
        roomNo = no;
        cout << "\nEnter Guest Name: ";
        cin >> guestName;
        occupied = true;
    }

    void show() const {
        cout << "\nRoom No: " << roomNo
             << "\nGuest Name: " << (occupied ? guestName : "N/A")
             << "\nStatus: " << (occupied ? "Occupied" : "Available") << endl;
    }

    void checkIn() {
        if (!occupied) {
            cout << "\nEnter Guest Name: ";
            cin >> guestName;
            occupied = true;
            cout << "\nCheck-in successful!\n";
        } else {
            cout << "\nRoom already occupied!\n";
        }
    }

    void checkOut() {
        if (occupied) {
            guestName = "";
            occupied = false;
            cout << "\nCheck-out successful!\n";
        } else {
            cout << "\nRoom is already empty!\n";
        }
    }

    int getRoomNo() const { return roomNo; }
    bool isOccupied() const { return occupied; }

    void writeToFile(ofstream &file) const {
        file << "Room No: " << roomNo
             << "\nGuest Name: " << (occupied ? guestName : "N/A")
             << "\nStatus: " << (occupied ? "Occupied" : "Available") << "\n\n";
    }
};

class Hotel {
    Room rooms[200];
    int count;

public:
    Hotel() {
        count = 10;
        rooms[0] = Room(101, "", false);
        rooms[1] = Room(102, "", false);
        rooms[2] = Room(103, "", false);
        rooms[3] = Room(104, "", false);
        rooms[4] = Room(105, "", false);
        rooms[5] = Room(106, "", false);
        rooms[6] = Room(107, "", false);
        rooms[7] = Room(108, "", false);
        rooms[8] = Room(109, "", false);
        rooms[9] = Room(110, "", false);
        saveToFile();
    }

    void addRoom() {
        if (count >= 200) {
            cout << "\nHotel full! Cannot add more rooms.\n";
            return;
        }
        int newNo;
        cout << "\nEnter new Room Number: ";
        cin >> newNo;
        rooms[count] = Room(newNo, "", false);
        count++;
        saveToFile();
        cout << "\nRoom added successfully!\n";
    }

    void showRooms() const {
        if (count == 0) {
            cout << "\nNo rooms in hotel!\n";
            return;
        }
        for (int i = 0; i < count; i++)
            rooms[i].show();
    }

    void checkIn() {
        int no;
        cout << "\nEnter Room Number to check-in: ";
        cin >> no;
        for (int i = 0; i < count; i++) {
            if (rooms[i].getRoomNo() == no) {
                rooms[i].checkIn();
                saveToFile();
                return;
            }
        }
        cout << "\nRoom not found!\n";
    }

    void checkOut() {
        int no;
        cout << "\nEnter Room Number to check-out: ";
        cin >> no;
        for (int i = 0; i < count; i++) {
            if (rooms[i].getRoomNo() == no) {
                rooms[i].checkOut();
                saveToFile();
                return;
            }
        }
        cout << "\nRoom not found!\n";
    }

    void saveToFile() const {
        ofstream file("hotel.txt");
        if (!file) {
            cout << "Error opening file!\n";
            return;
        }

        for (int i = 0; i < count; i++) {
            file << "Room " << i + 1 << ":\n";
            rooms[i].writeToFile(file);
        }
        file.close();
    }
};

int main() {
    Hotel h;
    int choice;

    do {
        cout << "\n===== HOTEL MANAGEMENT MENU =====\n"
             << "1. Add Room\n2. Show All Rooms\n3. Check-In Guest\n4. Check-Out Guest\n5. Exit\n"
             << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: h.addRoom(); break;
            case 2: h.showRooms(); break;
            case 3: h.checkIn(); break;
            case 4: h.checkOut(); break;
            case 5: cout << "\nExiting... Goodbye!\n"; break;
            default: cout << "\nInvalid choice! Try again.\n";
        }
    } while (choice != 5);

    return 0;
}