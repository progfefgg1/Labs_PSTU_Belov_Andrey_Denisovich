#include <iostream>
#include <Windows.h>

using namespace std;

int main()
{
    SetConsoleOutputCP(CP_UTF8);

    const int n = 10;
    int A[n];

    cout << "Введите 10 чисел: ";
    for (int i = 0; i < n; i++) cin >> A[i];

    int minVal = A[0], maxVal = A[0];
    int minIdx = 0, maxIdx = 0;

    for (int i = 0; i < n; i++)
    {
        if (A[i] < minVal) { minVal = A[i]; minIdx = i; }
        if (A[i] > maxVal) { maxVal = A[i]; maxIdx = i; }
    }

    int countMin = 0, countMax = 0;
    for (int i = 0; i < n; i++)
    {
        if (A[i] == minVal) countMin++;
        if (A[i] == maxVal) countMax++;
    }

    cout << "Min: " << minVal << " | Idx: " << minIdx << " | Count: " << countMin << endl;
    cout << "Max: " << maxVal << " | Idx: " << maxIdx << " | Count: " << countMax << endl;

    return 0;
}