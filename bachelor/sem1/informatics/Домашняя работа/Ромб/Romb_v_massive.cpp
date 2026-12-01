// Ромб из единиц в матрице нулей (всё через арифметику указателей)
#include <iostream>
#include <cstdlib> // для abs
#include <clocale>
using namespace std;

int main()
{
    setlocale(LC_ALL, ".65001");

    int n;
    cout << "Введите размер матрицы (n): ";
    cin >> n;

    if (n <= 0)
    {
        cout << "Размер должен быть положительным числом." << endl;
        return 1;
    }

    // 1. Выделяем память под матрицу n x n
    int* matrix = new int[n * n];

    // Центр ромба и его "радиус" (расстояние в клетках)
    int center = (n - 1) / 2;
    int radius = (n - 1) / 2; // для нечётного n ромб получается симметричным

    // 2. Заполняем матрицу: 1 — внутри ромба, 0 — снаружи
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < n; ++j)
        {
            // Указатель на текущий элемент: matrix + i*n + j  ==  &matrix[i][j]
            int* cell = matrix + i * n + j;

            if (abs(i - center) + abs(j - center) <= radius)
                *cell = 1; // клетка внутри ромба
            else
                *cell = 0; // всё остальное
        }
    }

    // 3. Выводим результат
    cout << "\nРезультат:" << endl;
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < n; ++j)
        {
            cout << *(matrix + i * n + j) << " ";
        }
        cout << endl;
    }

    // 4. Освобождаем память
    delete[] matrix;
    matrix = nullptr;

    return 0;
}
