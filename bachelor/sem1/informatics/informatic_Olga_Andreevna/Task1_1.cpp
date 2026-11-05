#include <iostream>
#include <iomanip>
#include <string>
#include <Windows.h>

using namespace std;

int main() 
{
    SetConsoleOutputCP(CP_UTF8);

    int matrix[3][3] = {{5, 12, 3}, {40, 100, 6}, {7, 8, 900}};

    int max_width = 0;
    for (const auto& row : matrix) 
    {
        for (int num : row) 
        {
            int current_length = to_string(num).length();
            if (current_length > max_width) 
            {
                max_width = current_length;
            }
        }
    }

    cout << "Матрица и суммы её строк:" << endl;

    for (const auto& row : matrix) 
    {
        int row_sum = 0; 
        
        for (int num : row) 
        {
            cout << setw(max_width) << num << "  ";

            row_sum += num;
        }
        
        cout << "| Сумма: " << row_sum << endl;
    }

    return 0;
}