#include <iostream>
using namespace std;

// Stack implementation using an array
class Stack {
private:
    int arr[100];
    int topIndex;

public:
    // Constructor initializes an empty stack
    Stack() {
        topIndex = -1;
    }

    // Check whether the stack is empty
    bool isEmpty() {
        return topIndex == -1;
    }

    // Check whether the stack is full
    bool isFull() {
        return topIndex == 99;
    }

    // Insert an element into the stack
    void push(int x) {
        if (isFull()) {
            cout << "Stack is full!" << endl;
            return;
        }

        topIndex++;
        arr[topIndex] = x;
    }

    // Remove and return the top element
    int pop() {
        if (isEmpty()) {
            cout << "Stack is empty!" << endl;
            return -1;
        }

        int value = arr[topIndex];
        topIndex--;

        return value;
    }

    // Return the top element without removing it
    int top() {
        if (isEmpty()) {
            return -1;
        }

        return arr[topIndex];
    }

    // Display stack elements from bottom to top
    void display() {
        cout << "[ ";

        for (int i = 0; i <= topIndex; i++) {
            cout << arr[i] << " ";
        }

        cout << "]" << endl;
    }
};

// Queue implemented using two stacks
class MyQueue {
private:
    Stack s1, s2;

public:
    // Insert an element into the queue
    void enqueue(int x) {
        // Transfer existing elements if s1 is full
        if (s1.isFull()) {
            while (!s1.isEmpty()) {
                s2.push(s1.pop());
            }

            // Transfer elements back to s1
            while (!s2.isEmpty()) {
                s1.push(s2.pop());
            }
        }

        if (s1.isFull()) {
            cout << "Queue is full!" << endl;
            return;
        }

        s1.push(x);
    }

    // Remove the oldest element from the queue
    int dequeue() {
        // Transfer elements only when s2 is empty
        if (s2.isEmpty()) {
            while (!s1.isEmpty()) {
                s2.push(s1.pop());
            }
        }

        // Check whether the queue is empty
        if (s2.isEmpty()) {
            cout << "Queue is empty!" << endl;
            return -1;
        }

        return s2.pop();
    }

    // Return the first element without removing it
    int front() {
        // Transfer elements when s2 is empty
        if (s2.isEmpty()) {
            while (!s1.isEmpty()) {
                s2.push(s1.pop());
            }
        }

        if (s2.isEmpty()) {
            return -1;
        }

        return s2.top();
    }

    // Check whether both stacks are empty
    bool isEmpty() {
        return s1.isEmpty() && s2.isEmpty();
    }

    // Display both stacks
    void display() {
        cout << "s1: ";
        s1.display();

        cout << "s2: ";
        s2.display();

        cout << endl;
    }
};

int main() {
    MyQueue q;

    // Insert three elements
    q.enqueue(15);
    q.enqueue(25);
    q.enqueue(35);

    cout << "After inserting 15, 25 and 35:" << endl;
    q.display();

    // Remove the first element
    cout << "Removed: " << q.dequeue() << endl;
    q.display();

    // Insert another element
    q.enqueue(45);

    cout << "After inserting 45:" << endl;
    q.display();

    // Display the front element
    cout << "Front element: " << q.front() << endl;

    // Remove the next element
    cout << "Removed: " << q.dequeue() << endl;
    q.display();

    return 0;
}
