#include <iostream>
#include <windows.h>

using namespace std;

struct Node
{
    Node* next;
    int data;
};

struct Stack
{
    Node* head;
    int size;
};

void push(Stack& st, int x)
{
    Node* p = new Node{st.head, x};
    st.head = p;
    st.size++;
}

void pushBack(Stack& st, int x)
{
    Node* p = new Node{NULL, x};
    if (st.head == NULL)
    {
        st.head = p;
        st.size++;
        return;
    }
    Node* t = st.head;
    while (t->next != NULL)
    {
        t = t->next;
    }
    t->next = p;
    st.size++;
}

void insertAt(Stack& st, int k, int x)
{
    if (k < 0) return;
    if (k == 0)
    {
        push(st, x);
        return;
    }
    if (k >= st.size)
    {
        pushBack(st, x);
        return;
    }
    Node* t = st.head;
    for (int i = 0; i < k - 1; i++)
    {
        t = t->next;
    }
    t->next = new Node{t->next, x};
    st.size++;
}

void insertBefore(Stack& st, int a, int x)
{
    if (st.head == NULL) return;
    if (st.head->data == a)
    {
        push(st, x);
        return;
    }
    Node* t = st.head;
    while (t->next != NULL && t->next->data != a)
    {
        t = t->next;
    }
    if (t->next != NULL)
    {
        t->next = new Node{t->next, x};
        st.size++;
    }
}

void insertAfter(Stack& st, int a, int x)
{
    Node* t = st.head;
    while (t != NULL && t->data != a)
    {
        t = t->next;
    }
    if (t != NULL)
    {
        t->next = new Node{t->next, x};
        st.size++;
    }
}

void eraseAt(Stack& st, int k)
{
    if (st.head == NULL || k < 0 || k >= st.size) return;
    if (k == 0)
    {
        Node* t = st.head;
        st.head = st.head->next;
        delete t;
        st.size--;
        return;
    }
    Node* t = st.head;
    for (int i = 0; i < k - 1; i++)
    {
        t = t->next;
    }
    Node* p = t->next;
    t->next = p->next;
    delete p;
    st.size--;
}

void eraseK(Stack& st, int k, int count)
{
    for (int i = 0; i < count; i++)
    {
        eraseAt(st, k);
    }
}

void addK(Stack& st, int k, int count, int start)
{
    for (int i = 0; i < count; i++)
    {
        insertAt(st, k + i, start + i);
    }
}

void sortStack(Stack& st, bool asc)
{
    Node* s = NULL;
    Node* cur = st.head;
    while (cur != NULL)
    {
        Node* next = cur->next;
        cur->next = NULL;
        if (s == NULL || (asc ? cur->data < s->data : cur->data > s->data))
        {
            cur->next = s;
            s = cur;
        }
        else
        {
            Node* p = s;
            while (p->next != NULL && (asc ? p->next->data <= cur->data : p->next->data >= cur->data))
            {
                p = p->next;
            }
            cur->next = p->next;
            p->next = cur;
        }
        cur = next;
    }
    st.head = s;
}

void print(Stack& st)
{
    if (st.head == NULL)
    {
        cout << "Стек пустой\n";
        return;
    }
    Node* t = st.head;
    while (t != NULL)
    {
        cout << t->data << " ";
        t = t->next;
    }
    cout << "\n";
}

void clear(Stack& st)
{
    while (st.head != NULL)
    {
        Node* t = st.head;
        st.head = st.head->next;
        delete t;
    }
    st.size = 0;
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);

    Stack st = {NULL, 0};
    int n, x, k, count, a, start;

    cout << "Введите количество элементов: ";
    cin >> n;
    cout << "Введите элементы: ";
    for (int i = 0; i < n; i++)
    {
        cin >> x;
        pushBack(st, x);
    }

    cout << "\nИсходный стек (size = " << st.size << "):\n";
    print(st);

    cout << "\nДобавление в начало: ";
    cin >> x;
    push(st, x);
    print(st);

    cout << "Добавление в конец: ";
    cin >> x;
    pushBack(st, x);
    print(st);

    cout << "Индекс и число для вставки: ";
    cin >> k >> x;
    insertAt(st, k, x);
    print(st);

    cout << "Число, перед которым вставить, и новое число: ";
    cin >> a >> x;
    insertBefore(st, a, x);
    print(st);

    cout << "Число, после которого вставить, и новое число: ";
    cin >> a >> x;
    insertAfter(st, a, x);
    print(st);

    cout << "Индекс и количество удаляемых элементов: ";
    cin >> k >> count;
    eraseK(st, k, count);
    print(st);

    cout << "Индекс, количество и начальное значение добавляемых элементов: ";
    cin >> k >> count >> start;
    addK(st, k, count, start);
    print(st);

    cout << "\nСортировка по возрастанию:\n";
    sortStack(st, true);
    print(st);

    cout << "Сортировка по убыванию:\n";
    sortStack(st, false);
    print(st);

    cout << "\nУдаление стека:\n";
    clear(st);
    print(st);

    return 0;
}