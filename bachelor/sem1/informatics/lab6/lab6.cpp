#include <iostream>
#include <string.h>
#include <windows.h>

using namespace std;

bool is_letter(char c)
{
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

bool is_digit(char c)
{
    return c >= '0' && c <= '9';
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);

    char s[256];
    char res[256];
    int i, k = 0;
    bool has_dot = false;

    cout << "Введите строку: ";
    cin.getline(s, 256);

    if (strchr(s, '.') != NULL) has_dot = true;

    for (i = 0; s[i] != '\0' && s[i] != '.'; i++)
    {
        if (is_letter(s[i]))
        {
            res[k++] = s[i];
        }
    }

    for (i = 0; s[i] != '\0' && s[i] != '.'; i++)
    {
        if (is_digit(s[i]))
        {
            res[k++] = s[i];
        }
    }

    if (has_dot)
    {
        res[k++] = '.';
    }

    res[k] = '\0';

    cout << "Результат: " << res << endl;

    return 0;
}

