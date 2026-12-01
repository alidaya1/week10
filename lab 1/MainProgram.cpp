#include "functions.hpp"
#include <stdexcept>

// Q1 - Sum of array
int sumArray(const int arr[], int n) {
    int sum = 0;

    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }

    return sum;
}

// Q2 - Find maximum
int findMax(const int arr[], int n) {
    int max = arr[0];

    for (int i = 1; i < n; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }

    return max;
}

// Q3 - Reverse array
void reverseArray(int arr[], int n) {
    int left = 0;
    int right = n - 1;

    while (left < right) {
        int temp = arr[right];
        arr[right] = arr[left];
        arr[left] = temp;

        left++;
        right--;
    }
}

// Q4 - Check if array is sorted
bool isSorted(const int arr[], int n) {
    for (int i = 1; i < n; i++) {
        if (arr[i] < arr[i - 1]) {
            return false;
        }
    }

    return true;
}

// Q5 - Count elements greater than average
int countGreaterThanAverage(const int arr[], int n) {
    if (n == 0) {
        return 0;
    }

    int sum = sumArray(arr, n);
    double average = (double)sum / n;

    int count = 0;

    for (int i = 0; i < n; i++) {
        if (arr[i] > average) {
            count++;
        }
    }

    return count;
}
