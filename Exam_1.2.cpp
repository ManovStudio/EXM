#include <iostream>
#include <ctime>
#include <cstdlib>
using namespace std;

int** createMatrix(int size);
void fillMatrix(int** matrix, int size);
void printMatrix(int** matrix, int size);
void deleteMatrix(int** matrix, int size);
int* createDiagonalArray(int** matrix, int size);
void sortArray(int arr[], int size);
void printArray(const int arr[], int size);

int main() {
    srand(time(0));
    int n;
    cout << "Введіть розмір квадратної матриці n: ";
    if (!(cin >> n) || n < 1) {
        cout << "Помилка: n має бути натуральним числом!";
        return 1;
    }

    int** matrix = createMatrix(n);
    fillMatrix(matrix, n);
    cout << "\nМатриця: "<< endl;
    printMatrix(matrix, n);

    int* diagonal = createDiagonalArray(matrix, n);
    cout << "\nЕлементи головної діагоналі: " << endl;
    printArray(diagonal, n);

    sortArray(diagonal, n);
    cout << "Масив за зростанням: " << endl;
    printArray(diagonal, n);

    delete[] diagonal;
    deleteMatrix(matrix, n);

    return 0;
}


int** createMatrix(int size) {
    int** matrix = new int*[size];
    for (int i = 0; i < size; i++) {
        matrix[i] = new int[size];
    }
    return matrix;
}

void fillMatrix(int** matrix, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            matrix[i][j] = rand() % 101 - 50;
        }
    }
}

void printMatrix(int** matrix, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            cout << matrix[i][j] << "\t ";
        }
        cout << endl;
    }
}

void deleteMatrix(int** matrix, int size) {
    for (int i = 0; i < size; i++) {
        delete[] matrix[i];
    }
    delete[] matrix;
}

int* createDiagonalArray(int** matrix, int size) {
    int* diagonal = new int[size];
    for (int i = 0; i < size; i++) {
        diagonal[i] = matrix[i][i];
    }
    return diagonal;
}

void sortArray(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void printArray(const int arr[], int size) {
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}