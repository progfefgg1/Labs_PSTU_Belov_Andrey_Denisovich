#include <iostream>
#include <cmath>
#include <Windows.h>

using namespace std;

typedef double (*Func)(double);

double f(double x)
{
    return 0.25 * x * x * x + x - 1.2502;
}

double df(double x)
{
    return 0.75 * x * x + 1.0;
}

double phi(double x)
{
    return x - 0.25 * f(x);
}

double half(Func func, double a, double b, double eps)
{
    int i = 0;

    while (fabs(b - a) > eps)
    {
        double c = (a + b) / 2;
        i++;

        cout << i << ") a=" << a << " b=" << b << " c=" << c << " f(c)=" << func(c) << endl;

        if (func(a) * func(c) <= 0)
            b = c;
        else
            a = c;
    }

    return (a + b) / 2;
}

double newton(Func func, Func deriv, double x, double eps)
{
    int i = 0;
    double x1 = x - func(x) / deriv(x);

    while (fabs(x1 - x) > eps)
    {
        i++;

        cout << i << ") x=" << x << " f(x)=" << func(x) << " x_next=" << x1 << endl;

        x = x1;
        x1 = x - func(x) / deriv(x);
    }

    return x1;
}

double iter(Func funcPhi, double x, double eps)
{
    int i = 0;
    double x1 = funcPhi(x);

    while (fabs(x1 - x) > eps)
    {
        i++;

        cout << i << ") x=" << x << " phi(x)=" << x1 << endl;

        x = x1;
        x1 = funcPhi(x);
    }

    return x1;
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);

    double eps = 0.0001;

    cout << "Метод половинного деления:\n";
    double r1 = half(f, 0, 2, eps);
    cout << "Root = " << r1 << "\n\n";

    cout << "Метод Ньютона:\n";
    double r2 = newton(f, df, 2.0, eps);
    cout << "Root = " << r2 << "\n\n";

    cout << "Метод простой итерации:\n";
    double r3 = iter(phi, 1.0, eps);
    cout << "Root = " << r3 << "\n";

    return 0;
}   