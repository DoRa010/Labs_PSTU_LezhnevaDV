#include <iostream>
#include <clocale>
using namespace std;

struct Node1 {
    int data;
    Node1* next;
};

// Добавление в начало
Node1* pushFront(Node1* head, int value) {
    Node1* newNode = new Node1;
    newNode->data = value;
    newNode->next = head;
    return newNode;
}

// Добавление в конец
Node1* pushBack(Node1* head, int value) {
    Node1* newNode = new Node1;
    newNode->data = value;
    newNode->next = nullptr;
    if (head == nullptr) {
        return newNode;
    }
    Node1* current = head;
    while (current->next != nullptr) {
        current = current->next;
    }
    current->next = newNode;
    return head;
}

// Поиск узла по его индексу
Node1* getAt(Node1* head, int k) {
    if (k < 0) {
        return nullptr;
    }
    int i = 0;
    Node1* temp = head;
    while (temp != nullptr && i != k) {
        temp = temp->next;
        i++;
    }
    if (k != i) {
        return nullptr;
    }
    return temp;
}

// Вставка по заданному индексу
Node1* insert(Node1* head, int k, int data) {
    Node1* left = getAt(head, k);
    if (left == nullptr) {
        return head;
    }
    Node1* temp = new Node1;
    temp->data = data;
    temp->next = left->next;
    left->next = temp;
    return head;
}

// Добавление перед заданным элементом
Node1* pushBefore(Node1* head, int target, int value) {
    if (head == nullptr) {
        return head;
    }
    if (head->data == target) {
        return pushFront(head, value);
    }
    Node1* current = head;
    while (current->next != nullptr && current->next->data != target) {
        current = current->next;
    }
    if (current->next != nullptr) {
        Node1* newNode = new Node1;
        newNode->data = value;
        newNode->next = current->next;
        current->next = newNode;
    }
    return head;
}

// Удаление первого элемента
Node1* popFront(Node1* head) {
    if (head == nullptr) {
        return nullptr;
    }
    Node1* temp = head;
    head = head->next;
    delete temp;
    return head;
}

// Удаление по заданному индексу
Node1* erase(Node1* head, int k) {
    if (head == nullptr || k < 0) {
        return head;
    }
    if (k == 0) {
        return popFront(head);
    }
    Node1* prev = getAt(head, k - 1);
    if (prev == nullptr || prev->next == nullptr) {
        return head;
    }
    Node1* toDelete = prev->next;
    prev->next = toDelete->next;
    delete toDelete;
    return head;
}

// Удаление k элементов
Node1* deleteK(Node1* head, int start, int k) {
    for (int i = 0; i < k; i++) {
        head = erase(head, start);
    }
    return head;
}

// Добавление k элементов
Node1* addK(Node1* head, int start, int k) {
    for (int i = 0; i < k; i++) {
        int val;
        cout << "Значение на позицию " << start + i << ": ";
        cin >> val;
        head = insert(head, start + i - 1, val);
    }
    return head;
}

// Сортировка методом вставки
Node1* sortList(Node1* head) {
    if (head == nullptr || head->next == nullptr) {
        return head;
    }
    Node1* sorted = nullptr;
    Node1* current = head;
    while (current != nullptr) {
        Node1* next = current->next;
        if (sorted == nullptr || sorted->data >= current->data) {
            current->next = sorted;
            sorted = current;
        } else {
            Node1* temp = sorted;
            while (temp->next != nullptr && temp->next->data < current->data) temp = temp->next;
            current->next = temp->next;
            temp->next = current;
        }
        current = next;
    }
    return sorted;
}

// Удаление списка
void clear(Node1* head) {
    while (head != nullptr) {
        Node1* temp = head;
        head = head->next;
        delete temp;
    }
}

// Вывод
void print(Node1* head) {
    Node1* current = head;
    while (current != nullptr) {
        cout << current->data << " ";
        current = current->next;
    }
    cout << endl;
}

struct Node2 {
    int data;
    Node2* prev;
    Node2* next;
};

Node2* pushFront2(Node2* head, int value) {
    Node2* newNode = new Node2{value, nullptr, head};
    if (head) {
        head->prev = newNode;
    }
    return newNode;
}

Node2* pushBack2(Node2* head, int value) {
    Node2* newNode = new Node2{value, nullptr, nullptr};
    if (head == nullptr) {
        return newNode;
    }
    Node2* current = head;
    while (current->next != nullptr) {
        current = current->next;
    }
    current->next = newNode;
    newNode->prev = current;
    return head;
}

Node2* getAt2(Node2* head, int k) {
    if (k < 0) {
        return nullptr;
    }
    int i = 0;
    Node2* temp = head;
    while (temp != nullptr && i != k) {
        temp = temp->next;
        i++;
    }
    if (k != i) {
        return nullptr;
    }
    return temp;
}

Node2* insert2(Node2* head, int k, int data) {
    Node2* left = getAt2(head, k);
    if (left == nullptr) {
        return head;
    }
    Node2* temp = new Node2{data, left, left->next};
    if (left->next) {
        left->next->prev = temp;
    }
    left->next = temp;
    return head;
}

Node2* pushBefore2(Node2* head, int target, int value) {
    Node2* current = head;
    while (current && current->data != target) {
        current = current->next;
    }
    if (current) {
        Node2* newNode = new Node2{value, current->prev, current};
        if (current->prev) {
            current->prev->next = newNode;
        } else {
            head = newNode;
        }
        current->prev = newNode;
    }
    return head;
}

Node2* popFront2(Node2* head) {
    if (head == nullptr) {
        return nullptr;
    }
    Node2* temp = head;
    head = head->next;
    if (head) {
        head->prev = nullptr;
    }
    delete temp;
    return head;
}

Node2* erase2(Node2* head, int k) {
    if (head == nullptr || k < 0) {
        return head;
    }
    if (k == 0) {
        return popFront2(head);
    }
    Node2* toDelete = getAt2(head, k);
    if (toDelete == nullptr) {
        return head;
    }
    if (toDelete->prev) {
        toDelete->prev->next = toDelete->next;
    }
    if (toDelete->next) {
        toDelete->next->prev = toDelete->prev;
    }
    delete toDelete;
    return head;
}

Node2* deleteK2(Node2* head, int start, int k) {
    for (int i = 0; i < k; i++) {
        head = erase2(head, start);
    }
    return head;
}

Node2* addK2(Node2* head, int start, int k) {
    for (int i = 0; i < k; i++) {
        int val;
        cout << "Значение на позицию " << start + i << ": ";
        cin >> val;
        head = insert2(head, start + i - 1, val);
    }
    return head;
}

Node2* sortList2(Node2* head) {
    Node2* sorted = nullptr;
    Node2* current = head;
    while (current) {
        Node2* next = current->next;
        Node2** pos = &sorted;
        while (*pos && (*pos)->data < current->data) {
            pos = &(*pos)->next;
        }
        current->next = *pos;
        if (*pos) {
            (*pos)->prev = current;
        }
        current->prev = nullptr;
        *pos = current;
        current = next;
    }
    return sorted;
}

void clear2(Node2* head) {
    while (head != nullptr) {
        Node2* temp = head;
        head = head->next;
        delete temp;
    }
}

void print2(Node2* head) {
    Node2* current = head;
    while (current != nullptr) {
        cout << current->data << " ";
        current = current->next;
    }
    cout << endl;
}

int main() {
    setlocale(LC_ALL, "Russian");

    cout << "1. Создание списков" << endl;
    Node1* h1 = nullptr;
    h1 = pushBack(h1, 10);
    h1 = pushBack(h1, 30);
    cout << "Однонаправленный: ";
    print(h1);

    Node2* h2 = nullptr;
    h2 = pushBack2(h2, 10);
    h2 = pushBack2(h2, 30);
    cout << "Двунаправленный: ";
    print2(h2);
    cout << endl;

    cout << "2. Добавление в начало, конец, по индексу" << endl;
    h1 = pushFront(h1, 5);
    h1 = pushBack(h1, 40);
    h1 = insert(h1, 1, 20);
    cout << "Однонаправленный: ";
    print(h1);

    h2 = pushFront2(h2, 5);
    h2 = pushBack2(h2, 40);
    h2 = insert2(h2, 1, 20);
    cout << "Двунаправленный: ";
    print2(h2);
    cout << endl;

    cout << "3. Добавление перед и после" << endl;
    h1 = pushBefore(h1, 40, 35); // Перед 40
    h1 = insert(h1, 4, 45);      // После 40 (т.к. 40 теперь на индексе 4)
    cout << "Однонаправленный: ";
    print(h1);

    h2 = pushBefore2(h2, 40, 35);
    h2 = insert2(h2, 4, 45);
    cout << "Двунаправленный: ";
    print2(h2);
    cout << endl;

    cout << "4. Удаление и добавление k элементов" << endl;
    h1 = deleteK(h1, 1, 2); // Удалить 2 элемента с индекса 1
    cout << "Однонаправленный (после удаления): ";
    print(h1);
    h1 = addK(h1, 1, 2); // Добавить 2 элемента с индекса 1
    cout << "Однонаправленный (после добавления): ";
    print(h1);

    h2 = deleteK2(h2, 1, 2);
    cout << "Двунаправленный (после удаления): ";
    print2(h2);
    h2 = addK2(h2, 1, 2);
    cout << "Двунаправленный (после добавления): ";
    print2(h2);
    cout << endl;

    cout << "6. Сортировка" << endl;
    h1 = sortList(h1);
    cout << "Однонаправленный: ";
    print(h1);
    h2 = sortList2(h2);
    cout << "Двунаправленный: ";
    print2(h2);
    cout << endl;

    cout << "7. Удаление списков" << endl;
    clear(h1);
    clear2(h2);
    cout << "Списки очищены. Память освобождена." << endl;

    return 0;
}