#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

struct Node
{
    string key;
    Node* next = nullptr;
};

struct Queue
{
    Node* head = nullptr;
    Node* tail = nullptr;
    int size = 0;
};

void push(Queue& q, string x)
{
    Node* p = new Node{x, nullptr};
    if (q.tail == nullptr)
    {
        q.head = p;
        q.tail = p;
    }
    else
    {
        q.tail->next = p;
        q.tail = p;
    }
    q.size++;
}

void pushFront(Queue& q, string x)
{
    Node* p = new Node{x, q.head};
    if (q.head == nullptr)
    {
        q.tail = p;
    }
    q.head = p;
    q.size++;
}

void insertAt(Queue& q, int k, string x)
{
    if (k < 0) return;
    if (k == 0)
    {
        pushFront(q, x);
        return;
    }
    if (k >= q.size)
    {
        push(q, x);
        return;
    }
    Node* t = q.head;
    for (int i = 0; i < k - 1; i++)
    {
        t = t->next;
    }
    t->next = new Node{x, t->next};
    q.size++;
}

void insertBefore(Queue& q, string a, string x)
{
    if (q.head == nullptr) return;
    if (q.head->key == a)
    {
        pushFront(q, x);
        return;
    }
    Node* t = q.head;
    while (t->next != nullptr && t->next->key != a)
    {
        t = t->next;
    }
    if (t->next != nullptr)
    {
        t->next = new Node{x, t->next};
        q.size++;
    }
}

void insertAfter(Queue& q, string a, string x)
{
    Node* t = q.head;
    while (t != nullptr && t->key != a)
    {
        t = t->next;
    }
    if (t != nullptr)
    {
        t->next = new Node{x, t->next};
        if (t == q.tail)
        {
            q.tail = t->next;
        }
        q.size++;
    }
}

void eraseAt(Queue& q, int k)
{
    if (q.head == nullptr || k < 0 || k >= q.size) return;
    if (k == 0)
    {
        Node* t = q.head;
        q.head = q.head->next;
        if (q.head == nullptr)
        {
            q.tail = nullptr;
        }
        delete t;
        q.size--;
        return;
    }
    Node* t = q.head;
    for (int i = 0; i < k - 1; i++)
    {
        t = t->next;
    }
    Node* p = t->next;
    t->next = p->next;
    if (p == q.tail)
    {
        q.tail = t;
    }
    delete p;
    q.size--;
}

void eraseK(Queue& q, int k, int count)
{
    for (int i = 0; i < count; i++)
    {
        eraseAt(q, k);
    }
}

void addK(Queue& q, int k, int count, int start)
{
    for (int i = 0; i < count; i++)
    {
        insertAt(q, k + i, to_string(start + i));
    }
}

void sortQueue(Queue& q, bool asc)
{
    Node* s = nullptr;
    Node* cur = q.head;
    while (cur != nullptr)
    {
        Node* next = cur->next;
        cur->next = nullptr;
        if (s == nullptr || (asc ? cur->key < s->key : cur->key > s->key))
        {
            cur->next = s;
            s = cur;
        }
        else
        {
            Node* p = s;
            while (p->next != nullptr && (asc ? p->next->key <= cur->key : p->next->key >= cur->key))
            {
                p = p->next;
            }
            cur->next = p->next;
            p->next = cur;
        }
        cur = next;
    }
    q.head = s;
    q.tail = s;
    while (q.tail != nullptr && q.tail->next != nullptr)
    {
        q.tail = q.tail->next;
    }
}

void print(Queue& q)
{
    if (q.head == nullptr)
    {
        cout << "Очередь пустая\n";
        return;
    }
    Node* t = q.head;
    while (t != nullptr)
    {
        cout << t->key << " ";
        t = t->next;
    }
    cout << "\n";
}

void clear(Queue& q)
{
    while (q.head != nullptr)
    {
        Node* t = q.head;
        q.head = q.head->next;
        delete t;
    }
    q.tail = nullptr;
    q.size = 0;
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);

    Queue q;
    int n, k, count, aInt, start;
    string x, a;

    cout << "Введите количество элементов: ";
    cin >> n;
    cout << "Введите элементы: ";
    for (int i = 0; i < n; i++)
    {
        cin >> x;
        push(q, x);
    }

    cout << "\nИсходная очередь (size = " << q.size << "):\n";
    print(q);

    cout << "\nДобавление в начало: ";
    cin >> x;
    pushFront(q, x);
    print(q);

    cout << "Добавление в конец: ";
    cin >> x;
    push(q, x);
    print(q);

    cout << "Индекс и значение для вставки: ";
    cin >> k >> x;
    insertAt(q, k, x);
    print(q);

    cout << "Значение, перед которым вставить, и новое значение: ";
    cin >> a >> x;
    insertBefore(q, a, x);
    print(q);

    cout << "Значение, после которого вставить, и новое значение: ";
    cin >> a >> x;
    insertAfter(q, a, x);
    print(q);

    cout << "Индекс и количество удаляемых элементов: ";
    cin >> k >> count;
    eraseK(q, k, count);
    print(q);

    cout << "Индекс, количество и начальное значение добавляемых элементов: ";
    cin >> k >> count >> start;
    addK(q, k, count, start);
    print(q);

    cout << "\nСортировка по возрастанию:\n";
    sortQueue(q, true);
    print(q);

    cout << "Сортировка по убыванию:\n";
    sortQueue(q, false);
    print(q);

    cout << "\nУдаление очереди:\n";
    clear(q);
    print(q);

    return 0;
}