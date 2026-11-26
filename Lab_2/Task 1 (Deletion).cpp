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

bool deleteAt(int arr[], int& size, int index) {
    if (size == 0) {
        cout << "Array is empty. Cannot delete." << endl;
        return false;
    }
    if (index < 0 || index >= size) {
        cout << "Invalid index. Valid range is 0 to " << (size - 1) << "." << endl;
        return false;
    }
    for (int i = index; i < size - 1; i++) {
        arr[i] = arr[i + 1];
    }
    size--;
    return true;
}

int findIndex(const int arr[], int size, int value) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == value) {
            return i;
        }
    }
    return -1;
}

int main() {
    int arr[CAPACITY];
    int size = 0;

    cout << "Enter initial number of elements (1 to " << CAPACITY << "): ";
    cin >> size;

    if (size < 1 || size > CAPACITY) {
        cout << "Invalid size." << endl;
        return 1;
    }

    cout << "Enter " << size << " elements:" << endl;
    for (int i = 0; i < size; i++) {
        cin >> arr[i];
    }

    int choice;
    do {
        cout << "\n--- Array Deletion Menu ---" << endl;
        cout << "1. Delete from beginning" << endl;
        cout << "2. Delete from end" << endl;
        cout << "3. Delete at specific index" << endl;
        cout << "4. Delete by value" << endl;
        cout << "5. Display array" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            if (deleteAt(arr, size, 0)) {
                cout << "Deleted successfully." << endl;
                displayArray(arr, size);
            }
        } else if (choice == 2) {
            if (deleteAt(arr, size, size - 1)) {
                cout << "Deleted successfully." << endl;
                displayArray(arr, size);
            }
        } else if (choice == 3) {
            if (size == 0) {
                cout << "Array is empty. Cannot delete." << endl;
                continue;
            }
            int index;
            cout << "Enter index (0 to " << (size - 1) << "): ";
            cin >> index;
            if (deleteAt(arr, size, index)) {
                cout << "Deleted successfully." << endl;
                displayArray(arr, size);
            }
        } else if (choice == 4) {
            int value;
            cout << "Enter value to delete: ";
            cin >> value;
            int index = findIndex(arr, size, value);
            if (index == -1) {
                cout << "Value not found in array." << endl;
            } else if (deleteAt(arr, size, index)) {
                cout << "Deleted successfully." << endl;
                displayArray(arr, size);
            }
        } else if (choice == 5) {
            displayArray(arr, size);
        } else if (choice != 0) {
            cout << "Invalid choice." << endl;
        }
    } while (choice != 0);

    return 0;
}
