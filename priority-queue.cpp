#include <iostream>
using namespace std;

class Node {
public:
    int data;
    int priority;
    Node* next;
    Node* prev;
    Node(int d, int p) : data(d), priority(p), next(nullptr), prev(nullptr) {}
};

class PriorityQueue {
private:
    Node* front;
public:
    PriorityQueue() : front(nullptr) {}

    void enqueue(int data, int priority) {
        Node* newNode = new Node(data, priority);
        if (!front || priority > front->priority) {
            newNode->next = front;
            if (front) front->prev = newNode;
            front = newNode;
        }
        else {
            Node* temp = front;
            while (temp->next && temp->next->priority >= priority)
                temp = temp->next;
            newNode->next = temp->next;
            if (temp->next) temp->next->prev = newNode;
            temp->next = newNode;
            newNode->prev = temp;
        }
    }

    int dequeue() {
        if (!front) return -1;
        Node* temp = front;
        int val = temp->data;
        front = front->next;
        if (front) front->prev = nullptr;
        delete temp;
        return val;
    }

    void traverse() {
        Node* t = front;
        while (t) {
            cout << t->data << "(" << t->priority << ") ";
            t = t->next;
        }
        cout << endl;
    }

    ~PriorityQueue() {
        while (front) {
            Node* temp = front;
            front = front->next;
            delete temp;
        }
    }
};

int main() {
    PriorityQueue pq;
    pq.enqueue(10, 2);
    pq.enqueue(20, 1);
    pq.enqueue(30, 3);
    pq.traverse();               // 30(3) 10(2) 20(1)

    cout << "Dequeued: " << pq.dequeue() << endl; // 30
    pq.traverse();               // 10(2) 20(1)

    return 0;
}