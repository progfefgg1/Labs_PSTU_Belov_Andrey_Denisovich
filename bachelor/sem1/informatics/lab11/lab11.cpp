#include <iostream>
#include <stdio.h>
#include <windows.h>

using namespace std;

// ================= ОДНОНАПРАВЛЕННЫЙ СПИСОК =================

struct Node
{
    int data;
    Node* next;
};

void lPushFront(Node*& h, int x)
{
    h = new Node{x, h};
}

void lPushBack(Node*& h, int x)
{
    Node* p = new Node{x, NULL};
    if (h == NULL)
    {
        h = p;
        return;
    }
    Node* t = h;
    while (t->next != NULL)
    {
        t = t->next;
    }
    t->next = p;
}

void lInsertAt(Node*& h, int k, int x)
{
    if (k < 0) return;
    if (k == 0)
    {
        lPushFront(h, x);
        return;
    }
    Node* t = h;
    for (int i = 0; t != NULL && i < k - 1; i++)
    {
        t = t->next;
    }
    if (t == NULL)
    {
        lPushBack(h, x);
        return;
    }
    t->next = new Node{x, t->next};
}

void lInsertBefore(Node*& h, int a, int x)
{
    if (h == NULL) return;
    if (h->data == a)
    {
        lPushFront(h, x);
        return;
    }
    Node* t = h;
    while (t->next != NULL && t->next->data != a)
    {
        t = t->next;
    }
    if (t->next != NULL)
    {
        t->next = new Node{x, t->next};
    }
}

void lInsertAfter(Node* h, int a, int x)
{
    while (h != NULL && h->data != a)
    {
        h = h->next;
    }
    if (h != NULL)
    {
        h->next = new Node{x, h->next};
    }
}

void lEraseAt(Node*& h, int k)
{
    if (h == NULL || k < 0) return;
    if (k == 0)
    {
        Node* t = h;
        h = h->next;
        delete t;
        return;
    }
    Node* t = h;
    for (int i = 0; t->next != NULL && i < k - 1; i++)
    {
        t = t->next;
    }
    if (t->next == NULL) return;
    Node* p = t->next;
    t->next = p->next;
    delete p;
}

void lEraseK(Node*& h, int k, int count)
{
    for (int i = 0; i < count; i++)
    {
        lEraseAt(h, k);
    }
}

void lAddK(Node*& h, int k, int count, int start)
{
    for (int i = 0; i < count; i++)
    {
        lInsertAt(h, k + i, start + i);
    }
}

void lSort(Node*& h, bool asc)
{
    Node* s = NULL;
    while (h != NULL)
    {
        Node* t = h;
        h = h->next;
        if (s == NULL || (asc ? t->data < s->data : t->data > s->data))
        {
            t->next = s;
            s = t;
        }
        else
        {
            Node* p = s;
            while (p->next != NULL && (asc ? p->next->data <= t->data : p->next->data >= t->data))
            {
                p = p->next;
            }
            t->next = p->next;
            p->next = t;
        }
    }
    h = s;
}

void lPrint(Node* h)
{
    if (h == NULL)
    {
        cout << "Список пустой\n";
        return;
    }
    while (h != NULL)
    {
        cout << h->data << " ";
        h = h->next;
    }
    cout << "\n";
}

bool lWrite(Node* h, const char* filename)
{
    FILE* f = fopen(filename, "w");
    if (f == NULL) return false;
    while (h != NULL)
    {
        fprintf(f, "%d ", h->data);
        h = h->next;
    }
    fprintf(f, "\n");
    return fclose(f) == 0;
}

Node* lRead(const char* filename)
{
    FILE* f = fopen(filename, "r");
    if (f == NULL) return NULL;
    Node* h = NULL;
    int x;
    while (fscanf(f, "%d", &x) == 1)
    {
        lPushBack(h, x);
    }
    fclose(f);
    return h;
}

void lClear(Node*& h)
{
    while (h != NULL)
    {
        Node* t = h;
        h = h->next;
        delete t;
    }
}

// ================= ДВУНАПРАВЛЕННЫЙ СПИСОК =================

struct DNode
{
    int data;
    DNode* next;
    DNode* prev;
};

void dPushFront(DNode*& h, DNode*& tail, int x)
{
    DNode* p = new DNode{x, h, NULL};
    if (h != NULL)
    {
        h->prev = p;
    }
    else
    {
        tail = p;
    }
    h = p;
}

void dPushBack(DNode*& h, DNode*& tail, int x)
{
    DNode* p = new DNode{x, NULL, tail};
    if (tail != NULL)
    {
        tail->next = p;
    }
    else
    {
        h = p;
    }
    tail = p;
}

DNode* dFindAt(DNode* h, int k)
{
    if (k < 0) return NULL;
    for (int i = 0; h != NULL && i < k; i++)
    {
        h = h->next;
    }
    return h;
}

void dInsertAt(DNode*& h, DNode*& tail, int k, int x)
{
    if (k < 0) return;
    if (k == 0)
    {
        dPushFront(h, tail, x);
        return;
    }
    DNode* t = dFindAt(h, k);
    if (t == NULL)
    {
        dPushBack(h, tail, x);
        return;
    }
    DNode* p = new DNode{x, t, t->prev};
    t->prev->next = p;
    t->prev = p;
}

void dInsertBefore(DNode*& h, DNode*& tail, int a, int x)
{
    DNode* t = h;
    while (t != NULL && t->data != a)
    {
        t = t->next;
    }
    if (t == NULL) return;
    if (t == h)
    {
        dPushFront(h, tail, x);
        return;
    }
    DNode* p = new DNode{x, t, t->prev};
    t->prev->next = p;
    t->prev = p;
}

void dInsertAfter(DNode*& h, DNode*& tail, int a, int x)
{
    DNode* t = h;
    while (t != NULL && t->data != a)
    {
        t = t->next;
    }
    if (t == NULL) return;
    DNode* p = new DNode{x, t->next, t};
    if (t->next != NULL)
    {
        t->next->prev = p;
    }
    else
    {
        tail = p;
    }
    t->next = p;
}

void dEraseAt(DNode*& h, DNode*& tail, int k)
{
    DNode* t = dFindAt(h, k);
    if (t == NULL) return;
    if (t->prev != NULL)
    {
        t->prev->next = t->next;
    }
    else
    {
        h = t->next;
    }
    if (t->next != NULL)
    {
        t->next->prev = t->prev;
    }
    else
    {
        tail = t->prev;
    }
    delete t;
}

void dEraseK(DNode*& h, DNode*& tail, int k, int count)
{
    for (int i = 0; i < count; i++)
    {
        dEraseAt(h, tail, k);
    }
}

void dAddK(DNode*& h, DNode*& tail, int k, int count, int start)
{
    for (int i = 0; i < count; i++)
    {
        dInsertAt(h, tail, k + i, start + i);
    }
}

void dSort(DNode*& h, DNode*& tail, bool asc)
{
    DNode* s = NULL;
    DNode* last = NULL;
    while (h != NULL)
    {
        DNode* t = h;
        h = h->next;
        DNode* p = s;
        while (p != NULL && (asc ? p->data <= t->data : p->data >= t->data))
        {
            p = p->next;
        }
        if (p == NULL)
        {
            t->prev = last;
            t->next = NULL;
            if (last != NULL)
            {
                last->next = t;
            }
            else
            {
                s = t;
            }
            last = t;
        }
        else
        {
            t->next = p;
            t->prev = p->prev;
            if (p->prev != NULL)
            {
                p->prev->next = t;
            }
            else
            {
                s = t;
            }
            p->prev = t;
        }
    }
    h = s;
    tail = last;
}

void dPrint(DNode* h)
{
    if (h == NULL)
    {
        cout << "Список пустой\n";
        return;
    }
    while (h != NULL)
    {
        cout << h->data << " ";
        h = h->next;
    }
    cout << "\n";
}

bool dWrite(DNode* h, const char* filename)
{
    FILE* f = fopen(filename, "w");
    if (f == NULL) return false;
    while (h != NULL)
    {
        fprintf(f, "%d ", h->data);
        h = h->next;
    }
    fprintf(f, "\n");
    return fclose(f) == 0;
}

void dRead(DNode*& h, DNode*& tail, const char* filename)
{
    FILE* f = fopen(filename, "r");
    if (f == NULL) return;
    int x;
    while (fscanf(f, "%d", &x) == 1)
    {
        dPushBack(h, tail, x);
    }
    fclose(f);
}

void dClear(DNode*& h, DNode*& tail)
{
    while (h != NULL)
    {
        DNode* t = h;
        h = h->next;
        delete t;
    }
    tail = NULL;
}

// ================= СТЕК =================

struct StackNode
{
    int data;
    StackNode* next;
};

void stPush(StackNode*& top, int x)
{
    top = new StackNode{x, top};
}

void stPop(StackNode*& top)
{
    if (top == NULL) return;
    StackNode* t = top;
    top = top->next;
    delete t;
}

void stPushBack(StackNode*& top, int x)
{
    StackNode* p = new StackNode{x, NULL};
    if (top == NULL)
    {
        top = p;
        return;
    }
    StackNode* t = top;
    while (t->next != NULL)
    {
        t = t->next;
    }
    t->next = p;
}

void stInsertAt(StackNode*& top, int k, int x)
{
    if (k < 0) return;
    if (k == 0)
    {
        stPush(top, x);
        return;
    }
    StackNode* t = top;
    for (int i = 0; t != NULL && i < k - 1; i++)
    {
        t = t->next;
    }
    if (t == NULL)
    {
        stPushBack(top, x);
        return;
    }
    t->next = new StackNode{x, t->next};
}

void stInsertBefore(StackNode*& top, int a, int x)
{
    if (top == NULL) return;
    if (top->data == a)
    {
        stPush(top, x);
        return;
    }
    StackNode* t = top;
    while (t->next != NULL && t->next->data != a)
    {
        t = t->next;
    }
    if (t->next != NULL)
    {
        t->next = new StackNode{x, t->next};
    }
}

void stInsertAfter(StackNode* top, int a, int x)
{
    while (top != NULL && top->data != a)
    {
        top = top->next;
    }
    if (top != NULL)
    {
        top->next = new StackNode{x, top->next};
    }
}

void stEraseAt(StackNode*& top, int k)
{
    if (top == NULL || k < 0) return;
    if (k == 0)
    {
        stPop(top);
        return;
    }
    StackNode* t = top;
    for (int i = 0; t->next != NULL && i < k - 1; i++)
    {
        t = t->next;
    }
    if (t->next == NULL) return;
    StackNode* p = t->next;
    t->next = p->next;
    delete p;
}

void stEraseK(StackNode*& top, int k, int count)
{
    for (int i = 0; i < count; i++)
    {
        stEraseAt(top, k);
    }
}

void stAddK(StackNode*& top, int k, int count, int start)
{
    for (int i = 0; i < count; i++)
    {
        stInsertAt(top, k + i, start + i);
    }
}

void stSort(StackNode*& top, bool asc)
{
    StackNode* s = NULL;
    while (top != NULL)
    {
        StackNode* t = top;
        top = top->next;
        if (s == NULL || (asc ? t->data < s->data : t->data > s->data))
        {
            t->next = s;
            s = t;
        }
        else
        {
            StackNode* p = s;
            while (p->next != NULL && (asc ? p->next->data <= t->data : p->next->data >= t->data))
            {
                p = p->next;
            }
            t->next = p->next;
            p->next = t;
        }
    }
    top = s;
}

void stPrint(StackNode* top)
{
    if (top == NULL)
    {
        cout << "Стек пустой\n";
        return;
    }
    while (top != NULL)
    {
        cout << top->data << " ";
        top = top->next;
    }
    cout << "\n";
}

bool stWrite(StackNode* top, const char* filename)
{
    FILE* f = fopen(filename, "w");
    if (f == NULL) return false;
    while (top != NULL)
    {
        fprintf(f, "%d ", top->data);
        top = top->next;
    }
    fprintf(f, "\n");
    return fclose(f) == 0;
}

StackNode* stRead(const char* filename)
{
    FILE* f = fopen(filename, "r");
    if (f == NULL) return NULL;
    StackNode* top = NULL;
    int x;
    while (fscanf(f, "%d", &x) == 1)
    {
        stPushBack(top, x);
    }
    fclose(f);
    return top;
}

void stClear(StackNode*& top)
{
    while (top != NULL)
    {
        StackNode* t = top;
        top = top->next;
        delete t;
    }
}

// ================= ОЧЕРЕДЬ =================

struct QueueNode
{
    int data;
    QueueNode* next;
};

void qPushBack(QueueNode*& front, QueueNode*& rear, int x)
{
    QueueNode* p = new QueueNode{x, NULL};
    if (rear != NULL)
    {
        rear->next = p;
    }
    else
    {
        front = p;
    }
    rear = p;
}

void qPopFront(QueueNode*& front, QueueNode*& rear)
{
    if (front == NULL) return;
    QueueNode* t = front;
    front = front->next;
    if (front == NULL)
    {
        rear = NULL;
    }
    delete t;
}

void qPushFront(QueueNode*& front, QueueNode*& rear, int x)
{
    QueueNode* p = new QueueNode{x, front};
    if (front == NULL)
    {
        rear = p;
    }
    front = p;
}

void qInsertAt(QueueNode*& front, QueueNode*& rear, int k, int x)
{
    if (k < 0) return;
    if (k == 0)
    {
        qPushFront(front, rear, x);
        return;
    }
    QueueNode* t = front;
    for (int i = 0; t != NULL && i < k - 1; i++)
    {
        t = t->next;
    }
    if (t == NULL)
    {
        qPushBack(front, rear, x);
        return;
    }
    t->next = new QueueNode{x, t->next};
}

void qInsertBefore(QueueNode*& front, QueueNode*& rear, int a, int x)
{
    if (front == NULL) return;
    if (front->data == a)
    {
        qPushFront(front, rear, x);
        return;
    }
    QueueNode* t = front;
    while (t->next != NULL && t->next->data != a)
    {
        t = t->next;
    }
    if (t->next != NULL)
    {
        t->next = new QueueNode{x, t->next};
    }
}

void qInsertAfter(QueueNode*& front, QueueNode*& rear, int a, int x)
{
    QueueNode* t = front;
    while (t != NULL && t->data != a)
    {
        t = t->next;
    }
    if (t == NULL) return;
    QueueNode* p = new QueueNode{x, t->next};
    t->next = p;
    if (p->next == NULL)
    {
        rear = p;
    }
}

void qEraseAt(QueueNode*& front, QueueNode*& rear, int k)
{
    if (front == NULL || k < 0) return;
    if (k == 0)
    {
        qPopFront(front, rear);
        return;
    }
    QueueNode* t = front;
    for (int i = 0; t->next != NULL && i < k - 1; i++)
    {
        t = t->next;
    }
    if (t->next == NULL) return;
    QueueNode* p = t->next;
    t->next = p->next;
    if (p == rear)
    {
        rear = t;
    }
    delete p;
}

void qEraseK(QueueNode*& front, QueueNode*& rear, int k, int count)
{
    for (int i = 0; i < count; i++)
    {
        qEraseAt(front, rear, k);
    }
}

void qAddK(QueueNode*& front, QueueNode*& rear, int k, int count, int start)
{
    for (int i = 0; i < count; i++)
    {
        qInsertAt(front, rear, k + i, start + i);
    }
}

void qSort(QueueNode*& front, QueueNode*& rear, bool asc)
{
    QueueNode* s = NULL;
    while (front != NULL)
    {
        QueueNode* t = front;
        front = front->next;
        if (s == NULL || (asc ? t->data < s->data : t->data > s->data))
        {
            t->next = s;
            s = t;
        }
        else
        {
            QueueNode* p = s;
            while (p->next != NULL && (asc ? p->next->data <= t->data : p->next->data >= t->data))
            {
                p = p->next;
            }
            t->next = p->next;
            p->next = t;
        }
    }
    front = s;
    rear = s;
    while (rear != NULL && rear->next != NULL)
    {
        rear = rear->next;
    }
}

void qPrint(QueueNode* front)
{
    if (front == NULL)
    {
        cout << "Очередь пустая\n";
        return;
    }
    while (front != NULL)
    {
        cout << front->data << " ";
        front = front->next;
    }
    cout << "\n";
}

bool qWrite(QueueNode* front, const char* filename)
{
    FILE* f = fopen(filename, "w");
    if (f == NULL) return false;
    while (front != NULL)
    {
        fprintf(f, "%d ", front->data);
        front = front->next;
    }
    fprintf(f, "\n");
    return fclose(f) == 0;
}

void qRead(QueueNode*& front, QueueNode*& rear, const char* filename)
{
    FILE* f = fopen(filename, "r");
    if (f == NULL) return;
    int x;
    while (fscanf(f, "%d", &x) == 1)
    {
        qPushBack(front, rear, x);
    }
    fclose(f);
}

void qClear(QueueNode*& front, QueueNode*& rear)
{
    while (front != NULL)
    {
        QueueNode* t = front;
        front = front->next;
        delete t;
    }
    rear = NULL;
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);

    Node* h = NULL;
    DNode* dh = NULL;
    DNode* dTail = NULL;
    StackNode* top = NULL;
    QueueNode* qFront = NULL;
    QueueNode* qRear = NULL;

    int n, x, k, count, a, start;

    cout << "Введите количество элементов: ";
    cin >> n;
    cout << "Введите элементы: ";
    for (int i = 0; i < n; i++)
    {
        cin >> x;
        lPushBack(h, x);
        dPushBack(dh, dTail, x);
        stPushBack(top, x);
        qPushBack(qFront, qRear, x);
    }

    cout << "\nИсходные структуры:\n";
    cout << "Список однонаправленный: ";
    lPrint(h);
    cout << "Список двунаправленный: ";
    dPrint(dh);
    cout << "Стек: ";
    stPrint(top);
    cout << "Очередь: ";
    qPrint(qFront);

    cout << "\nДобавление в начало: ";
    cin >> x;
    lPushFront(h, x);
    dPushFront(dh, dTail, x);
    stPush(top, x);
    qPushFront(qFront, qRear, x);

    lPrint(h);
    dPrint(dh);
    stPrint(top);
    qPrint(qFront);

    cout << "Добавление в конец: ";
    cin >> x;
    lPushBack(h, x);
    dPushBack(dh, dTail, x);
    stPushBack(top, x);
    qPushBack(qFront, qRear, x);

    lPrint(h);
    dPrint(dh);
    stPrint(top);
    qPrint(qFront);

    cout << "Индекс и число для вставки: ";
    cin >> k >> x;
    lInsertAt(h, k, x);
    dInsertAt(dh, dTail, k, x);
    stInsertAt(top, k, x);
    qInsertAt(qFront, qRear, k, x);

    lPrint(h);
    dPrint(dh);
    stPrint(top);
    qPrint(qFront);

    cout << "Число, перед которым вставить, и новое число: ";
    cin >> a >> x;
    lInsertBefore(h, a, x);
    dInsertBefore(dh, dTail, a, x);
    stInsertBefore(top, a, x);
    qInsertBefore(qFront, qRear, a, x);

    lPrint(h);
    dPrint(dh);
    stPrint(top);
    qPrint(qFront);

    cout << "Число, после которого вставить, и новое число: ";
    cin >> a >> x;
    lInsertAfter(h, a, x);
    dInsertAfter(dh, dTail, a, x);
    stInsertAfter(top, a, x);
    qInsertAfter(qFront, qRear, a, x);

    lPrint(h);
    dPrint(dh);
    stPrint(top);
    qPrint(qFront);

    cout << "Индекс и количество удаляемых элементов: ";
    cin >> k >> count;
    lEraseK(h, k, count);
    dEraseK(dh, dTail, k, count);
    stEraseK(top, k, count);
    qEraseK(qFront, qRear, k, count);

    lPrint(h);
    dPrint(dh);
    stPrint(top);
    qPrint(qFront);

    cout << "Индекс, количество и начальное значение добавляемых элементов: ";
    cin >> k >> count >> start;
    lAddK(h, k, count, start);
    dAddK(dh, dTail, k, count, start);
    stAddK(top, k, count, start);
    qAddK(qFront, qRear, k, count, start);

    lPrint(h);
    dPrint(dh);
    stPrint(top);
    qPrint(qFront);

    cout << "\nСортировка по возрастанию:\n";
    lSort(h, true);
    dSort(dh, dTail, true);
    stSort(top, true);
    qSort(qFront, qRear, true);

    lPrint(h);
    dPrint(dh);
    stPrint(top);
    qPrint(qFront);

    cout << "Сортировка по убыванию:\n";
    lSort(h, false);
    dSort(dh, dTail, false);
    stSort(top, false);
    qSort(qFront, qRear, false);

    lPrint(h);
    dPrint(dh);
    stPrint(top);
    qPrint(qFront);

    const char* filename = "struct.txt";
    cout << "\nЗапись в файл:\n";
    if (lWrite(h, filename) && dWrite(dh, filename) && stWrite(top, filename) && qWrite(qFront, filename))
    {
        cout << "Структуры записаны.\n";
    }
    else
    {
        cout << "Ошибка записи.\n";
    }

    lClear(h);
    dClear(dh, dTail);
    stClear(top);
    qClear(qFront, qRear);

    cout << "После уничтожения:\n";
    lPrint(h);
    dPrint(dh);
    stPrint(top);
    qPrint(qFront);

    h = lRead(filename);
    dRead(dh, dTail, filename);
    top = stRead(filename);
    qRead(qFront, qRear, filename);

    cout << "Восстановленные структуры:\n";
    lPrint(h);
    dPrint(dh);
    stPrint(top);
    qPrint(qFront);

    lClear(h);
    dClear(dh, dTail);
    stClear(top);
    qClear(qFront, qRear);

    return 0;
}