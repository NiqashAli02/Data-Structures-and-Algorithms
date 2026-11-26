#include <iostream>

using namespace std;

const int CAPACITY = 100;

void displayArray(const int arr[], int size) {
    if (size == 0) {
        cout << "Array is empty." << endl;
        return;
    }
    cout << "Array: ";
    for (int i = 0; i < size; i++) {
        cout << arr[i];
        if (i < size - 1) {
            cout << " ";
        }
    }
    cout << endl;
}

bool insertAt(int arr[], int& size, int index, int value) {
    if (size >= CAPACITY) {
        cout << "Array is full. Cannot insert." << endl;
        return false;
    }
    if (index < 0 || index > size) {
        cout << "Invalid index. Valid range is 0 to " << size << "." << endl;
        return false;
    }
    for (int i = size; i > index; i--) {
        arr[i] = arr[i - 1];
    }
    arr[index] = value;
    size++;
    return true;
}

int main() {
    int arr[CAPACITY];
    int size = 0;

    cout << "Enter initial number of elements (0 to " << CAPACITY << "): ";
    cin >> size;

    if (size < 0 || size > CAPACITY) {
        cout << "Invalid size." << endl;
        return 1;
    }

    if (size > 0) {
        cout << "Enter " << size << " elements:" << endl;
        for (int i = 0; i < size; i++) {
            cin >> arr[i];
        }
    }

    int choice;
    do {
        cout << "\n--- Array Insertion Menu ---" << endl;
        cout << "1. Insert at beginning" << endl;
        cout << "2. Insert at end" << endl;
        cout << "3. Insert at specific index" << endl;
        cout << "4. Display array" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            int value;
            cout << "Enter value to insert: ";
            cin >> value;
            if (insertAt(arr, size, 0, value)) {
                cout << "Inserted successfully." << endl;
                displayArray(arr, size);
            }
        } else if (choice == 2) {
            int value;
            cout << "Enter value to insert: ";
            cin >> value;
            if (insertAt(arr, size, size, value)) {
                cout << "Inserted successfully." << endl;
                displayArray(arr, size);
            }
        } else if (choice == 3) {
            int index, value;
            cout << "Enter index (0 to " << size << "): ";
            cin >> index;
            cout << "Enter value to insert: ";
            cin >> value;
            if (insertAt(arr, size, index, value)) {
                cout << "Inserted successfully." << endl;
                displayArray(arr, size);
            }
        } else if (choice == 4) {
            displayArray(arr, size);
        } else if (choice != 0) {
            cout << "Invalid choice." << endl;
        }
    } while (choice != 0);

    return 0;
}
