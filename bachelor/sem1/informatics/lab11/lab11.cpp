#include <iostream>
#include <stdio.h>
#include <windows.h>

using namespace std;

struct Node
{
    int key;
    Node* prev;
    Node* next;
};

Node* addToBeginning(Node* head, int key)
{
    Node* newNode = new Node;
    newNode->key = key;
    newNode->prev = nullptr;
    newNode->next = head;

    if (head != nullptr)
    {
        head->prev = newNode;
    }

    return newNode;
}

Node* addToEnd(Node* head, int key)
{
    Node* newNode = new Node;
    newNode->key = key;
    newNode->prev = nullptr;
    newNode->next = nullptr;

    if (head == nullptr)
    {
        return newNode;
    }

    Node* cur = head;
    while (cur->next != nullptr)
    {
        cur = cur->next;
    }

    cur->next = newNode;
    newNode->prev = cur;

    return head;
}

Node* createList(int n)
{
    Node* head = nullptr;
    for (int i = 1; i <= n; ++i)
    {
        head = addToBeginning(head, i);
    }
    return head;
}

Node* deleteByNumber(Node* head, int number, bool& success)
{
    success = false;

    if (head == nullptr || number < 1)
    {
        return head;
    }

    Node* cur = head;
    int i = 1;

    while (cur != nullptr && i < number)
    {
        cur = cur->next;
        ++i;
    }

    if (cur == nullptr)
    {
        return head;
    }

    if (cur->prev != nullptr)
    {
        cur->prev->next = cur->next;
    }
    else
    {
        head = cur->next;
    }

    if (cur->next != nullptr)
    {
        cur->next->prev = cur->prev;
    }

    delete cur;
    success = true;

    return head;
}

void printList(Node* head)
{
    if (head == nullptr)
    {
        cout << "Список пустой\n";
        return;
    }

    Node* cur = head;
    while (cur != nullptr)
    {
        cout << cur->key << " ";
        cur = cur->next;
    }
    cout << "\n";
}

bool writeToFile(Node* head, const char* filename)
{
    FILE* f = fopen(filename, "w");

    if (f == nullptr)
    {
        return false;
    }

    Node* cur = head;
    while (cur != nullptr)
    {
        fprintf(f, "%d ", cur->key);
        cur = cur->next;
    }

    fprintf(f, "\n");

    int result = fclose(f);

    return result == 0;
}

Node* destroyList(Node* head)
{
    while (head != nullptr)
    {
        Node* temp = head;
        head = head->next;
        delete temp;
    }

    return nullptr;
}

Node* restoreFromFile(const char* filename)
{
    FILE* f = fopen(filename, "r");

    if (f == nullptr)
    {
        return nullptr;
    }

    Node* head = nullptr;
    int key;

    while (fscanf(f, "%d", &key) == 1)
    {
        head = addToEnd(head, key);
    }

    fclose(f);

    return head;
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);

    Node* list = nullptr;
    int n;

    cout << "Введите количество элементов для создания списка: ";
    cin >> n;

    list = createList(n);

    cout << "Созданный список: ";
    printList(list);

    int number;
    cout << "Введите номер элемента для удаления: ";
    cin >> number;

    bool success = false;
    list = deleteByNumber(list, number, success);

    if (success)
    {
        cout << "Элемент с номером " << number << " удален.\n";
    }
    else
    {
        cout << "Элемент с номером " << number << " не найден.\n";
    }

    cout << "Список после удаления: ";
    printList(list);

    int key;
    cout << "Введите ключ для добавления в начало списка: ";
    cin >> key;

    list = addToBeginning(list, key);

    cout << "Список после добавления в начало: ";
    printList(list);

    const char* filename = "list.txt";

    if (writeToFile(list, filename))
    {
        cout << "Список записан в файл " << filename << ".\n";
    }
    else
    {
        cout << "Ошибка записи в файл.\n";
    }

    list = destroyList(list);

    cout << "Список после уничтожения: ";
    printList(list);

    list = restoreFromFile(filename);

    cout << "Список, восстановленный из файла: ";
    printList(list);

    list = destroyList(list);

    return 0;
}