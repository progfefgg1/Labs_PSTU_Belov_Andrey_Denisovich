#include <iostream>
#include <windows.h>

using namespace std;

struct NodeS
{
    int key;
    NodeS* next;
};

struct NodeD
{
    int key;
    NodeD* next;
    NodeD* prev;
};

NodeS* sHead = NULL;
NodeD* dHead = NULL;

void sPushFront(int x)
{
    NodeS* p = new NodeS;
    p->key = x;
    p->next = sHead;
    sHead = p;
}

void sPushBack(int x)
{
    NodeS* p = new NodeS;
    p->key = x;
    p->next = NULL;
    if (sHead == NULL)
    {
        sHead = p;
        return;
    }
    NodeS* t = sHead;
    while (t->next != NULL)
    {
        t = t->next;
    }
    t->next = p;
}

void sInsertAt(int k, int x)
{
    if (k < 0) return;
    if (k == 0)
    {
        sPushFront(x);
        return;
    }
    NodeS* t = sHead;
    for (int i = 0; t != NULL && i < k - 1; i++)
    {
        t = t->next;
    }
    if (t == NULL)
    {
        sPushBack(x);
        return;
    }
    NodeS* p = new NodeS;
    p->key = x;
    p->next = t->next;
    t->next = p;
}

void sInsertBefore(int a, int x)
{
    if (sHead == NULL) return;
    if (sHead->key == a)
    {
        sPushFront(x);
        return;
    }
    NodeS* t = sHead;
    while (t->next != NULL && t->next->key != a)
    {
        t = t->next;
    }
    if (t->next != NULL)
    {
        NodeS* p = new NodeS;
        p->key = x;
        p->next = t->next;
        t->next = p;
    }
}

void sInsertAfter(int a, int x)
{
    NodeS* t = sHead;
    while (t != NULL && t->key != a)
    {
        t = t->next;
    }
    if (t != NULL)
    {
        NodeS* p = new NodeS;
        p->key = x;
        p->next = t->next;
        t->next = p;
    }
}

void sEraseAt(int k)
{
    if (sHead == NULL || k < 0) return;
    if (k == 0)
    {
        NodeS* t = sHead;
        sHead = sHead->next;
        delete t;
        return;
    }
    NodeS* t = sHead;
    for (int i = 0; t->next != NULL && i < k - 1; i++)
    {
        t = t->next;
    }
    if (t->next == NULL) return;
    NodeS* p = t->next;
    t->next = p->next;
    delete p;
}

void sEraseK(int k, int count)
{
    for (int i = 0; i < count; i++)
    {
        sEraseAt(k);
    }
}

void sSort(bool asc)
{
    NodeS* s = NULL;
    while (sHead != NULL)
    {
        NodeS* t = sHead;
        sHead = sHead->next;
        t->next = NULL;
        if (s == NULL || (asc ? t->key < s->key : t->key > s->key))
        {
            t->next = s;
            s = t;
        }
        else
        {
            NodeS* p = s;
            while (p->next != NULL && (asc ? p->next->key <= t->key : p->next->key >= t->key))
            {
                p = p->next;
            }
            t->next = p->next;
            p->next = t;
        }
    }
    sHead = s;
}

void sPrint()
{
    if (sHead == NULL)
    {
        cout << "Список пустой\n";
        return;
    }
    NodeS* t = sHead;
    while (t != NULL)
    {
        cout << t->key << " ";
        t = t->next;
    }
    cout << "\n";
}

void sClear()
{
    while (sHead != NULL)
    {
        NodeS* t = sHead;
        sHead = sHead->next;
        delete t;
    }
}

void dPushFront(int x)
{
    NodeD* p = new NodeD;
    p->key = x;
    p->prev = NULL;
    p->next = dHead;
    if (dHead != NULL)
    {
        dHead->prev = p;
    }
    dHead = p;
}

void dPushBack(int x)
{
    NodeD* p = new NodeD;
    p->key = x;
    p->next = NULL;
    p->prev = NULL;
    if (dHead == NULL)
    {
        dHead = p;
        return;
    }
    NodeD* t = dHead;
    while (t->next != NULL)
    {
        t = t->next;
    }
    t->next = p;
    p->prev = t;
}

void dInsertAt(int k, int x)
{
    if (k < 0) return;
    if (k == 0)
    {
        dPushFront(x);
        return;
    }
    NodeD* t = dHead;
    for (int i = 0; t != NULL && i < k; i++)
    {
        t = t->next;
    }
    if (t == NULL)
    {
        dPushBack(x);
        return;
    }
    NodeD* p = new NodeD;
    p->key = x;
    p->next = t;
    p->prev = t->prev;
    if (t->prev != NULL)
    {
        t->prev->next = p;
    }
    else
    {
        dHead = p;
    }
    t->prev = p;
}

void dInsertBefore(int a, int x)
{
    NodeD* t = dHead;
    while (t != NULL && t->key != a)
    {
        t = t->next;
    }
    if (t == NULL) return;
    if (t == dHead)
    {
        dPushFront(x);
        return;
    }
    NodeD* p = new NodeD;
    p->key = x;
    p->next = t;
    p->prev = t->prev;
    t->prev->next = p;
    t->prev = p;
}

void dInsertAfter(int a, int x)
{
    NodeD* t = dHead;
    while (t != NULL && t->key != a)
    {
        t = t->next;
    }
    if (t == NULL) return;
    NodeD* p = new NodeD;
    p->key = x;
    p->next = t->next;
    p->prev = t;
    if (t->next != NULL)
    {
        t->next->prev = p;
    }
    t->next = p;
}

void dEraseAt(int k)
{
    if (dHead == NULL || k < 0) return;
    NodeD* t = dHead;
    for (int i = 0; t != NULL && i < k; i++)
    {
        t = t->next;
    }
    if (t == NULL) return;
    if (t->prev != NULL)
    {
        t->prev->next = t->next;
    }
    else
    {
        dHead = t->next;
    }
    if (t->next != NULL)
    {
        t->next->prev = t->prev;
    }
    delete t;
}

void dEraseK(int k, int count)
{
    for (int i = 0; i < count; i++)
    {
        dEraseAt(k);
    }
}

void dSort(bool asc)
{
    NodeD* s = NULL;
    while (dHead != NULL)
    {
        NodeD* t = dHead;
        dHead = dHead->next;
        if (dHead != NULL)
        {
            dHead->prev = NULL;
        }
        t->next = NULL;
        t->prev = NULL;
        if (s == NULL || (asc ? t->key < s->key : t->key > s->key))
        {
            t->next = s;
            if (s != NULL)
            {
                s->prev = t;
            }
            s = t;
        }
        else
        {
            NodeD* p = s;
            while (p->next != NULL && (asc ? p->next->key <= t->key : p->next->key >= t->key))
            {
                p = p->next;
            }
            t->next = p->next;
            t->prev = p;
            if (p->next != NULL)
            {
                p->next->prev = t;
            }
            p->next = t;
        }
    }
    dHead = s;
}

void dPrint()
{
    if (dHead == NULL)
    {
        cout << "Список пустой\n";
        return;
    }
    NodeD* t = dHead;
    while (t != NULL)
    {
        cout << t->key << " ";
        t = t->next;
    }
    cout << "\n";
}

void dClear()
{
    while (dHead != NULL)
    {
        NodeD* t = dHead;
        dHead = dHead->next;
        delete t;
    }
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);

    int n, x, k, count, a;

    cout << "Введите количество элементов: ";
    cin >> n;
    cout << "Введите элементы: ";
    for (int i = 0; i < n; i++)
    {
        cin >> x;
        sPushBack(x);
        dPushBack(x);
    }

    cout << "\nИсходные списки:\n";
    sPrint();
    dPrint();

    cout << "\nДобавление в начало: ";
    cin >> x;
    sPushFront(x);
    dPushFront(x);
    sPrint();
    dPrint();

    cout << "Добавление в конец: ";
    cin >> x;
    sPushBack(x);
    dPushBack(x);
    sPrint();
    dPrint();

    cout << "Индекс и число для вставки: ";
    cin >> k >> x;
    sInsertAt(k, x);
    dInsertAt(k, x);
    sPrint();
    dPrint();

    cout << "Число, перед которым вставить, и новое число: ";
    cin >> a >> x;
    sInsertBefore(a, x);
    dInsertBefore(a, x);
    sPrint();
    dPrint();

    cout << "Число, после которого вставить, и новое число: ";
    cin >> a >> x;
    sInsertAfter(a, x);
    dInsertAfter(a, x);
    sPrint();
    dPrint();

    cout << "Индекс и количество удаляемых элементов: ";
    cin >> k >> count;
    sEraseK(k, count);
    dEraseK(k, count);
    sPrint();
    dPrint();

    cout << "Индекс и количество добавляемых элементов: ";
    cin >> k >> count;
    cout << "Элементы: ";
    for (int i = 0; i < count; i++)
    {
        cin >> x;
        sInsertAt(k + i, x);
        dInsertAt(k + i, x);
    }
    sPrint();
    dPrint();

    cout << "\nСортировка по возрастанию:\n";
    sSort(true);
    dSort(true);
    sPrint();
    dPrint();

    cout << "Сортировка по убыванию:\n";
    sSort(false);
    dSort(false);
    sPrint();
    dPrint();

    cout << "\nУдаление списков:\n";
    sClear();
    dClear();
    sPrint();
    dPrint();

    return 0;
}