#include <iostream>
#include <stdio.h>
#include <windows.h>
#include <algorithm>

using namespace std;

int main()
{
    SetConsoleOutputCP(CP_UTF8);

    const string consonants = "бвгджзйклмнпрстфхцчшщБВГДЖЗЙКЛМНПРСТФХЦЧШЩ"; // Я СДЕЛАЛ КОД ТОЛЬКО ПОД РУССКИЕ БУКВЫ СТРОЧНЫЕ И ЗАГЛАВНЫЕ

    FILE *in = fopen("in.txt", "rb");
    if (!in)
    {
        cout << "Ошибка чтения файла";
    }

    FILE *out = fopen("out.txt", "w+b");
    if (!out)
    {
        cout << "Ошибка чтения файла";
    }

    int N, K;
    char buf[256];
    int i = 1;
    int count = 0;

    cout << "Введит с какой и по какую строку хотите посчитать количество согласных ( N, K )\n";
    cin >> N >> K;
    if (K < N)
    {
        cout << "K меньше чем N\n";
    }
    else
    {
        while (fgets(buf, sizeof(buf), in) != NULL)
        {
            if (i >= N && i <= K)
            {
                fputs(buf, out);
            }
            i++;
        }

        rewind(out); 

        while (fgets(buf, sizeof(buf), out) != NULL)
        {
            for (int j = 0; buf[j] != '\0';)
            {
                if ((unsigned char)buf[j] >= 128 && buf[j + 1] != '\0') 
                {
                    string letter = { buf[j], buf[j + 1] };

                    if (consonants.find(letter) != string::npos) 
                        {
                            count++;
                        }
                    j += 2;
                } 
                else 
                {
                    j += 1;
                }
            }
        }
    }

    cout << "количество согласных в этих строках: " << count;

    return 0;
}

