#include <iostream>
#include <vector>
#include <windows.h>

using namespace std;

void SaddlePoints(vector<vector<int>>& arrive, int row, int col)
{
    bool found = false;
    for (int i = 0; i < row; i++)
    {
        for (int j = 0; j < col; j++)
        {
            int val = arrive[i][j];

            bool isRowMin = true, isRowMax = true;
            for (int k = 0; k < col; k++)
            {   
                if (arrive[i][k] < val) isRowMin = false;
                if (arrive[i][k] > val) isRowMax = false;
            }

            bool isColMin = true, isColMax = true;
            for (int k = 0; k < row; k++)
            {
                if (arrive[k][j] < val) isColMin = false;
                if (arrive[k][j] > val) isColMax = false;
            }

            if ((isRowMin && isColMax) || (isRowMax && isColMin))
            {
                cout << "Седловая точка: (" << i + 1 << ", " << j + 1 << ") = " << val << endl;
                found = true;
            }
        }
    }
    if (!found) cout << "Седловых точек нет" << endl;
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);

    int n, m;
    cin >> n; // строки
    cin >> m; // столбцы
    
    vector<vector<int>> arrive(n, vector<int>(m, 0));

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            cout << "Ввод числа в позицию" << " Строка: " << i + 1 << " Столбец: " << j + 1 << endl;
            cin >> arrive[i][j];
        }
    }

    SaddlePoints(arrive, n, m);

    return 0;
}
