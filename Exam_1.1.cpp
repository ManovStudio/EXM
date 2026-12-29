#include <iostream>
#include <ctime>
#include <cstdlib>
using namespace std;

double calculateSum(int n);
void fillArray(int arr[], int size);
void printArray(const int arr[], int size);
int findMaxIndex(const int arr[], int size);
int findMinIndex(const int arr[], int size);
void swapElements(int arr[], int first, int second);

int main() {
    srand(time(0));

    int n;

    cout << "Введіть натуральне число n: ";
    if (!(cin >> n) || n < 1) {
        cout << "Помилка: n має бути натуральним числом!";
        return 1;
    }
    cout << "Сума дорівнює: " << calculateSum(n) << endl;

    const int size = 10;
    int Numbers[size];

    fillArray(Numbers, size);
    cout << "\nПочатковий масив: " << endl;
    printArray(Numbers, size);

    int maxIndex = findMaxIndex(Numbers, size);
    int minIndex = findMinIndex(Numbers, size);
    cout << "Максимальний елемент: " << Numbers[maxIndex] << endl;
    cout << "Мінімальний елемень: " << Numbers[minIndex] << endl;

    swapElements(Numbers, maxIndex, minIndex);
    cout << "Масив після обміну: " << endl;
    printArray(Numbers, size);

    return 0;

}


double calculateSum(int n) {
    double sum = 0;
    for (int k = 1; k <= n; k++) {
        double bracket = 2.0 * k +1;
        sum += 1.0 / (k * bracket * bracket);
    }
    return sum;
}

void fillArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 101 - 50;
    }
}

void printArray(const int arr[], int size) {
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

int findMaxIndex(const int arr[], int size) {
    int maxIndex = 0;
    for (int i = 1; i < size; i++) {
        if (arr[i] > arr[maxIndex]) {
            maxIndex = i;
        }
    }
    return maxIndex;
}

int findMinIndex(const int arr[], int size) {
    int minIndex = 0;
    for (int i = 1; i < size; i++) {
        if (arr[i] < arr[minIndex]) {
            minIndex = i;
        }
    }
    return minIndex;
}

void swapElements(int arr[], int first, int second) {
    int temp = arr[first];
    arr[first] = arr[second];
    arr[second] = temp;
}