#include <iostream>
using namespace std;

int main() {
    setlocale(LC_ALL, ".65001");

    int n;
    cout << "Введите размер массива: ";
    cin >> n;

    int* arr = new int[n];
    cout << "Введите элементы массива:\n";
    for (int i = 0; i < n; i++) cin >> arr[i];

    int* result = new int[n];
    for (int i = 0; i < n; i++) {
        if (arr[i] % 2 == 0) { 
            if (i == 0 || i == n - 1) {
                result[i] = 0; 
            } else {
                result[i] = arr[i - 1] + arr[i + 1]; 
            }
        } else {
            result[i] = arr[i]; 
        }
    }

    cout << "\nРезультат:\n";
    for (int i = 0; i < n; i++) cout << result[i] << " ";
    cout << endl;

    delete[] arr;
    delete[] result;
    return 0;
}