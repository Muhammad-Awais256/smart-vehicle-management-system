#include <iostream>
#include <queue>
#include <unordered_map>
#include <vector>
#include <string>

using namespace std;

struct Vehicle {
    string plateNumber;
    string type;
};

class ParkingSystem {
private:
    int floors;
    int slotsPerFloor;

    queue<Vehicle> entryQueue;

   
    unordered_map<int, unordered_map<int, Vehicle>> parkingTable;

   
    unordered_map<string, pair<int, int>> plateIndex;

    vector<string> parkingHistory;

public:
    ParkingSystem(int f, int s) {
        floors = f;
        slotsPerFloor = s;
    }

    void vehicleArrival(string plate, string type) {
        Vehicle v{plate, type};
        entryQueue.push(v);
        cout << "Vehicle " << plate << " arrived (" << type << ").\n";
    }

    void parkVehicle() {
        if (entryQueue.empty()) {
            cout << "No vehicles in entry queue.\n";
            return;
        }

        if (plateIndex.size() == floors * slotsPerFloor) {
            cout << "Parking Full! Vehicle waiting...\n";
            return;
        }

        Vehicle v = entryQueue.front();
        entryQueue.pop();

        for (int f = 1; f <= floors; f++) {
            for (int s = 1; s <= slotsPerFloor; s++) {
                if (parkingTable[f].find(s) == parkingTable[f].end()) {
                    parkingTable[f][s] = v;
                    plateIndex[v.plateNumber] = {f, s};

                    parkingHistory.push_back(
                        "Parked: " + v.plateNumber +
                        " (Floor " + to_string(f) +
                        ", Slot " + to_string(s) + ")"
                    );

                    cout << "Vehicle " << v.plateNumber
                         << " parked at Floor " << f
                         << ", Slot " << s << ".\n";
                    return;
                }
            }
        }
    }

    void removeVehicle(string plate) {
        if (plateIndex.find(plate) == plateIndex.end()) {
            cout << "Vehicle not found!\n";
            return;
        }

        int floor = plateIndex[plate].first;
        int slot = plateIndex[plate].second;

        parkingTable[floor].erase(slot);
        plateIndex.erase(plate);

        parkingHistory.push_back(
            "Removed: " + plate +
            " (Floor " + to_string(floor) +
            ", Slot " + to_string(slot) + ")"
        );

        cout << "Vehicle " << plate
             << " exited from Floor " << floor
             << ", Slot " << slot << ".\n";
    }

    void displayParkedVehicles() {
        if (plateIndex.empty()) {
            cout << "No vehicles parked.\n";
            return;
        }

        cout << "\n--- Parked Vehicles ---\n";
        for (auto &p : plateIndex) {
            cout << "Plate: " << p.first
                 << " | Floor: " << p.second.first
                 << " | Slot: " << p.second.second << endl;
        }
    }

    void showStatistics() {
        cout << "\n--- Parking Statistics ---\n";
        cout << "Total Floors: " << floors << endl;
        cout << "Slots per Floor: " << slotsPerFloor << endl;
        cout << "Total Slots: " << floors * slotsPerFloor << endl;
        cout << "Occupied Slots: " << plateIndex.size() << endl;
        cout << "Available Slots: "
             << (floors * slotsPerFloor - plateIndex.size()) << endl;
    }

    void showHistory() {
        cout << "\n--- Parking History ---\n";
        for (string log : parkingHistory) {
            cout << log << endl;
        }
    }
};

int main() {
    int floors, slots;

    cout << "Enter number of floors: ";
    cin >> floors;

    cout << "Enter slots per floor: ";
    cin >> slots;

    ParkingSystem parking(floors, slots);

    int choice;
    string plate, type;

    do {
        cout << "\n====== Smart Parking System ======\n";
        cout << "1. Vehicle Arrival\n";
        cout << "2. Park Vehicle\n";
        cout << "3. Remove Vehicle\n";
        cout << "4. Display Parked Vehicles\n";
        cout << "5. Show Statistics\n";
        cout << "6. Show Parking History\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter Plate Number: ";
            cin >> plate;
            cout << "Enter Vehicle Type (Car/Bike/VIP/Emergency): ";
            cin >> type;
            parking.vehicleArrival(plate, type);
            break;

        case 2:
            parking.parkVehicle();
            break;

        case 3:
            cout << "Enter Plate Number to Remove: ";
            cin >> plate;
            parking.removeVehicle(plate);
            break;

        case 4:
            parking.displayParkedVehicles();
            break;

        case 5:
            parking.showStatistics();
            break;

        case 6:
            parking.showHistory();
            break;

        case 0:
            cout << "Exiting System...\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}

