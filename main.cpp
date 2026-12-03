#include <iostream>
#include <stdexcept>

// Array structures use a fixed array of 20 integers.

class ArrayStack {
    int a[20];
    int topIndex = -1;

public:
    void push(int x) {
        if (topIndex == 19)
            throw std::overflow_error("ArrayStack is full");

        a[++topIndex] = x;
    }

    int pop() {
        if (empty())
            throw std::underflow_error("ArrayStack is empty");

        return a[topIndex--];
    }

    int top() const {
        if (empty())
            throw std::underflow_error("ArrayStack is empty");

        return a[topIndex];
    }

    bool empty() const {
        return topIndex == -1;
    }
};

class LinkedStack {
    struct Node {
        int value;
        Node* next;

        Node(int x, Node* n) : value(x), next(n) {}
    };

    Node* topNode = nullptr;

public:
    ~LinkedStack() {
        while (!empty())
            pop();
    }

    void push(int x) {
        topNode = new Node(x, topNode);
    }

    int pop() {
        if (empty())
            throw std::underflow_error("LinkedStack is empty");

        Node* old = topNode;
        int value = old->value;
        topNode = old->next;

        delete old;
        return value;
    }

    int top() const {
        if (empty())
            throw std::underflow_error("LinkedStack is empty");

        return topNode->value;
    }

    bool empty() const {
        return topNode == nullptr;
    }
};

class ArrayQueue {
    int a[20];
    int frontIndex = 0;
    int count = 0;

public:
    void enqueue(int x) {
        if (count == 20)
            throw std::overflow_error("ArrayQueue is full");

        a[(frontIndex + count) % 20] = x;
        count++;
    }

    int dequeue() {
        if (empty())
            throw std::underflow_error("ArrayQueue is empty");

        int value = a[frontIndex];
        frontIndex = (frontIndex + 1) % 20;
        count--;

        return value;
    }

    int front() const {
        if (empty())
            throw std::underflow_error("ArrayQueue is empty");

        return a[frontIndex];
    }

    bool empty() const {
        return count == 0;
    }
};

class LinkedQueue {
    struct Node {
        int value;
        Node* next = nullptr;

        explicit Node(int x) : value(x) {}
    };

    Node* first = nullptr;
    Node* last = nullptr;

public:
    ~LinkedQueue() {
        while (!empty())
            dequeue();
    }

    void enqueue(int x) {
        Node* node = new Node(x);

        if (last == nullptr) {
            first = last = node;
        } else {
            last->next = node;
            last = node;
        }
    }

    int dequeue() {
        if (empty())
            throw std::underflow_error("LinkedQueue is empty");

        Node* old = first;
        int value = old->value;
        first = first->next;

        if (first == nullptr)
            last = nullptr;

        delete old;
        return value;
    }

    int front() const {
        if (empty())
            throw std::underflow_error("LinkedQueue is empty");

        return first->value;
    }

    bool empty() const {
        return first == nullptr;
    }
};

class ArrayDeque {
    int a[20];
    int frontIndex = 0;
    int count = 0;

public:
    void pushFront(int x) {
        if (count == 20)
            throw std::overflow_error("ArrayDeque is full");

        frontIndex = (frontIndex + 19) % 20;
        a[frontIndex] = x;
        count++;
    }

    void pushBack(int x) {
        if (count == 20)
            throw std::overflow_error("ArrayDeque is full");

        a[(frontIndex + count) % 20] = x;
        count++;
    }

    int popFront() {
        if (empty())
            throw std::underflow_error("ArrayDeque is empty");

        int value = a[frontIndex];
        frontIndex = (frontIndex + 1) % 20;
        count--;

        return value;
    }

    int popBack() {
        if (empty())
            throw std::underflow_error("ArrayDeque is empty");

        int index = (frontIndex + count - 1) % 20;
        count--;

        return a[index];
    }

    int front() const {
        if (empty())
            throw std::underflow_error("ArrayDeque is empty");

        return a[frontIndex];
    }

    int back() const {
        if (empty())
            throw std::underflow_error("ArrayDeque is empty");

        return a[(frontIndex + count - 1) % 20];
    }

    bool empty() const {
        return count == 0;
    }
};

class LinkedDeque {
    struct Node {
        int value;
        Node* previous = nullptr;
        Node* next = nullptr;

        explicit Node(int x) : value(x) {}
    };

    Node* first = nullptr;
    Node* last = nullptr;

public:
    ~LinkedDeque() {
        while (!empty())
            popFront();
    }

    void pushFront(int x) {
        Node* node = new Node(x);
        node->next = first;

        if (first != nullptr)
            first->previous = node;
        else
            last = node;

        first = node;
    }

    void pushBack(int x) {
        Node* node = new Node(x);
        node->previous = last;

        if (last != nullptr)
            last->next = node;
        else
            first = node;

        last = node;
    }

    int popFront() {
        if (empty())
            throw std::underflow_error("LinkedDeque is empty");

        Node* old = first;
        int value = old->value;
        first = first->next;

        if (first != nullptr)
            first->previous = nullptr;
        else
            last = nullptr;

        delete old;
        return value;
    }

    int popBack() {
        if (empty())
            throw std::underflow_error("LinkedDeque is empty");

        Node* old = last;
        int value = old->value;
        last = last->previous;

        if (last != nullptr)
            last->next = nullptr;
        else
            first = nullptr;

        delete old;
        return value;
    }

    int front() const {
        if (empty())
            throw std::underflow_error("LinkedDeque is empty");

        return first->value;
    }

    int back() const {
        if (empty())
            throw std::underflow_error("LinkedDeque is empty");

        return last->value;
    }

    bool empty() const {
        return first == nullptr;
    }
};

template <typename Function>
void showEmptyCase(const char* name, Function operation) {
    try {
        operation();
    } catch (const std::underflow_error& e) {
        std::cout << name << " empty case handled: "
                  << e.what() << "\n";
    }
}

void demoStack() {
    std::cout << "\n1. Stacks\n";

    ArrayStack arrayStack;
    showEmptyCase("ArrayStack", [&] {
        arrayStack.pop();
    });

    for (int i = 1; i <= 8; i++)
        arrayStack.push(i);

    std::cout << "Array top: " << arrayStack.top()
              << ", removed: " << arrayStack.pop()
              << ", " << arrayStack.pop() << "\n";

    LinkedStack linkedStack;
    showEmptyCase("LinkedStack", [&] {
        linkedStack.pop();
    });

    for (int i = 1; i <= 8; i++)
        linkedStack.push(i);

    std::cout << "Linked top: " << linkedStack.top()
              << ", removed: " << linkedStack.pop()
              << ", " << linkedStack.pop() << "\n";
}

void demoQueue() {
    std::cout << "\n2. Queues\n";

    ArrayQueue arrayQueue;
    showEmptyCase("ArrayQueue", [&] {
        arrayQueue.dequeue();
    });

    for (int i = 1; i <= 8; i++)
        arrayQueue.enqueue(i);

    std::cout << "Array front: " << arrayQueue.front()
              << ", removed: " << arrayQueue.dequeue()
              << ", " << arrayQueue.dequeue() << "\n";

    LinkedQueue linkedQueue;
    showEmptyCase("LinkedQueue", [&] {
        linkedQueue.dequeue();
    });

    for (int i = 1; i <= 8; i++)
        linkedQueue.enqueue(i);

    std::cout << "Linked front: " << linkedQueue.front()
              << ", removed: " << linkedQueue.dequeue()
              << ", " << linkedQueue.dequeue() << "\n";
}

void demoDeque() {
    std::cout << "\n3. Deques\n";

    ArrayDeque arrayDeque;
    showEmptyCase("ArrayDeque", [&] {
        arrayDeque.popFront();
    });

    arrayDeque.pushFront(2);
    arrayDeque.pushBack(3);
    arrayDeque.pushFront(1);
    arrayDeque.pushBack(4);
    arrayDeque.pushFront(0);
    arrayDeque.pushBack(5);
    arrayDeque.popFront();
    arrayDeque.popBack();
    arrayDeque.pushFront(-1);
    arrayDeque.pushBack(6);

    std::cout << "Array front: " << arrayDeque.front()
              << ", back: " << arrayDeque.back() << "\n";

    LinkedDeque linkedDeque;
    showEmptyCase("LinkedDeque", [&] {
        linkedDeque.popBack();
    });

    linkedDeque.pushFront(2);
    linkedDeque.pushBack(3);
    linkedDeque.pushFront(1);
    linkedDeque.pushBack(4);
    linkedDeque.pushFront(0);
    linkedDeque.pushBack(5);
    linkedDeque.popFront();
    linkedDeque.popBack();
    linkedDeque.pushFront(-1);
    linkedDeque.pushBack(6);

    std::cout << "Linked front: " << linkedDeque.front()
              << ", back: " << linkedDeque.back() << "\n";
}

int main() {
    std::cout << "Stacks, Queues, and Deques\n";

    demoStack();
    demoQueue();
    demoDeque();

    std::cout << R"(

Complexity:
Array operations are O(1) because the arrays have fixed size.
Linked operations are O(1) because pointers reach the needed ends.
A dynamically resized array could require O(n) resizing.
)";

    return 0;
}