#include <iostream>

using namespace std;

struct Node {
    int data;
    Node* next;

    Node(int val) : data(val), next(nullptr) {}
};

class SingleLinkedList {
private:
    Node* head;

public:
    SingleLinkedList() : head(nullptr) {}

    ~SingleLinkedList() {
        Node* curr = head;
        while (curr != nullptr) {
            Node* nextNode = curr->next;
            delete curr;
            curr = nextNode;
        }
    }

    void insertAtBeginning(int val) {
        Node* newNode = new Node(val);
        newNode->next = head;
        head = newNode;
    }

    void insertAtEnd(int val) {
        Node* newNode = new Node(val);
        if (head == nullptr) {
            head = newNode;
            return;
        }
        Node* curr = head;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = newNode;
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

        Node* newNode = new Node(val);
        newNode->next = curr->next;
        curr->next = newNode;
        return true;
    }

    bool deleteFromBeginning() {
        if (head == nullptr) {
            cout << "List is empty." << endl;
            return false;
        }
        Node* temp = head;
        head = head->next;
        delete temp;
        return true;
    }

    bool deleteFromEnd() {
        if (head == nullptr) {
            cout << "List is empty." << endl;
            return false;
        }
        if (head->next == nullptr) {
            delete head;
            head = nullptr;
            return true;
        }
        Node* curr = head;
        while (curr->next->next != nullptr) {
            curr = curr->next;
        }
        delete curr->next;
        curr->next = nullptr;
        return true;
    }

    bool deleteByValue(int val) {
        if (head == nullptr) {
            cout << "List is empty." << endl;
            return false;
        }
        if (head->data == val) {
            return deleteFromBeginning();
        }
        Node* curr = head;
        while (curr->next != nullptr && curr->next->data != val) {
            curr = curr->next;
        }
        if (curr->next == nullptr) {
            cout << "Value not found." << endl;
            return false;
        }
        Node* temp = curr->next;
        curr->next = temp->next;
        delete temp;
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

    void display() const {
        if (head == nullptr) {
            cout << "List is empty." << endl;
            return;
        }
        cout << "List: ";
        Node* curr = head;
        while (curr != nullptr) {
            cout << curr->data << " -> ";
            curr = curr->next;
        }
        cout << "NULL" << endl;
    }
};

int main() {
    SingleLinkedList sll;
    int choice;

    do {
        cout << "\n--- Single Linked List Menu ---" << endl;
        cout << "1. Insert at beginning" << endl;
        cout << "2. Insert at end" << endl;
        cout << "3. Insert at position" << endl;
        cout << "4. Delete from beginning" << endl;
        cout << "5. Delete from end" << endl;
        cout << "6. Delete by value" << endl;
        cout << "7. Search value" << endl;
        cout << "8. Display list" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            int val;
            cout << "Enter value: ";
            cin >> val;
            sll.insertAtBeginning(val);
            sll.display();
        } else if (choice == 2) {
            int val;
            cout << "Enter value: ";
            cin >> val;
            sll.insertAtEnd(val);
            sll.display();
        } else if (choice == 3) {
            int pos, val;
            cout << "Enter position (0-based): ";
            cin >> pos;
            cout << "Enter value: ";
            cin >> val;
            if (sll.insertAtPosition(pos, val)) {
                sll.display();
            }
        } else if (choice == 4) {
            if (sll.deleteFromBeginning()) {
                cout << "Deleted from beginning." << endl;
                sll.display();
            }
        } else if (choice == 5) {
            if (sll.deleteFromEnd()) {
                cout << "Deleted from end." << endl;
                sll.display();
            }
        } else if (choice == 6) {
            int val;
            cout << "Enter value to delete: ";
            cin >> val;
            if (sll.deleteByValue(val)) {
                cout << "Deleted successfully." << endl;
                sll.display();
            }
        } else if (choice == 7) {
            int val;
            cout << "Enter value to search: ";
            cin >> val;
            int idx = sll.search(val);
            if (idx != -1) {
                cout << "Found at position " << idx << "." << endl;
            } else {
                cout << "Value not found." << endl;
            }
        } else if (choice == 8) {
            sll.display();
        } else if (choice != 0) {
            cout << "Invalid choice." << endl;
        }
    } while (choice != 0);

    return 0;
}
