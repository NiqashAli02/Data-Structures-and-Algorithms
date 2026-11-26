#include <iostream>

using namespace std;

struct Node {
    int data;
    Node* prev;
    Node* next;

    Node(int val) : data(val), prev(nullptr), next(nullptr) {}
};

class DoublyLinkedList {
private:
    Node* head;
    Node* tail;

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr) {}

    ~DoublyLinkedList() {
        Node* curr = head;
        while (curr != nullptr) {
            Node* nextNode = curr->next;
            delete curr;
            curr = nextNode;
        }
    }

    void insertAtBeginning(int val) {
        Node* newNode = new Node(val);
        if (head == nullptr) {
            head = tail = newNode;
        } else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
    }

    void insertAtEnd(int val) {
        Node* newNode = new Node(val);
        if (tail == nullptr) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
    }

    bool insertAtPosition(int pos, int val) {
        if (pos < 0) {
            cout << "Invalid position." << endl;
            return false;
        }
        if (pos == 0) {
            insertAtBeginning(val);
            return true;
        }

        Node* curr = head;
        for (int i = 0; i < pos - 1 && curr != nullptr; i++) {
            curr = curr->next;
        }

        if (curr == nullptr) {
            cout << "Position out of range." << endl;
            return false;
        }

        if (curr == tail) {
            insertAtEnd(val);
            return true;
        }

        Node* newNode = new Node(val);
        newNode->next = curr->next;
        newNode->prev = curr;
        curr->next->prev = newNode;
        curr->next = newNode;
        return true;
    }

    bool deleteFromBeginning() {
        if (head == nullptr) {
            cout << "List is empty." << endl;
            return false;
        }
        Node* temp = head;
        if (head == tail) {
            head = tail = nullptr;
        } else {
            head = head->next;
            head->prev = nullptr;
        }
        delete temp;
        return true;
    }

    bool deleteFromEnd() {
        if (tail == nullptr) {
            cout << "List is empty." << endl;
            return false;
        }
        Node* temp = tail;
        if (head == tail) {
            head = tail = nullptr;
        } else {
            tail = tail->prev;
            tail->next = nullptr;
        }
        delete temp;
        return true;
    }

    bool deleteByValue(int val) {
        Node* curr = head;
        while (curr != nullptr && curr->data != val) {
            curr = curr->next;
        }
        if (curr == nullptr) {
            cout << "Value not found." << endl;
            return false;
        }
        if (curr == head) {
            return deleteFromBeginning();
        }
        if (curr == tail) {
            return deleteFromEnd();
        }
        curr->prev->next = curr->next;
        curr->next->prev = curr->prev;
        delete curr;
        return true;
    }

    int search(int val) const {
        Node* curr = head;
        int index = 0;
        while (curr != nullptr) {
            if (curr->data == val) {
                return index;
            }
            curr = curr->next;
            index++;
        }
        return -1;
    }

    void displayForward() const {
        if (head == nullptr) {
            cout << "List is empty." << endl;
            return;
        }
        cout << "Forward: NULL <-> ";
        Node* curr = head;
        while (curr != nullptr) {
            cout << curr->data << " <-> ";
            curr = curr->next;
        }
        cout << "NULL" << endl;
    }

    void displayBackward() const {
        if (tail == nullptr) {
            cout << "List is empty." << endl;
            return;
        }
        cout << "Backward: NULL <-> ";
        Node* curr = tail;
        while (curr != nullptr) {
            cout << curr->data << " <-> ";
            curr = curr->prev;
        }
        cout << "NULL" << endl;
    }
};

int main() {
    DoublyLinkedList dll;
    int choice;

    do {
        cout << "\n--- Doubly Linked List Menu ---" << endl;
        cout << "1. Insert at beginning" << endl;
        cout << "2. Insert at end" << endl;
        cout << "3. Insert at position" << endl;
        cout << "4. Delete from beginning" << endl;
        cout << "5. Delete from end" << endl;
        cout << "6. Delete by value" << endl;
        cout << "7. Search value" << endl;
        cout << "8. Display forward" << endl;
        cout << "9. Display backward" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            int val;
            cout << "Enter value: ";
            cin >> val;
            dll.insertAtBeginning(val);
            dll.displayForward();
        } else if (choice == 2) {
            int val;
            cout << "Enter value: ";
            cin >> val;
            dll.insertAtEnd(val);
            dll.displayForward();
        } else if (choice == 3) {
            int pos, val;
            cout << "Enter position (0-based): ";
            cin >> pos;
            cout << "Enter value: ";
            cin >> val;
            if (dll.insertAtPosition(pos, val)) {
                dll.displayForward();
            }
        } else if (choice == 4) {
            if (dll.deleteFromBeginning()) {
                cout << "Deleted from beginning." << endl;
                dll.displayForward();
            }
        } else if (choice == 5) {
            if (dll.deleteFromEnd()) {
                cout << "Deleted from end." << endl;
                dll.displayForward();
            }
        } else if (choice == 6) {
            int val;
            cout << "Enter value to delete: ";
            cin >> val;
            if (dll.deleteByValue(val)) {
                cout << "Deleted successfully." << endl;
                dll.displayForward();
            }
        } else if (choice == 7) {
            int val;
            cout << "Enter value to search: ";
            cin >> val;
            int idx = dll.search(val);
            if (idx != -1) {
                cout << "Found at position " << idx << "." << endl;
            } else {
                cout << "Value not found." << endl;
            }
        } else if (choice == 8) {
            dll.displayForward();
        } else if (choice == 9) {
            dll.displayBackward();
        } else if (choice != 0) {
            cout << "Invalid choice." << endl;
        }
    } while (choice != 0);

    return 0;
}
