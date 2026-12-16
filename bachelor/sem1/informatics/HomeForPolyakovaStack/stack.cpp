#include <iostream>
#include <string>
#include <Windows.h>

using namespace std;

struct Node
{
    int data;
    Node* next_ptr;
};

struct Stack
{
    Node* head;
    int size;
};

void SetNode(Node* &temp, int data, Node* next_ptr)
{
    temp = new Node;
    temp -> next_ptr = next_ptr;
    temp -> data = data;
    return;
}

bool StackIsEmpty(Stack* stack)
{
    return stack -> size == 0;
}

void Push(Stack* stack, int data)
{
    Node* new_node;
    SetNode(new_node, data, stack -> head);
    stack -> head = new_node;
    stack -> size++;
}

void Pop(Stack* stack)
{
    if (StackIsEmpty(stack)) return;

    Node* temp = stack -> head;
    stack -> head = temp -> next_ptr;
    stack -> size--;
    delete temp;
}

int Top(Stack* stack)
{
    return stack -> head -> data;
}

void ClearStack(Stack* stack)
{
    while (!StackIsEmpty(stack)) Pop(stack);
}

bool CheckBrackets(string s)
{
    Stack* stack = new Stack;
    stack -> head = nullptr;
    stack -> size = 0;

    for (int i = 0; i < s.length(); i++)
    {
        char c = s[i];

        if (c == '(' || c == '[' || c == '{')
        {
            Push(stack, c);
        }
        else if (c == ')' || c == ']' || c == '}')
        {
            if (StackIsEmpty(stack))
            {
                ClearStack(stack);
                delete stack;
                return false;
            }

            int open = Top(stack);
            Pop(stack);

            if ((c == ')' && open != '(') ||
                (c == ']' && open != '[') ||
                (c == '}' && open != '{'))
            {
                ClearStack(stack);
                delete stack;
                return false;
            }
        }
    }

    bool result = StackIsEmpty(stack);
    ClearStack(stack);
    delete stack;
    return result;
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);

    string s;
    cout << "Введите строку скобок: ";
    cin >> s;

    if (CheckBrackets(s)) cout << "Последовательность корректна" << endl;
    else cout << "Последовательность некорректна" << endl;

    return 0;
}