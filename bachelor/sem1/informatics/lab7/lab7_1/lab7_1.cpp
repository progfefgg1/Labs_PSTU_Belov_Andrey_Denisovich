#include <iostream>
#include <Windows.h>
using namespace std;

struct Complex 
{
    double real;
    double imagine;
};

double subtract(double a, double b) 
{
    return a - b;
}

Complex subtract(Complex a, Complex b) 
{
    Complex result;
    result.real = a.real - b.real;
    result.imagine = a.imagine - b.imagine;
    return result;
}

int main() 
{
    SetConsoleOutputCP(CP_UTF8);

    double x, y;
    cout << "Введите вещественное число" << "\n" << "x : ";
    cin >> x;
    cout <<"y : ";
    cin >> y;

    cout << "Разность вещественных чисел: " << subtract(x, y) << "\n" << endl;

    Complex c1;
    Complex c2;
    cout << "Введите вещественную часть 1 комплексного числа : ";
    cin >> c1.real;
    cout << "Введите мнимую часть 1 комплексного числа : ";
    cin >> c1.imagine;
    cout << "Введите вещественную часть 2 комплексного числа : ";
    cin >> c2.real;
    cout << "Введите мнимую часть 2 комплексного числа : ";
    cin >> c2.imagine;

    Complex c3 = subtract(c1, c2);
    if (c3.imagine >= 0)
    {
        cout << "Разность комплексных чисел: " << c3.real << " + " << c3.imagine << "i" << endl;
    }
    else
    {
        cout << "Разность комплексных чисел: " << c3.real << " - " << c3.imagine * -1 << "i" << endl;
    }

    return 0;
}

