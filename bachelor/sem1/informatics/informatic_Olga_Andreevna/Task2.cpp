#include <iostream>
#include <Windows.h>

using namespace std;

int main()
{
    SetConsoleOutputCP(CP_UTF8);

    const int n = 5;
    int A[n] = {1, 2, 3, 4, 5};
    
    bool F = false; 
    int i = 0;

    while (i < n - 1 && !F)
    {
        if (A[i] >= A[i + 1]) F = true; 
        i++;
    }

    if (!F) cout << "Отсортировано" << endl;
    else cout << "Не отсортировано" << endl;

    return 0;
}