//
// Created by macbook on 02.03.26.
//

#include "lab10.h"
#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <typeinfo>
// Конструктор по умолчанию
Stack::Stack() {
    Top = nullptr;
    std::cout << "Создан пустой стек" << std::endl;
}

// Конструктор копирования
Stack::Stack(Stack& other) {
    Top = nullptr;
    std::cout << "Конструктор копирования стека" << std::endl;
    if (other.Top == nullptr) return;

    std::vector<int> temp;
    Node* current = other.Top;
    while (current != nullptr) {
        temp.push_back(current->data);
        current = current->next;
    }

    for (int i = temp.size() - 1; i >= 0; i--) {
        Push(temp[i]);
    }
}

// Деструктор
Stack::~Stack() {
    std::cout << "Деструктор стека" << std::endl;
    Clear();
}
// Очистка стека
void Stack::Clear() {
    int count = 0;
    while (Top != nullptr) {
        Node* temp = Top;
        Top = Top->next;
        delete temp;
        count++;
    }
    std::cout << "удалено " << count << " элементов" << std::endl;
}
Node* Stack::GetTop() {
    return Top;
}
// Добавление элемента
void Stack::Push(int value) {
    Node* newNode = new Node(value);
    newNode->next = Top;
    Top = newNode;
    std::cout << "  Добавлен " << value << " (адрес: " << newNode << ")" << std::endl;
}
Node* Stack::Find(int value) {
    Node* current = Top;

    while (current != nullptr) {
        if (current->data == value) {
            std::cout << "  Найден элемент " << value << " в стеке по адресу " << current << std::endl;
            return current;
        }
        current = current->next;
    }

    std::cout << "  Элемент " << value << " не найден в стеке" << std::endl;
    return nullptr;
}
// Извлечение элемента
int Stack::Pop() {
    if (Top == nullptr) {
        std::cout << "Стек пуст" << std::endl;
        return -1;
    }
    Node* temp = Top;
    int value = temp->data;
    Top = Top->next;
    std::cout << "  Извлечен " << value << " (адрес: " << temp << ")" << std::endl;
    delete temp;
    return value;
}


bool Stack::IsEmpty(){
    return Top == nullptr;
}
// Печать содержимого стека
void Stack::Print() {
    if (Top == nullptr) {
        std::cout << "Стек пуст" << std::endl;
        return;
    }
    std::cout << "Стек (сверху вниз): ";
    Node* current = Top;
    while (current != nullptr) {
        std::cout << current->data << " ";
        current = current->next;
    }
    std::cout << std::endl;
}

// Создание стека из пользовательского ввода
Stack Stack::CreateFromInput() {
    Stack s;
    int N;
    std::cout << "Введите количество элементов: ";
    std::cin >> N;
    std::cout << "Введите " << N << " чисел: ";
    for (int i = 0; i < N; i++) {
        int value;
        if (!(std::cin >> value)) {
            std::cout << "Ошибка! Введите целое число: ";
            while (!(std::cin >> value)) {
                std::cin.clear(); // Сбрасываем флаг ошибки
                std::cin.ignore(10000, '\n');
            }
        }
        s.Push(value);
    }
    return s;
}
 Stack Stack::CreateFromRandom() {
    Stack q;
    int size, minValue = 0, maxValue = 100;
    std::cout<<"Введите размер";
    std::cin >> size;
    srand(time(nullptr));

    std::cout << "Генерация " << size << " случайных чисел от "
              << minValue << " до " << maxValue << std::endl;

    for (int i = 0; i < size; i++) {
        // Генерация числа в заданном диапазоне
        int value = minValue + rand() % (maxValue - minValue + 1);
        q.Push(value);
    }
    return q;
}
Stack Stack::CreateStack() {
        std::cout << "Выберите способ заполнения очереди:\n"
                  << "1 - С клавиатуры\n"
                  << "2 - Из файла\n"
                  << "3 - Случайными числами\n"
                  << "Ваш выбор: ";

        int choice;
        std::cin >> choice;
        Stack s;
        switch(choice) {
            case 1:
                return s.CreateFromInput();
            case 2: {
                std::string filename;
                std::cout << "Введите имя файла: ";
                std::cin >> filename;
                return s.CreateFromFile(filename);
            }

            case 3:
                return s.CreateFromRandom();
            default:
                std::cout << "Неверный выбор. Создана пустая стэк.\n";
                return Stack();
        }
    }
Stack Stack::CreateFromFile(std::string filename) {
    Stack s;
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cout << "Не удалось открыть файл: " << filename << std::endl;
        std::cout << "Создан пустой стек." << std::endl;
        return s;
    }

    int value;
    int count = 0;
    while (file >> value) {
        s.Push(value);
        count++;
    }

    file.close();
    std::cout << "Загружено " << count << " элементов из файла " << filename << std::endl;
    return s;
}
void t1() {
    Stack s1 = s1.CreateStack();
    s1.Print();
    std::cout << "Извлечение 5 элементов" << std::endl;
    for (int i = 0; i < 5 && !s1.IsEmpty() ; i++) {
        std::cout << "Извлечено: " << s1.Pop() << std::endl;
    }
    std::cout << "Состояние после извлечения: ";
    s1.Print();
    std::cout << "Демонстрация конструктора копирования:" << std::endl;
    Stack s2(s1);
    s2.Print();
    int f;
    std::cout<<"Найти элемент: "<<std::endl;
    std::cin >> f;
    std::cout<<s2.Find(f);
}



// Реализация методов Queue
Queue::Queue() : Head(nullptr), Tail(nullptr) {
    std::cout << "Создана пустая очередь" << std::endl;
}

Queue::Queue(Queue& other) : Head(nullptr), Tail(nullptr) {
    std::cout << "Конструктор копирования очереди" << std::endl;

    Node* current = other.Head;
    while (current != nullptr) {
        Enqueue(current->data);
        current = current->next;
    }
}

Queue::~Queue() {
    std::cout << "Деструктор очереди: ";
    Clear();
}
void Queue::Enqueue(int value) { // добавление конца
    Node* newNode = new Node(value);
    if (IsEmpty()) {
        Head = Tail = newNode;
    } else {
        Tail->next = newNode;
        Tail = newNode;
    }

    std::cout << "  Добавлен " << value << " (адрес: " << newNode << ")" << std::endl;
}
Node* Queue::GetHead() {
    return Head;
}

Node* Queue::GetTail() {
    return Tail;
}
Node* Queue::Find(int value) {
    Node* current = Head;
    int position = 1;

    while (current != nullptr) {
        if (current->data == value) {
            std::cout << "  Найден элемент " << value << " в очереди на позиции " << position
                 << " по адресу " << current << std::endl;
            return current;
        }
        current = current->next;
        position++;
    }

    std::cout << "  Элемент " << value << " не найден в очереди" << std::endl;
    return nullptr;
}

int Queue::Dequeue() {  // удаления элемента спереди
    if (IsEmpty()) {
        std::cout<<"Очередь пуста";
        return -1;
    }
    Node* temp = Head;
    int value = temp->data;
    Head = Head->next;
    if (Head == nullptr) {
        Tail = nullptr;
    }
    std::cout << "  Удален " << value << " (адрес: " << temp << ")" << std::endl;
    delete temp;

    return value;
}

bool Queue::IsEmpty() {
    return Head == nullptr;
}

void Queue::Clear() {
    int count = 0;
    while (!IsEmpty()) {
        Dequeue();
        count++;
    }
    std::cout << "удалено " << count << " элементов" << std::endl;
}

void Queue::Print() {
    if (IsEmpty()) {
        std::cout << "Очередь пуста" << std::endl;
        return;
    }

    std::cout << "Очередь (от начала к концу): ";
    Node* current = Head;
    while (current != nullptr) {
        std::cout << current->data << " ";
        current = current->next;
    }
    std::cout << std::endl;
}

Queue Queue::CreateQFromInput() {
    Queue q;
    int N;
    std::cout << "Введите количество элементов: ";
    std::cin >> N;
    std::cout << "Введите " << N << " чисел: ";
    for (int i = 0; i < N; i++) {
        int value;
        if (!(std::cin >> value)) {
            std::cout << "Ошибка! Введите целое число: ";
            while (!(std::cin >> value)) {
                std::cin.clear(); // Сбрасываем флаг ошибки
                std::cin.ignore(10000, '\n');
            }
        }
        q.Enqueue(value);
    }
    return q;
}
Queue Queue::CreateQRandom() {
    Queue q;
    int size,minValue = 0,maxValue = 100;
    std::cout<<"Введите размер";
    std::cin >> size;
    srand(time(nullptr));

    std::cout << "Генерация " << size << " случайных чисел от "
              << minValue << " до " << maxValue << std::endl;

    for (int i = 0; i < size; i++) {
        // Генерация числа в заданном диапазоне
        int value = minValue + rand() % (maxValue - minValue + 1);
        q.Enqueue(value);
    }

    return q;
}
Queue Queue::CreateQFromFile(std::string filename) {
    Queue q;
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cout << "Ошибка: не удалось открыть файл " << filename << std::endl;
        return q; // Возвращаем пустую очередь
    }

    int value;
    while (file >> value) {
        q.Enqueue(value);
    }

    file.close();
    std::cout << "Очередь заполнена из файла. ";
    return q;
}
Queue Queue::CreateQueue() {
    std::cout << "Выберите способ заполнения очереди:\n"
                    << "1 - С клавиатуры\n"
                    << "2 - Из файла\n"
                    << "3 - Случайными числами\n"
                    << "Ваш выбор: ";

    int choice;
    std::cin >> choice;
    switch(choice) {
        case 1:
            return CreateQFromInput();
        case 2: {
            std::string filename;
            std::cout << "Введите имя файла: ";
            std::cin >> filename;
            return CreateQFromFile(filename);
        }
        case 3:
            return CreateQRandom();
        default:
            std::cout << "Неверный выбор. Создана пустая очередь.\n";
            return Queue();
    }
}


void t2() {
    std::cout << "Введите 10 чисел:" << std::endl;
    std::vector<int> v;
    std::cout << "Введите числа"<<std::endl;;
    for (int i = 0; i < 10; i++) {
       int value;
       std::cin >> value;
        v.push_back(value);
    }

    Queue o;   // для нечетных номеров (1,3,5,7,9)
    Queue j;  // для четных номеров (2,4,6,8,10)

    for (int i = 0; i < 10; i++) {
        if ((i + 1) % 2 == 1) {
            o.Enqueue(v[i]);
        } else {
            j.Enqueue(v[i]);
        }
    }
    o.Print();
    j.Print();
    std::cout<< o.GetHead() <<" "<< o.GetTail() << std::endl;
    std::cout << j.GetHead() <<" "<< j.GetTail() << std::endl;
    Queue j2(j);
    j2.Print();
    int f;
    std::cout<<"Найти элемент: "<<std::endl;
    std::cin >> f;
    std::cout<<j2.Find(f);
}

// Реализация методов LinkedList
LinkedList::LinkedList() : Head(nullptr), Tail(nullptr) {
    std::cout << "Создан пустой односвязный список" << std::endl;
}

LinkedList::LinkedList(LinkedList& other) : Head(nullptr), Tail(nullptr) {
    std::cout << "Конструктор копирования односвязного списка" << std::endl;

    Node* current = other.Head;
    while (current != nullptr) {
        PushBack(current->data);
        current = current->next;
    }
}

LinkedList::~LinkedList() {
    std::cout << "Деструктор списка: ";
    Clear();
}

Node* LinkedList::GetHead() {
    return Head;
}

Node* LinkedList::GetTail() {
    return Tail;
}

int LinkedList::GetSize() {
    int size = 0;
    Node* current = Head;
    while (current != nullptr) {
        size++;
        current = current->next;
    }
    return size;
}

void LinkedList::PushBack(int value) { // добавление в конец
    Node* newNode = new Node(value);
    if (IsEmpty()) {
        Head = Tail = newNode;
    } else {
        Tail->next = newNode;
        Tail = newNode;
    }
    std::cout << "  Добавлен " << value << " в конец (адрес: " << newNode << ")" << std::endl;
}

void LinkedList::PushFront(int value) { // добавление в начало
    Node* newNode = new Node(value);
    if (IsEmpty()) {
        Head = Tail = newNode;
    } else {
        newNode->next = Head;
        Head = newNode;
    }
    std::cout << "  Добавлен " << value << " в начало (адрес: " << newNode << ")" << std::endl;
}

void LinkedList::Insert(int value, int position) {
    if (position < 0) {
        std::cout << "  Ошибка: позиция не может быть отрицательной" << std::endl;
        return;
    }
    if (position == 0) {
        PushFront(value);
        return;
    }

    Node* current = Head;
    for (int i = 0; i < position - 1; i++) {
        if (current == nullptr) {
            std::cout << "  Ошибка: позиция выходит за пределы списка" << std::endl;
            return;
        }
        current = current->next;
    }

    if (current == nullptr) {
        std::cout << "  Ошибка: позиция выходит за пределы списка" << std::endl;
        return;
    }

    Node* newNode = new Node(value);
    newNode->next = current->next;
    current->next = newNode;

    if (newNode->next == nullptr) {
        Tail = newNode;
    }

    std::cout << "  Добавлен " << value << " на позицию " << position
              << " (адрес: " << newNode << ")" << std::endl;
}
void LinkedList::InsertSorted(int value) {
    Node* newNode = new Node(value);
    // Если список пуст или value меньше первого элемента
    if (Head == nullptr || value < Head->data) {
        newNode->next = Head;
        Head = newNode;
        if (Tail == nullptr) {
            Tail = newNode;
        }
        std::cout << "Вставлен " << value << " в начало списка" << std::endl;
        return;
    }
    // Поиск позиции для вставки
    Node* current = Head;
    while (current->next != nullptr && current->next->data < value) {
        current = current->next;
    }
    // Вставка после current
    newNode->next = current->next;
    current->next = newNode;

    if (newNode->next == nullptr) {
        Tail = newNode;
    }
    std::cout << "  Вставлен " << value << " в упорядоченный список" << std::endl;
}

Node* LinkedList::Find(int value) {
    Node* current = Head;
    int position = 0;

    while (current != nullptr) {
        if (current->data == value) {
            std::cout << "  Найден элемент " << value << " в списке на позиции " << position
                      << " по адресу " << current << std::endl;
            return current;
        }
        current = current->next;
        position++;
    }

    std::cout << "  Элемент " << value << " не найден в списке" << std::endl;
    return nullptr;
}
int LinkedList::RemoveFirst() {
    if (IsEmpty()) {
        std::cout << "  Список пуст, невозможно удалить первый элемент" << std::endl;
        return -1;
    }

    Node* temp = Head;
    int value = temp->data;
    Head = Head->next;

    if (Head == nullptr) {
        Tail = nullptr;
    }

    std::cout << "  Удален первый элемент " << value << " (адрес: " << temp << ")" << std::endl;
    delete temp;
    return value;
}

bool LinkedList::IsEmpty() {
    return Head == nullptr;
}

void LinkedList::Clear() {
    int count = 0;
    while (!IsEmpty()) {
        RemoveFirst();
        count++;
    }
    std::cout << "удалено " << count << " элементов" << std::endl;
}

void LinkedList::Print() {
    if (IsEmpty()) {
        std::cout << "Список пуст" << std::endl;
        return;
    }

    std::cout << "Односвязный список (с начала): ";
    Node* current = Head;
    while (current != nullptr) {
        std::cout << current->data << " ";
        current = current->next;
    }
    std::cout << std::endl;
}

LinkedList LinkedList::CreateFromInput() {
    LinkedList list;
    int N;
    std::cout << "Введите количество элементов: ";
    std::cin >> N;
    std::cout << "Введите " << N << " чисел: ";
    for (int i = 0; i < N; i++) {
        int value;
        if (!(std::cin >> value)) {
            std::cout << "Ошибка! Введите целое число: ";
            while (!(std::cin >> value)) {
                std::cin.clear(); // Сбрасываем флаг ошибки
                std::cin.ignore(10000, '\n');
            }
        }
        list.PushBack(value);
    }
    return list;
}

LinkedList LinkedList::CreateRandom() {
    LinkedList list;
    int size, minValue = 0, maxValue = 100;
    std::cout << "Введите размер: ";
    std::cin >> size;
    srand(time(nullptr));

    std::cout << "Генерация " << size << " случайных чисел от "
              << minValue << " до " << maxValue << std::endl;

    for (int i = 0; i < size; i++) {
        int value = minValue + rand() % (maxValue - minValue + 1);
        list.PushBack(value);
    }

    return list;
}

LinkedList LinkedList::CreateFromFile(std::string filename) {
    LinkedList list;
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cout << "Ошибка: не удалось открыть файл " << filename << std::endl;
        return list;
    }

    int value;
    while (file >> value) {
        list.PushBack(value);
    }

    file.close();
    std::cout << "Список заполнен из файла. ";
    return list;
}

LinkedList LinkedList::CreateList() {
    std::cout << "Выберите способ заполнения списка:\n"
              << "1 - С клавиатуры\n"
              << "2 - Из файла\n"
              << "3 - Случайными числами\n"
              << "Ваш выбор: ";

    int choice;
    std::cin >> choice;
    switch(choice) {
        case 1:
            return CreateFromInput();
        case 2: {
            std::string filename;
            std::cout << "Введите имя файла: ";
            std::cin >> filename;
            return CreateFromFile(filename);
        }
        case 3:
            return CreateRandom();
        default:
            std::cout << "Неверный выбор. Создан пустой список.\n";
            return LinkedList();
    }
}
bool LinkedList::IsSorted() {
    if (Head == nullptr || Head->next == nullptr) {
        // Пустой список или список из одного элемента считаем упорядоченным
        std::cout << "Список пуст или содержит один элемент - считается упорядоченным" << std::endl;
        return true;
    }

    Node* current = Head;
    while (current->next != nullptr) {
        if (current->data > current->next->data) {
            std::cout << "Список НЕ упорядочен: " << current->data
                      << " > " << current->next->data << std::endl;
            return false;
        }
        current = current->next;
    }

    std::cout << "Список упорядочен по возрастанию" << std::endl;
    return true;
}


void t3() {
    LinkedList P = P.CreateList();
    Node* P1 = P.GetHead();
    std::cout<<P1<<std::endl;
    std::cout << "Исходный список: ";
    P.Print();
    std::cout << "Указатель на голову списка P1 = " << P1 << std::endl;
    Node* Px=nullptr;
    Node* current = P1;
    int position = 1;
    while (current != nullptr) {
            if (current->data % 4 == 0) {
                std::cout << "Найден первый элемент, кратный 4: " << current->data
                          << " на позиции " << position << std::endl;
                Px = current;
                break;
            }
            current = current->next;
            position++;
    }
    if (Px != nullptr) {
        std::cout << "Указатель на первый элемент, кратный 4 (Px) = " << Px << std::endl;
        std::cout << "Значение элемента по указателю Px = " << Px->data << std::endl;
    }
    int f;
    std::cout<<"Найти элемент: "<<std::endl;
    std::cin >> f;
    std::cout<<P.Find(f);
}

void t4() {
    LinkedList P = P.CreateList();
    Node* P1 = P.GetHead();
    std::cout<<P1<<std::endl;
    std::cout << "Исходный список: ";
    P.Print();
    std::cout << "Указатель на голову списка P1 = " << P1 << std::endl;
    int M;
    std::cout << "Введите M: "<< std::endl;
    std::cin>>M;
    Node* current = P1;
    int n = P.GetSize();
    int pos = 3;
    n=n+1;
    while (pos < n) {
        P.Insert(M,pos);
        pos=pos+4;
        n=n+1;
    }
    std::cout << "Результат: "<< std::endl;
    P.Print();
    std::cout<<"ссылка на последний элемент полученного списка"<<std::endl;
    std::cout<<P.GetTail()<<std::endl;
}
void t5() {
    LinkedList P = P.CreateList();
    Node* P1 = P.GetHead();
    std::cout<<P1<<std::endl;
    std::cout << "\nИсходный список: ";
    P.Print();
    if (!P.IsSorted()) {
        return;
    }
    std::cout << "Указатель на голову списка P1 = " << P1 << std::endl;
    int M;
    std::cout << "Введите M: "<< std::endl;
    std::cin>>M;
    LinkedList Pc = P;
    Pc.InsertSorted(M);
    Pc.Print();
    std::cout<<"ссылка на первый элемент полученного списка"<<std::endl;
    std::cout<<P.GetHead()<<std::endl;
}