/*
 * ============================================
 *   Hospital Management System
 *   Language  : C++
 *   Concepts  : Linked List, Queue, Stack
 *   Memory    : Dynamic allocation (new/delete)
 * ============================================
 */

#include <iostream>
#include <cstring>
#include <limits>
#include <iomanip>

using namespace std;

struct Patient {
    int id;
    char name[50];
    int age;
    Patient* next;
};

struct PatientList {
    Patient* head;

    PatientList() : head(nullptr) {}

    bool addPatient(int id, const char* name, int age) {
        Patient* cur = head;
        while (cur) {
            if (cur->id == id) {
                cout << "  [!] Patient ID " << id << " already exists!\n";
                return false;
            }
            cur = cur->next;
        }

        Patient* newP = new Patient();
        newP->id = id;
        newP->age = age;
        strncpy(newP->name, name, sizeof(newP->name) - 1);
        newP->name[sizeof(newP->name) - 1] = '\0';
        newP->next = nullptr;

        if (!head) {
            head = newP;
        } else {
            Patient* tmp = head;
            while (tmp->next) tmp = tmp->next;
            tmp->next = newP;
        }

        cout << "  [+] Patient added successfully!\n";
        return true;
    }

    bool deletePatient(int id) {
        if (!head) return false;

        if (head->id == id) {
            Patient* tmp = head;
            head = head->next;
            delete tmp;
            return true;
        }

        Patient* cur = head;
        while (cur->next && cur->next->id != id) {
            cur = cur->next;
        }

        if (!cur->next) return false;

        Patient* tmp = cur->next;
        cur->next = tmp->next;
        delete tmp;
        return true;
    }

    void display() {
        if (!head) {
            cout << "  [!] No patient records found.\n";
            return;
        }

        cout << "\n  +----+----------------------+-----+\n";
        cout << "  | ID | Name                 | Age |\n";
        cout << "  +----+----------------------+-----+\n";

        Patient* cur = head;
        while (cur) {
            cout << "  | " << left << setw(2) << cur->id << " | "
                 << left << setw(20) << cur->name << " | "
                 << right << setw(3) << cur->age << " |\n";
            cur = cur->next;
        }

        cout << "  +----+----------------------+-----+\n";
    }

    ~PatientList() {
        while (head) {
            Patient* tmp = head;
            head = head->next;
            delete tmp;
        }
    }
};

struct WaitingQueue {
    Patient* front;
    Patient* rear;

    WaitingQueue() : front(nullptr), rear(nullptr) {}

    void enqueue(int id, const char* name, int age) {
        Patient* newP = new Patient();
        newP->id = id;
        newP->age = age;
        strncpy(newP->name, name, sizeof(newP->name) - 1);
        newP->name[sizeof(newP->name) - 1] = '\0';
        newP->next = nullptr;

        if (!rear) {
            front = rear = newP;
        } else {
            rear->next = newP;
            rear = newP;
        }

        cout << "  [+] Patient added to waiting queue.\n";
    }

    void processNext() {
        if (!front) {
            cout << "  [!] Waiting list is empty.\n";
            return;
        }

        Patient* tmp = front;
        cout << "  [OK] Processing patient: " << tmp->name
             << " (ID: " << tmp->id << ")\n";

        front = front->next;
        if (!front) rear = nullptr;
        delete tmp;
    }

    void display() {
        if (!front) {
            cout << "  [!] Waiting list is empty.\n";
            return;
        }

        cout << "\n  Waiting List (front -> rear):\n";
        Patient* cur = front;
        int pos = 1;
        while (cur) {
            cout << "    " << pos++ << ". [ID:" << cur->id << "] "
                 << cur->name << "  Age:" << cur->age << '\n';
            cur = cur->next;
        }
    }

    ~WaitingQueue() {
        while (front) {
            Patient* tmp = front;
            front = front->next;
            delete tmp;
        }
    }
};

struct Action {
    char type[20];
    int id;
    char name[50];
    int age;
    Action* next;
};

struct UndoStack {
    Action* top;

    UndoStack() : top(nullptr) {}

    void push(const char* type, int id, const char* name, int age) {
        Action* a = new Action();
        strncpy(a->type, type, sizeof(a->type) - 1);
        a->type[sizeof(a->type) - 1] = '\0';
        a->id = id;
        a->age = age;
        strncpy(a->name, name, sizeof(a->name) - 1);
        a->name[sizeof(a->name) - 1] = '\0';
        a->next = top;
        top = a;
    }

    bool pop(char* type, int& id, char* name, int& age) {
        if (!top) return false;

        strncpy(type, top->type, 19);
        type[19] = '\0';
        id = top->id;
        age = top->age;
        strncpy(name, top->name, 49);
        name[49] = '\0';

        Action* tmp = top;
        top = top->next;
        delete tmp;
        return true;
    }

    bool isEmpty() const {
        return top == nullptr;
    }

    ~UndoStack() {
        while (top) {
            Action* tmp = top;
            top = top->next;
            delete tmp;
        }
    }
};

void readLine(char* buf, int size) {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.getline(buf, size);
}

bool readInt(const char* prompt, int& value) {
    cout << prompt;
    if (cin >> value) {
        return true;
    }

    if (cin.eof()) {
        return false;
    }

    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "  [!] Invalid input. Try again.\n";
    return false;
}

int main() {
    PatientList records;
    WaitingQueue waitList;
    UndoStack history;

    int choice;

    cout << "\n  +========================================+\n";
    cout << "  |   Hospital Management System          |\n";
    cout << "  +========================================+\n";

    do {
        cout << "\n  +----------------------------------------+\n";
        cout << "  |  1. Add Patient                       |\n";
        cout << "  |  2. Delete Patient                    |\n";
        cout << "  |  3. Display All Records               |\n";
        cout << "  |  4. Add to Waiting List               |\n";
        cout << "  |  5. Process Emergency/Next            |\n";
        cout << "  |  6. Display Waiting List              |\n";
        cout << "  |  7. Undo Last Action                  |\n";
        cout << "  |  8. Exit                              |\n";
        cout << "  +----------------------------------------+\n";
        cout << "  Enter choice: ";
        if (!(cin >> choice)) {
            if (cin.eof()) {
                cout << "\n  Exiting... Goodbye!\n\n";
                break;
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "  [!] Invalid input. Try again.\n";
            continue;
        }

        switch (choice) {
        case 1: {
            int id, age;
            char name[50];
            if (!readInt("  Enter Patient ID   : ", id)) {
                if (cin.eof()) {
                    cout << "\n  Exiting... Goodbye!\n\n";
                    return 0;
                }
                break;
            }
            cout << "  Enter Patient Name : ";
            readLine(name, 50);
            if (!readInt("  Enter Age          : ", age)) {
                if (cin.eof()) {
                    cout << "\n  Exiting... Goodbye!\n\n";
                    return 0;
                }
                break;
            }

            if (records.addPatient(id, name, age)) {
                history.push("ADD", id, name, age);
            }
            break;
        }

        case 2: {
            int id;
            if (!readInt("  Enter Patient ID to delete: ", id)) {
                if (cin.eof()) {
                    cout << "\n  Exiting... Goodbye!\n\n";
                    return 0;
                }
                break;
            }

            Patient* cur = records.head;
            char savedName[50] = "";
            int savedAge = 0;

            while (cur) {
                if (cur->id == id) {
                    strncpy(savedName, cur->name, sizeof(savedName) - 1);
                    savedName[sizeof(savedName) - 1] = '\0';
                    savedAge = cur->age;
                    break;
                }
                cur = cur->next;
            }

            if (records.deletePatient(id)) {
                cout << "  [-] Patient deleted successfully.\n";
                history.push("DELETE", id, savedName, savedAge);
            } else {
                cout << "  [!] Patient ID " << id << " not found.\n";
            }
            break;
        }

        case 3:
            cout << "\n  === All Patient Records ===\n";
            records.display();
            break;

        case 4: {
            int id, age;
            char name[50];
            if (!readInt("  Enter Patient ID   : ", id)) {
                if (cin.eof()) {
                    cout << "\n  Exiting... Goodbye!\n\n";
                    return 0;
                }
                break;
            }
            cout << "  Enter Patient Name : ";
            readLine(name, 50);
            if (!readInt("  Enter Age          : ", age)) {
                if (cin.eof()) {
                    cout << "\n  Exiting... Goodbye!\n\n";
                    return 0;
                }
                break;
            }
            waitList.enqueue(id, name, age);
            break;
        }

        case 5:
            waitList.processNext();
            break;

        case 6:
            cout << "\n  === Waiting List ===\n";
            waitList.display();
            break;

        case 7: {
            if (history.isEmpty()) {
                cout << "  [!] Nothing to undo.\n";
                break;
            }

            char type[20], name[50];
            int id, age;
            history.pop(type, id, name, age);

            if (strcmp(type, "ADD") == 0) {
                if (records.deletePatient(id)) {
                    cout << "  [UNDO] ADD: Patient " << name << " removed.\n";
                } else {
                    cout << "  [!] Undo failed: patient not found.\n";
                }
            } else if (strcmp(type, "DELETE") == 0) {
                records.addPatient(id, name, age);
                cout << "  [UNDO] DELETE: Patient " << name << " restored.\n";
            }
            break;
        }

        case 8:
            cout << "\n  Exiting... Goodbye!\n\n";
            break;

        default:
            cout << "  [!] Invalid choice. Enter 1-8.\n";
        }

    } while (choice != 8);

    return 0;
}
