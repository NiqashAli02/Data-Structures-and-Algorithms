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

int linearSearch(const int arr[], int size, int target) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == target) {
            return i;
        }
    }
    return -1;
}

bool isSorted(const int arr[], int size) {
    for (int i = 1; i < size; i++) {
        if (arr[i] < arr[i - 1]) {
            return false;
        }
    }
    return true;
}

void sortArray(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int binarySearch(const int arr[], int size, int target) {
    int low = 0;
    int high = size - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] == target) {
            return mid;
        } else if (arr[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

int main() {
    int arr[CAPACITY];
    int size = 0;

    cout << "Enter number of elements (1 to " << CAPACITY << "): ";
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
        cout << "\n--- Array Searching Menu ---" << endl;
        cout << "1. Linear Search" << endl;
        cout << "2. Binary Search" << endl;
        cout << "3. Display array" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            int target;
            cout << "Enter element to search: ";
            cin >> target;
            int idx = linearSearch(arr, size, target);
            if (idx != -1) {
                cout << "Element found at index " << idx << "." << endl;
            } else {
                cout << "Element not found." << endl;
            }
        } else if (choice == 2) {
            if (!isSorted(arr, size)) {
                cout << "Array is not sorted. Sorting array for binary search..." << endl;
                sortArray(arr, size);
                displayArray(arr, size);
            }
            int target;
            cout << "Enter element to search: ";
            cin >> target;
            int idx = binarySearch(arr, size, target);
            if (idx != -1) {
                cout << "Element found at index " << idx << "." << endl;
            } else {
                cout << "Element not found." << endl;
            }
        } else if (choice == 3) {
            displayArray(arr, size);
        } else if (choice != 0) {
            cout << "Invalid choice." << endl;
        }
    } while (choice != 0);

    return 0;
}
