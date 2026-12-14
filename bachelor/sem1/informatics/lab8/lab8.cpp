#include <iostream>
#include <stdio.h>
#include <Windows.h>

using namespace std;

struct SchoolBoy
{
    char FIO[120];
    char Class[8];
    char Phone[12]; // русский номер телефона, там 11 цифр
    int grades[4];
};

void PrintSchoolBoy(const SchoolBoy& boy)
{
    cout << "ФИО: " << boy.FIO << "\n";
    cout << "Класс: " << boy.Class << "\n";
    cout << "Телефон: " << boy.Phone << "\n";
    cout << "Оценки: " <<
         "мат " << boy.grades[0] << " " <<
         "| физ " << boy.grades[1] << " " <<
         "| рус " << boy.grades[2] << " " <<
         "| лит " << boy.grades[3] << "\n";
    cout << "------------------------\n";
}

void Create()
{
    FILE *f = fopen("schoolboy.dat", "wb");
    int n;

    if (f == NULL)
    {
        cout << "Ошибка открытия файла\n";
        return;
    }

    cout << "\nВведите количество учеников: ";
    cin >> n;
    cin.ignore(1000, '\n'); 

    for (int i = 0; i < n; i++)
    {
        SchoolBoy boy{};
        cout << "\nШкольник " << i + 1 << "\n";
        
        cout << "Напишите ФИО школьника: ";
        cin.getline(boy.FIO, sizeof(boy.FIO));
        
        cout << "Напишите класс школьника: ";
        cin.getline(boy.Class, sizeof(boy.Class));
        
        cout << "Напишите телефон школьника: ";
        cin.getline(boy.Phone, sizeof(boy.Phone));
        
        cout << "Напишите оценки школьника под каждый предмет в новой строке (порядок предметов: мат, физ, рус, лит):\n";
        for (int j = 0; j < 4; j++)
        {
            cin >> boy.grades[j];
        }
        cin.ignore(1000, '\n');

        fwrite(&boy, sizeof(boy), 1, f);
    }

    fclose(f);
}

void PrintFile()
{
    FILE *f = fopen("schoolboy.dat", "rb");
    if (!f) 
    {
        cout << "Ошибка открытия файла для чтения\n";
        return;
    }

    SchoolBoy boy;
    int i = 1;

    while (fread(&boy, sizeof(SchoolBoy), 1, f) == 1) 
    {
        cout << "\nШкольник " << i++ << ":\n";
        PrintSchoolBoy(boy);
    }

    if (ferror(f)) 
    {
        cout << "Ошибка чтения из файла.\n";
    }

    if (i == 1) 
    {
        cout << "Файл пуст.\n";
    }

    fclose(f);
}

void DeleteBadGrades()
{
    FILE *CurFile = fopen("schoolboy.dat", "rb");
    if (!CurFile)
    {
        cout << "Ошибка чтения файла";
        return;
    }

    FILE *TempFile = fopen("Temp.dat", "wb");
    if (!TempFile)
    {
        cout << "Ошибка чтения файла";
        return;
    }

    SchoolBoy boy;
    int deleted = 0;
    int kept = 0;

    while (fread(&boy, sizeof(SchoolBoy), 1, CurFile) == 1)
    {
        int k = 0;
        for (int i = 0; i < 4; i++)
        {
            if (boy.grades[i] != 2)
            {
                k += 1;
            }
        }
        if (k == 4)
        {
            fwrite(&boy, sizeof(SchoolBoy), 1, TempFile);
            kept += 1;
        }
        else
        {
            deleted += 1;
        }
    }

    if (deleted == 0)
    {
        cout << "\nНиодного двоичника найдено не было\n";
        fclose(CurFile);
        fclose(TempFile);

        remove("Temp.dat");
        return;
    }

    cout << "\nУдалено " << deleted << " учащихся\n";

    fclose(CurFile);
    fclose(TempFile);

    remove("schoolboy.dat");
    rename("Temp.dat", "schoolboy.dat");
}

void InsertSchoolBoy()
{
    FILE *CurFile = fopen("schoolboy.dat", "rb");
    if (!CurFile)
    {
        cout << "Ошибка чтения файла";
    }

    FILE *TempFile = fopen("Temp.dat", "wb");
    if (!CurFile)
    {
        cout << "Ошибка чтения файла";
    }

    int n;
    cout << "\nВведите количество учеников: ";
    cin >> n;
    cin.ignore(1000, '\n'); 

    for (int i = 0; i < n; i++)
    {
        SchoolBoy boy{};
        cout << "\nШкольник " << i + 1 << "\n";
        
        cout << "Напишите ФИО школьника: ";
        cin.getline(boy.FIO, sizeof(boy.FIO));
        
        cout << "Напишите класс школьника: ";
        cin.getline(boy.Class, sizeof(boy.Class));
        
        cout << "Напишите телефон школьника: ";
        cin.getline(boy.Phone, sizeof(boy.Phone));
        
        cout << "Напишите оценки школьника под каждый предмет в новой строке (порядок предметов: мат, физ, рус, лит):\n";
        for (int j = 0; j < 4; j++)
        {
            cin >> boy.grades[j];
        }
        cin.ignore(1000, '\n');

        fwrite(&boy, sizeof(boy), 1, TempFile);
    }
    SchoolBoy BoyExample;
    while (fread(&BoyExample, sizeof(SchoolBoy), 1, CurFile) == 1) 
    {
        fwrite(&BoyExample, sizeof(SchoolBoy), 1, TempFile);
    }
    
    fclose(CurFile);
    fclose(TempFile);

    remove("schoolboy.dat");
    rename("Temp.dat", "schoolboy.dat");
}

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    bool EndParam = false;

    do
    {
        int c;

        cout << "\n0 -- Выйти из редактирования\n";
        cout << "1 -- Создать профиль(и) школьника(ов)\n";
        cout << "2 -- Печать содержимого файла\n";
        cout << "3 -- Удалить из системы школьников с двойкой(ами)\n";
        cout << "4 -- Добавить школьника в начало списка\n";

        cin >> c;

        if (c == 0) EndParam = true;
        else if (c == 1) Create();
        else if (c == 2) PrintFile();
        else if (c == 3) DeleteBadGrades();
        else if (c == 4) InsertSchoolBoy();
        else cout << "\nТакой команды нет\n";

    } while (!EndParam);

    return 0;
}