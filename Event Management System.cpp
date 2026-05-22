#include <iostream>
#include <string>
#define nullptr 0

using namespace std;

    // Structure Definition for Event Node
	struct Node {
    int eventID;
    string eventName;
    string eventDate;
    Node* next;
};

class EventManagement {
private:
    Node* head;

public:
    EventManagement() : head(nullptr) {}

    // Function to create a new node
    Node* createNode(int id, const string& name, const string& date) {
        Node* newNode = new Node();
        newNode->eventID = id;
        newNode->eventName = name;
        newNode->eventDate = date;
        newNode->next = nullptr;
        return newNode;
    }

    // Insertion at the beginning
    void insert_begin(int id, const string& name, const string& date) {
        Node* newNode = createNode(id, name, date);
        newNode->next = head;
        head = newNode;
        cout << "Event inserted at the beginning.\n";
    }

    // Insertion at the end
    void insert_end(int id, const string& name, const string& date) {
        Node* newNode = createNode(id, name, date);
        if (head == nullptr) {
            head = newNode;
        } else {
            Node* temp = head;
            while (temp->next != nullptr) {
                temp = temp->next;
            }
            temp->next = newNode;
        }
        cout << "Event inserted at the end.\n";
    }

    // Insertion at a specific position
    void insert_at(int id, const string& name, const string& date, int position) {
        if (position < 1) {
            cout << "Invalid position!\n";
            return;
        }

        if (position == 1) {
            insert_begin(id, name, date);
            return;
        }

        Node* newNode = createNode(id, name, date);
        Node* temp = head;
        for (int i = 1; i < position - 1 && temp != nullptr; ++i) {
            temp = temp->next;
        }

        if (temp == nullptr) {
            cout << "Position out of range.\n";
            delete newNode;
        } else {
            newNode->next = temp->next;
            temp->next = newNode;
            cout << "Event inserted at position " << position << ".\n";
        }
    }

    // Deletion from the beginning
    void delete_begin() {
        if (head == nullptr) {
            cout << "List is empty.\n";
            return;
        }
        Node* temp = head;
        head = head->next;
        delete temp;
        cout << "Event deleted from the beginning.\n";
    }

    // Deletion from the end
    void delete_end() {
        if (head == nullptr) {
            cout << "List is empty.\n";
            return;
        }

        if (head->next == nullptr) {
            delete head;
            head = nullptr;
            cout << "Event deleted from the end.\n";
            return;
        }

        Node* temp = head;
        while (temp->next->next != nullptr) {
            temp = temp->next;
        }
        delete temp->next;
        temp->next = nullptr;
        cout << "Event deleted from the end.\n";
    }

    // Deletion by position
    void delete_at(int position) {
        if (head == nullptr || position < 1) {
            cout << "Invalid operation.\n";
            return;
        }

        if (position == 1) {
            delete_begin();
            return;
        }

        Node* temp = head;
        for (int i = 1; i < position - 1 && temp != nullptr; ++i) {
            temp = temp->next;
        }

        if (temp == nullptr || temp->next == nullptr) {
            cout << "Position out of range.\n";
        } else {
            Node* toDelete = temp->next;
            temp->next = toDelete->next;
            delete toDelete;
            cout << "Event deleted at position " << position << ".\n";
        }
    }

    // Search by event ID
    Node* search(int id) {
        Node* temp = head;
        while (temp != nullptr) {
            if (temp->eventID == id) {
                return temp;
            }
            temp = temp->next;
        }
        return nullptr;
    }

    // Display all events
    void display() {
        if (head == nullptr) {
            cout << "No events to display.\n";
            return;
        }
        Node* temp = head;
        while (temp != nullptr) {
            cout << "ID: " << temp->eventID << ", Name: " << temp->eventName << ", Date: " << temp->eventDate << "\n";
            temp = temp->next;
        }
    }

    ~EventManagement() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

int main() {
    EventManagement em;
    int choice, id, position;
    string name, date;

    do {
        cout << "-------------------------";
        cout << "\nEvent Management System\n";
        cout << "-------------------------\n";
        cout << "1. Insert Event at Beginning\n";
        cout << "2. Insert Event at End\n";
        cout << "3. Insert Event at Position\n";
        cout << "4. Delete Event from Beginning\n";
        cout << "5. Delete Event from End\n";
        cout << "6. Delete Event at Position\n";
        cout << "7. Search Event by ID\n";
        cout << "8. Display All Events\n";
        cout << "9. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter Event ID: ";
                cin >> id;
                cin.ignore();
                cout << "Enter Event Name: ";
                getline(cin, name);
                cout << "Enter Event Date: ";
                getline(cin, date);
                em.insert_begin(id, name, date);
                break;
            case 2:
                cout << "Enter Event ID: ";
                cin >> id;
                cin.ignore();
                cout << "Enter Event Name: ";
                getline(cin, name);
                cout << "Enter Event Date: ";
                getline(cin, date);
                em.insert_end(id, name, date);
                break;
            case 3:
                cout << "Enter Event ID: ";
                cin >> id;
                cin.ignore();
                cout << "Enter Event Name: ";
                getline(cin, name);
                cout << "Enter Event Date: ";
                getline(cin, date);
                cout << "Enter Position: ";
                cin >> position;
                em.insert_at(id, name, date, position);
                break;
            case 4:
                em.delete_begin();
                break;
            case 5:
                em.delete_end();
                break;
            case 6:
                cout << "Enter Position: ";
                cin >> position;
                em.delete_at(position);
                break;
            case 7:
                cout << "Enter Event ID to Search: ";
                cin >> id;
                if (Node* result = em.search(id)) {
                    cout << "Event Found: ID: " << result->eventID << ", Name: " << result->eventName << ", Date: " << result->eventDate << "\n";
                } else {
                    cout << "Event not found.\n";
                }
                break;
            case 8:
                em.display();
                break;
            case 9:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 9);

    return 0;
}

