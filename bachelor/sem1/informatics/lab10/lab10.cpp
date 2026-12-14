#include <iostream>
#include <cstdlib>
#include <ctime>
#include <Windows.h>

using namespace std;

int** make_matr(int n, int m) 
{
    int** a = new int*[n];
    for (int i = 0; i < n; i++) 
    {
        a[i] = new int[m];
        for (int j = 0; j < m; j++)
            a[i][j] = rand() % 10;
    }
    return a;
}

void print_matr(int** a, int n, int m) 
{
    if (n == 0 || a == nullptr) 
    {
        cout << "Матрица пуста.\n";
        return;
    }

    for (int i = 0; i < n; i++) 
    {
        for (int j = 0; j < m; j++) cout << a[i][j] << " ";
        cout << endl;
    }
}

int** delete_row(int** a, int& n, int m, int k) 
{
    if (k < 0 || k >= n) 
    {
        cout << "Неверный номер строки. Матрица не изменена.\n";
        return a;
    }

    int newN = n - 1;

    if (newN == 0) 
    {
        for (int i = 0; i < n; i++) delete[] a[i];
        delete[] a;

        n = 0;
        return nullptr;
    }

    int** b = new int*[newN];

    for (int i = 0, i2 = 0; i < n; i++) 
    {
        if (i == k) continue;

        b[i2] = new int[m];
        for (int j = 0; j < m; j++) b[i2][j] = a[i][j];
        i2++;
    }

    for (int i = 0; i < n; i++) delete[] a[i];
    delete[] a;

    n = newN;
    return b;
}

void free_matr(int** a, int n) 
{
    if (a == nullptr) return;

    for (int i = 0; i < n; i++) delete[] a[i];
    delete[] a;
}

int main() 
{
    SetConsoleOutputCP(CP_UTF8);

    srand(time(0));

    int n, m;
    cout << "Введите количество строк: ";
    cin >> n;
    cout << "Введите количество столбцов: ";
    cin >> m;

    if (n <= 0 || m <= 0) 
    {
        cout << "Размеры должны быть положительными.\n";
        return 1;
    }

    int** a = make_matr(n, m);

    cout << "\nИсходная матрица:\n";
    print_matr(a, n, m);

    int k;
    cout << "\nВведите номер удаляемой строки (1.." << n << "): ";
    cin >> k;

    a = delete_row(a, n, m, k - 1);

    cout << "\nМатрица после удаления строки:\n";
    print_matr(a, n, m);

    free_matr(a, n);

    return 0;
}