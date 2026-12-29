#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
using namespace std;

int** createMatrix(int size);
void fillMatrix(int** matrix, int size);
void printMatrix(int** matrix, int size);
void deleteMatrix(int** matrix, int size);
int findMaxIndex(const int arr[], int size);
int findRowMaximus(int** matrix, int size, int values[], int rows[], int cols[]);
void printMaximus(const int values[], const int rows[], const int cols[], int count);
bool saveArray(const char fileName[], const int arr[], int size);

int main() {
    srand(time(0));

    int N;
    cout << "Введіть розмір матриці N: ";
    if (!(cin >> N) || N < 1) {
        cout << "Помилка: N має бути натуральним числом." << endl;
        return 1;
    }

    int ** B = createMatrix(N);
    fillMatrix(B, N);
    cout << "\nМатриця B: " << endl;
    printMatrix(B, N);

    int* maxArray = new int[N];
    int* rows = new int[N];
    int* cols = new int[N];
    int count = findRowMaximus(B, N, maxArray, rows, cols);

    if (count == 0) {
        cout << "\nНа головній діагоналі немає відʼємних елементів, файл не записано!" << endl;
    } else {
        cout << "\nНайбільші елементи рядків з відʼємним елементом на діагоналі:" << endl;
        printMaximus(maxArray, rows, cols, count);

        if (saveArray("result.txt", maxArray, count)) {
            cout << "Масив записано у файл result.txt" << endl;
        } else {
            cout << "Помилка: не вдалося записати файл." << endl;
        }
    }
    delete[] maxArray;
    delete[] rows;
    delete[] cols;
    deleteMatrix(B, N);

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

int findMaxIndex(const int arr[], int size) {
    int maxIndex = 0;
    for (int i = 1; i < size; i++) {
        if (arr[i] > arr[maxIndex]) {
            maxIndex = i;
        }
    }
    return maxIndex;
}

int findRowMaximus(int** matrix, int size, int values[], int rows[], int cols[]) {
    int count = 0;
    for (int i = 0; i < size; i++) {
        if (matrix[i][i] < 0) {
            int j = findMaxIndex(matrix[i], size);
            values[count] = matrix[i][j];
            rows[count] = i;
            cols[count] = j;
            count++;
        }
    }
    return count;
}

void printMaximus(const int values[], const int rows[], const int cols[], int count) {
    for (int i = 0; i < count; i++) {
        cout << "B[" << rows[i] << "][" << cols[i] << "] = " << values[i] << endl;
    }
}

bool saveArray(const char fileName[], const int arr[], int size) {
    ofstream file(fileName);
    if (!file) {
        return false;
    }
    for (int i = 0; i < size; i++) {
        file << arr[i] << " ";
    }
    file << endl;
    return file.good();
}