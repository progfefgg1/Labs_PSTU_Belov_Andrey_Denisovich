#include <iostream>
#include <cstdarg>

using namespace std;

int Min(int count, ...) 
{
    va_list args;
    va_start(args, count);
    
    int min_val = va_arg(args, int);
    for (int i = 1; i < count; ++i) 
    {
        int x = va_arg(args, int);
        if (x < min_val) min_val = x;
    }
    
    va_end(args);
    return min_val;
}

int main() 
{
    cout << "min(5, 4, 8, 1, 9, 3) = " << Min(5, 4, 8, 1, 9, 3) << endl;

    cout << "min(10, 15, 7, 22, 3, 18, 11, 6, 30, 2, 14) = " << Min(10, 15, 7, 22, 3, 18, 11, 6, 30, 2, 14) << endl;

    cout << "min(12, 5, 12, 8, 25, 3, 19, 7, 14, 1, 10, 6, 20) = " << Min(12, 5, 12, 8, 25, 3, 19, 7, 14, 1, 10, 6, 20) << endl;

    return 0;
}

