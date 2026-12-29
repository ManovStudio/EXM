#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>

using namespace std;

int** createMatrix(int size);
void fillMatrix(int** matrix, int size);
void printMatrix(int** matrix, int size);
void deleteMatrix(int** matrix, int size);
int* createSumArray(int** matrix, int size);
int* createDiagonalArray(int** matrix, int size);
int* insertElement(const int arr[], int size, int position, int value);
void swapElements(int arr[], int first, int second);
void sortArray(int arr[], int size);
void moveEvenFirst(int arr[], int size);
void printArray(ostream& out, const char title[], const int arr[], int size);
bool saveArrays(const char fileName[], const int B[], const int C[], const int newB[], int size);

int main() {
    srand(time(0));

    int N;
    cout << "Введіть розмір матриці N: ";
    if (!(cin >> N) || N < 1) {
        cout << "Помилка: N має бути натуральним числом." << endl;
        return 1;
    }

    int k;
    cout << "Введіть позицію k для нового елемента (від 1 до " << N + 1 << "): ";
    if (!(cin >> k) || k < 1 || k > N + 1) {
        cout << "Помилка: k має бути від 1 до " << N + 1 << "." << endl;
        return 1;
    }

    int value;
    cout << "Введіть значення нового елемента: ";
    if (!(cin >> value)) {
        cout << "Помилка: потрібно ввести ціле число." << endl;
        return 1;
    }

    int** A = createMatrix(N);
    fillMatrix(A, N);
    cout << "\nМатриця A:" << endl;
    printMatrix(A, N);

    int* B = createSumArray(A, N);
    printArray(cout, "\nМасив B (суми додатних елементів стовпців):", B, N);
    sortArray(B, N);
    printArray(cout, "Масив B за зростанням:", B, N);

    int* C = createDiagonalArray(A, N);
    printArray(cout, "\nМасив C (побічна діагональ):", C, N);
    moveEvenFirst(C, N);
    printArray(cout, "Масив C (спочатку парні, далі непарні):", C, N);

    int* newB = insertElement(B, N, k, value);
    printArray(cout, "\nМасив B з новим елементом:", newB, N + 1);

    if (saveArrays("result4.txt", B, C, newB, N)) {
        cout << "\nМасиви записано у файл result4.txt" << endl;
    } else {
        cout << "\nПомилка: не вдалося записати файл." << endl;
    }

    delete[] B;
    delete[] C;
    delete[] newB;
    deleteMatrix(A, N);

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
            cout << matrix[i][j] << "\t";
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

int* createSumArray(int** matrix, int size) {
    int* sums = new int[size];
    for (int j = 0; j < size; j++) {
        sums[j] = 0;
        for (int i = 0; i < size; i++) {
            if (matrix[i][j] > 0) {
                sums[j] += matrix[i][j];
            }
        }
    }
    return sums;
}

int* createDiagonalArray(int** matrix, int size) {
    int* diagonal = new int[size];
    for (int i = 0; i < size; i++) {
        diagonal[i] = matrix[i][size - 1 - i];
    }
    return diagonal;
}

int* insertElement(const int arr[], int size, int position, int value) {
    int* newArr = new int[size + 1];
    int index = position - 1;
    for (int i = 0; i < index; i++) {
        newArr[i] = arr[i];
    }
    newArr[index] = value;
    for (int i = index; i < size; i++) {
        newArr[i + 1] = arr[i];
    }
    return newArr;
}

void swapElements(int arr[], int first, int second) {
    int temp = arr[first];
    arr[first] = arr[second];
    arr[second] = temp;
}

void sortArray(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                swapElements(arr, j, j + 1);
            }
        }
    }
}

void moveEvenFirst(int arr[], int size) {
    int evenCount = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i] % 2 == 0) {
            swapElements(arr, i, evenCount);
            evenCount++;
        }
    }
}

void printArray(ostream& out, const char title[], const int arr[], int size) {
    out << title << endl;
    for (int i = 0; i < size; i++) {
        out << arr[i] << " ";
    }
    out << endl;
}

bool saveArrays(const char fileName[], const int B[], const int C[], const int newB[], int size) {
    ofstream file(fileName);
    if (!file) {
        return false;
    }
    printArray(file, "Масив B:", B, size);
    printArray(file, "Масив C:", C, size);
    printArray(file, "Масив B з новим елементом:", newB, size + 1);
    return file.good();
}
