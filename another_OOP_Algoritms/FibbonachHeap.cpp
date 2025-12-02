
#include <iostream>
#include <limits>

class FibonacciHeap {
private:
    class Node; 
    class LinkedList;

    class Node {
    public:
        int key;
        Node* parent;
        LinkedList* child; 
        Node* left;
        Node* right;
        int degree;
        bool mark;

        Node(int k) : key(k), parent(nullptr), child(nullptr), left(this), right(this), degree(0), mark(false) {}
        ~Node(); 
    };


    class LinkedList {
    private:
        Node* head;
        size_t size;

    public:
        LinkedList() : head(nullptr), size(0) {}

        void insertNode(Node* node);
        void removeNode(Node* node);

        bool isEmpty() const { return head == nullptr; }
        size_t getSize() const { return size; }
        Node* getHead() const { return head; }

        ~LinkedList();
    };

    Node* minNode;
    int nodeCount;


public:
    FibonacciHeap() : minNode(nullptr), nodeCount(0) {}

    
    void insertNode(Node* node);
    void removeNode(Node* node); 
    void consolidate();
    void cascadingCut(Node* node);

    // Основные операции
    void insert(int key);
    Node* findMin();
    int extractMin();
    void decreaseKey(Node* node, int newKey);
    void deleteNode(Node* node);

    bool isEmpty() const { return minNode == nullptr; }
    int size() const { return nodeCount; }

    ~FibonacciHeap();

    void printHeap() const;
};


void FibonacciHeap::LinkedList::insertNode(Node* node) {
    if (head == nullptr) {
        head = node;
    } else {
        node->right = head->right;
        node->left = head;
        head->right->left = node;
        head->right = node;
    }
    size++;
}

void FibonacciHeap::LinkedList::removeNode(Node* node) {
    if (node == node->right) {
        head = nullptr;
    } else {
        node->left->right = node->right;
        node->right->left = node->left;

        if (node == head) {
            head = node->right;
        }
    }
    size--;
}

FibonacciHeap::LinkedList::~LinkedList() {
    if(head == nullptr)
        return;

    Node* current = head->right;
    while (current != head)
    {
        Node* toDelete = current;
        current = current->right;
        delete toDelete;
    }

    delete head;
}

void FibonacciHeap::insertNode(Node* node) {
    if (minNode == nullptr) {
        minNode = node;
    } else {
        node->right = minNode->right;
        node->left = minNode;
        minNode->right->left = node;
        minNode->right = node;

        if (node->key < minNode->key) {
            minNode = node;
        }
    }
    nodeCount++;
}

void FibonacciHeap::removeNode(Node* node) {
    if (node == node->right) {
        minNode = nullptr;
    } else {
        node->left->right = node->right;
        node->right->left = node->left;

        if (node == minNode) {
            minNode = node->right;
    }
    nodeCount--;
}

void FibonacciHeap::consolidate() {
    if (minNode == nullptr) return;

    int maxDegree = static_cast<int>(log2(nodeCount)) + 1;

    Node** degreeTable = new Node*[maxDegree]();
    Node* current = minNode;
    Node* next;

    do {
        next = current->right; 

        Node* x = current;
        int degree = x->degree;

        while (degreeTable[degree] != nullptr) {
            Node* y = degreeTable[degree];

            if (x->key > y->key) {
                std::swap(x, y); 
            }

             removeNode(y);
            y->left = y->right = y;

            y->parent = x;
            y->mark = false;

            if (x->child == nullptr) {
                x->child = new LinkedList();
            }
            x->child->insertNode(y);

            x->degree++;
            degreeTable[degree] = nullptr;
            degree++;
        }

        degreeTable[degree] = x;

        current = next;
    } while (current != minNode);

    minNode = nullptr;
    for (int i = 0; i < maxDegree; ++i) {
        if (degreeTable[i] != nullptr) {
            degreeTable[i]->left = degreeTable[i]->right = degreeTable[i];
            degreeTable[i]->parent = nullptr;

            if (minNode == nullptr) {
                minNode = degreeTable[i];
            } else {
                degreeTable[i]->right = minNode->right;
                degreeTable[i]->left = minNode;
                minNode->right->left = degreeTable[i];
                minNode->right = degreeTable[i];

                if (degreeTable[i]->key < minNode->key) {
                    minNode = degreeTable[i];
                }
            }
        }
    }

    delete[] degreeTable;
}

void FibonacciHeap::cascadingCut(Node* node) {
    Node* parent = node->parent;
    if (parent == nullptr) return;

    if (node->mark == false) {
        node->mark = true;
    } else {
        removeNode(node);
        node->parent = nullptr;
        insertNode(node);

        cascadingCut(parent);
    }
}

void FibonacciHeap::insert(int key) {
    Node* newNode = new Node(key);
    insertNode(newNode);
}

FibonacciHeap::Node* FibonacciHeap::findMin() {
    return minNode;
}

int FibonacciHeap::extractMin() {
    if (minNode == nullptr) {
        return std::numeric_limits<int>::max();
    }

    Node* min = minNode;
    int minValue = min->key;

    if (min->child != nullptr) {
        Node* child = min->child->getHead();

        if (child != nullptr) {
          Node* nextChild = child->right;

          do {
            nextChild = child->right;
            child->parent = nullptr;

            child->right = minNode->right;
            child->left = minNode;
            minNode->right->left = child;
            minNode->right = child;

            child = nextChild;
          } while (child != min->child->getHead());
        }
    }
    removeNode(min);

    if (min == min->right) {
        minNode = nullptr;
    } else {
        minNode = min->right;
        consolidate();
    }

    delete min;
    return minValue;
}

void FibonacciHeap::decreaseKey(Node* node, int newKey) {
    if (newKey > node->key) {
        std::cerr << "Error: new key is greater than current key\n";
        return;
    }

    node->key = newKey;
    Node* parent = node->parent;

    if (parent != nullptr && node->key < parent->key) {
        removeNode(node);
        node->parent = nullptr;
        insertNode(node);

        cascadingCut(parent);

        if (node->key < minNode->key) {
            minNode = node;
        }
    }
    else if (node->key < minNode->key)
    {
        minNode = node;
    }
}

void FibonacciHeap::deleteNode(Node* node) {
    decreaseKey(node, std::numeric_limits<int>::min());
    extractMin(); 
}

// Деструктор для Node
FibonacciHeap::Node::~Node() {
    if (child != nullptr) {
        delete child;
        child = nullptr;
    }
}

FibonacciHeap::~FibonacciHeap() {
    while (minNode != nullptr) {
        extractMin();
    }
}

void FibonacciHeap::printHeap() const {
    if (minNode == nullptr) {
        std::cout << "Heap is empty.\n";
        return;
    }

    std::cout << "Heap contents:\n";
    Node* current = minNode;
    do {
        std::cout << "Key: " << current->key << ", Degree: " << current->degree;
        if (current == minNode) std::cout << " (Min)";
        std::cout << std::endl;

        std::cout << "   Children:\n";
        if (current->child != nullptr) {
            Node* child = current->child->getHead();
            Node* originalChild = child;

            if (child != nullptr){
                do {
                    std::cout << "      Key: " << child->key << std::endl;
                    child = child->right;
                } while (child != originalChild);
            }
            else {
              std::cout << "       None \n";
            }

        } else {
            std::cout << "      None\n";
        }

        current = current->right;
    } while (current != minNode);
}


int main() {
    FibonacciHeap heap;
    heap.insert(3);
    heap.insert(1);
    heap.insert(4);
    heap.insert(2);
    heap.insert(5);

    heap.printHeap();
    std::cout << "Min: " << heap.extractMin() << std::endl;
    heap.printHeap();
    std::cout << "Min: " << heap.extractMin() << std::endl;
    heap.printHeap();

    return 0;
}
