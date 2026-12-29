#include <iostream>
using namespace std;

int globalVar = 10;

void printGlobal() {
    cout << "В функції globalVar = " << globalVar << endl;
}

int main() {
    int localVar = 5;

    {
        int blockVar = 30;
        cout << "Всередені блока: " << globalVar << ", " << localVar << ", " << blockVar << endl;
    }

    printGlobal();

    cout << "Адрес globalVar (сегмент даних): " << &globalVar << endl;
    cout << "Адрес localVar (стек): " << &localVar << endl;
}

