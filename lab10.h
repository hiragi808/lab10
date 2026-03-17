//
// Created by macbook on 02.03.26.
//

#ifndef LAB10_LAB10_H
#define LAB10_LAB10_H
#include <string>
struct Node {
    int data;
    Node* next;
    Node(int v, Node* n = nullptr) : data(v), next(n) {}
};
class Stack {
    private:
    Node* Top;
    public:
        // Конструкторы и деструктор
        Stack();
        Stack(Stack& other);
        ~Stack();
        // Основные операции
        Node* GetTop();
        bool IsEmpty();
        void Push(int value);
        int Pop();
        Node* Find(int value);
        void Clear();
        void Print();
        Stack CreateStack();
        Stack CreateFromInput();
        Stack CreateFromRandom();
        Stack CreateFromFile(std::string filename);
};
void t1();
class Queue {
    private:
        Node* Head;
        Node* Tail;
    public:
    Queue();
    Queue(Queue& other);
    ~Queue();
    Node* Find(int value);
    Node* GetHead();
    Node* GetTail();
    void Enqueue(int value);
    int Dequeue();
    bool IsEmpty();
    void Clear();
    void Print();
    Queue CreateQueue();
    Queue CreateQFromInput();
    Queue CreateQRandom();
    Queue CreateQFromFile(std::string filename);
};
void t2();
class LinkedList {
private:
    Node* Head;
    Node* Tail;

public:
    LinkedList();
    LinkedList(LinkedList& other);
    ~LinkedList();

    Node* Find(int value);
    Node* GetHead();
    Node* GetTail();
    void PushBack(int value);     // добавление в конец
    void PushFront(int value);    // добавление в начало
    void Insert(int value, int position); // вставка по позиции
    int RemoveFirst();             // удаление первого
    bool IsEmpty();
    void Clear();
    void Print();
    int GetSize();
    void InsertSorted(int value);
    bool IsSorted();
    LinkedList CreateList();
    LinkedList CreateFromInput();
    LinkedList CreateRandom();
    LinkedList CreateFromFile(std::string filename);
};
void t3();
void t4();
void t5();


#endif //LAB10_LAB10_H