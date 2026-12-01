// CMP2003 - Data Structures
// Lab 7 - Stacks and Queues

#include <cassert>
#include <iostream>
#include <string>

using namespace std;

// Q1-Q2: Array stack
template <class Type>
class stackType {
public:
    stackType(int stackSize = 100);
    ~stackType();
    stackType(const stackType&) = delete;
    stackType& operator=(const stackType&) = delete;

    void initializeStack();
    bool isEmptyStack() const;
    bool isFullStack() const;
    int size() const;

    void push(const Type& newItem);
    Type top() const;
    void pop();

protected:
    int maxStackSize;
    int stackTop;
    Type* list;
};

template <class Type>
stackType<Type>::stackType(int stackSize)
    : maxStackSize(stackSize > 0 ? stackSize : 100),
      stackTop(0),
      list(new Type[maxStackSize]) {}

template <class Type>
stackType<Type>::~stackType() {
    delete[] list;
}

template <class Type>
void stackType<Type>::initializeStack() {
    stackTop = 0;
}

template <class Type>
bool stackType<Type>::isEmptyStack() const {
    return stackTop == 0;
}

template <class Type>
bool stackType<Type>::isFullStack() const {
    return stackTop == maxStackSize;
}

template <class Type>
int stackType<Type>::size() const {
    return stackTop;
}

template <class Type>
void stackType<Type>::push(const Type& newItem) {
    if (isFullStack()) {
        cerr << "Cannot push onto a full stack.\n";
        return;
    }

    list[stackTop] = newItem;
    ++stackTop;
}

template <class Type>
Type stackType<Type>::top() const {
    assert(!isEmptyStack());
    return list[stackTop - 1];
}

template <class Type>
void stackType<Type>::pop() {
    if (isEmptyStack()) {
        cerr << "Cannot pop from an empty stack.\n";
        return;
    }

    --stackTop;
}

// Q3: Linked stack
template <class Type>
struct nodeType {
    Type info;
    nodeType<Type>* link;
};

template <class Type>
class linkedStackType {
public:
    linkedStackType();
    ~linkedStackType();
    linkedStackType(const linkedStackType&) = delete;
    linkedStackType& operator=(const linkedStackType&) = delete;

    void initializeStack();
    bool isEmptyStack() const;

    void push(const Type& newItem);
    Type top() const;
    void pop();

protected:
    nodeType<Type>* stackTop;
};

template <class Type>
linkedStackType<Type>::linkedStackType() : stackTop(nullptr) {}

template <class Type>
linkedStackType<Type>::~linkedStackType() {
    initializeStack();
}

template <class Type>
void linkedStackType<Type>::initializeStack() {
    while (stackTop != nullptr) {
        nodeType<Type>* oldTop = stackTop;
        stackTop = stackTop->link;
        delete oldTop;
    }
}

template <class Type>
bool linkedStackType<Type>::isEmptyStack() const {
    return stackTop == nullptr;
}

template <class Type>
void linkedStackType<Type>::push(const Type& newItem) {
    stackTop = new nodeType<Type>{newItem, stackTop};
}

template <class Type>
Type linkedStackType<Type>::top() const {
    assert(!isEmptyStack());
    return stackTop->info;
}

template <class Type>
void linkedStackType<Type>::pop() {
    if (isEmptyStack()) {
        cerr << "Cannot pop from an empty stack.\n";
        return;
    }

    nodeType<Type>* oldTop = stackTop;
    stackTop = stackTop->link;
    delete oldTop;
}

// Q4-Q5: Circular array queue
template <class Type>
class queueType {
public:
    queueType(int queueSize = 100);
    ~queueType();
    queueType(const queueType&) = delete;
    queueType& operator=(const queueType&) = delete;

    void initializeQueue();
    bool isEmptyQueue() const;
    bool isFullQueue() const;
    int size() const;

    void addQueue(const Type& newItem);
    Type front() const;
    Type back() const;
    void deleteQueue();

protected:
    int maxQueueSize;
    int count;
    int queueFront;
    int queueRear;
    Type* list;
};

template <class Type>
queueType<Type>::queueType(int queueSize)
    : maxQueueSize(queueSize > 0 ? queueSize : 100),
      list(new Type[maxQueueSize]) {
    initializeQueue();
}

template <class Type>
queueType<Type>::~queueType() {
    delete[] list;
}

template <class Type>
void queueType<Type>::initializeQueue() {
    queueFront = 0;
    queueRear = maxQueueSize - 1;
    count = 0;
}

template <class Type>
bool queueType<Type>::isEmptyQueue() const {
    return count == 0;
}

template <class Type>
bool queueType<Type>::isFullQueue() const {
    return count == maxQueueSize;
}

template <class Type>
int queueType<Type>::size() const {
    return count;
}

template <class Type>
void queueType<Type>::addQueue(const Type& newItem) {
    if (isFullQueue()) {
        cerr << "Cannot add to a full queue.\n";
        return;
    }

    const int nextRear = (queueRear + 1) % maxQueueSize;
    list[nextRear] = newItem;
    queueRear = nextRear;
    ++count;
}

template <class Type>
Type queueType<Type>::front() const {
    assert(!isEmptyQueue());
    return list[queueFront];
}

template <class Type>
Type queueType<Type>::back() const {
    assert(!isEmptyQueue());
    return list[queueRear];
}

template <class Type>
void queueType<Type>::deleteQueue() {
    if (isEmptyQueue()) {
        cerr << "Cannot delete from an empty queue.\n";
        return;
    }

    queueFront = (queueFront + 1) % maxQueueSize;
    --count;
}

// Q6: Linked queue
template <class Type>
class linkedQueueType {
public:
    linkedQueueType();
    ~linkedQueueType();
    linkedQueueType(const linkedQueueType&) = delete;
    linkedQueueType& operator=(const linkedQueueType&) = delete;

    void initializeQueue();
    bool isEmptyQueue() const;

    void addQueue(const Type& newItem);
    void deleteQueue();
    Type front() const;
    Type back() const;

protected:
    nodeType<Type>* queueFront;
    nodeType<Type>* queueRear;
};

template <class Type>
linkedQueueType<Type>::linkedQueueType()
    : queueFront(nullptr), queueRear(nullptr) {}

template <class Type>
linkedQueueType<Type>::~linkedQueueType() {
    initializeQueue();
}

template <class Type>
void linkedQueueType<Type>::initializeQueue() {
    while (queueFront != nullptr) {
        nodeType<Type>* oldFront = queueFront;
        queueFront = queueFront->link;
        delete oldFront;
    }

    queueRear = nullptr;
}

template <class Type>
bool linkedQueueType<Type>::isEmptyQueue() const {
    return queueFront == nullptr;
}

template <class Type>
void linkedQueueType<Type>::addQueue(const Type& newItem) {
    nodeType<Type>* newNode = new nodeType<Type>{newItem, nullptr};

    if (isEmptyQueue()) {
        queueFront = newNode;
    } else {
        queueRear->link = newNode;
    }

    queueRear = newNode;
}

template <class Type>
void linkedQueueType<Type>::deleteQueue() {
    if (isEmptyQueue()) {
        cerr << "Cannot delete from an empty queue.\n";
        return;
    }

    nodeType<Type>* oldFront = queueFront;
    queueFront = queueFront->link;

    if (queueFront == nullptr) {
        queueRear = nullptr;
    }

    delete oldFront;
}

template <class Type>
Type linkedQueueType<Type>::front() const {
    assert(queueFront != nullptr);
    return queueFront->info;
}

template <class Type>
Type linkedQueueType<Type>::back() const {
    assert(queueRear != nullptr);
    return queueRear->info;
}

// Q7: Balanced brackets
bool isBalanced(const string& text) {
    linkedStackType<char> brackets;

    for (char ch : text) {
        switch (ch) {
            case '(':
            case '[':
            case '{':
                brackets.push(ch);
                break;

            case ')':
            case ']':
            case '}': {
                if (brackets.isEmptyStack()) {
                    return false;
                }

                const char opening = brackets.top();
                if ((ch == ')' && opening != '(') ||
                    (ch == ']' && opening != '[') ||
                    (ch == '}' && opening != '{')) {
                    return false;
                }

                brackets.pop();
                break;
            }

            default:
                break;
        }
    }

    return brackets.isEmptyStack();
}

#ifndef AUTOGRADING
int main() {
    stackType<int> stack(2);
    stack.push(10);
    stack.push(20);
    stack.pop();
    cout << "Array stack top: " << stack.top() << '\n';

    linkedStackType<string> linkedStack;
    linkedStack.push("a");
    linkedStack.push("b");
    cout << "Linked stack top: " << linkedStack.top() << '\n';
    linkedStack.pop();

    queueType<int> queue(2);
    queue.addQueue(1);
    queue.addQueue(2);
    queue.deleteQueue();
    queue.addQueue(3);
    cout << "Circular queue front and back: "
         << queue.front() << ' ' << queue.back() << '\n';

    linkedQueueType<int> linkedQueue;
    linkedQueue.addQueue(5);
    linkedQueue.deleteQueue();
    linkedQueue.addQueue(6);
    cout << "Linked queue front and back: "
         << linkedQueue.front() << ' ' << linkedQueue.back() << '\n';

    cout << boolalpha;
    cout << "{[()]}: " << isBalanced("{[()]}") << '\n';
    cout << "([)]: " << isBalanced("([)]") << '\n';

    return 0;
}
#endif
