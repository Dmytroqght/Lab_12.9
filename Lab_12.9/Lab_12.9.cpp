// Lab_12.9.cpp 
#include <iostream>
#include <windows.h>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
};

Node* createNode(int data) {
    Node* newNode = new Node();
    newNode->data = data;
    newNode->left = nullptr;
    newNode->right = nullptr;
    return newNode;
}

void insertBST(Node*& root, int data) {
    if (root == nullptr) {
        root = createNode(data);
        return;
    }
    if (data < root->data) {
        insertBST(root->left, data);
    }
    else if (data > root->data) {
        insertBST(root->right, data);
    }
}

Node* createBST(int count) {
    Node* root = nullptr;
    for (int i = 0; i < count; ++i) {
        int val;
        cout << "Введіть елемент " << i + 1 << ": ";
        cin >> val;
        insertBST(root, val);
    }
    return root;
}

void printTree(Node* root, int space, int currentVal = -1) {
    if (root == nullptr) return;

    space += 7;
    printTree(root->right, space, currentVal);

    cout << endl;
    for (int i = 7; i < space; i++) cout << " ";

    if (root->data == currentVal) {
        cout << "[" << root->data << "]\n";
    }
    else {
        cout << root->data << "\n";
    }

    printTree(root->left, space, currentVal);
}


int countTotalNodes(Node* root) {
    if (root == nullptr) return 0;
    return 1 + countTotalNodes(root->left) + countTotalNodes(root->right);
}

void storeNodes(Node* root, Node** nodes, int& index) {
    if (root == nullptr) return;
    storeNodes(root->left, nodes, index);
    nodes[index++] = root; // Записуємо вузол і збільшуємо індекс
    storeNodes(root->right, nodes, index);
}

Node* buildBalancedTree(Node** nodes, int start, int end) {
    if (start > end) return nullptr;
    int mid = (start + end) / 2;
    Node* root = nodes[mid];
    root->left = buildBalancedTree(nodes, start, mid - 1);
    root->right = buildBalancedTree(nodes, mid + 1, end);
    return root;
}

void balanceBST(Node*& root) {
    int totalNodes = countTotalNodes(root);
    if (totalNodes <= 1) return; // Нічого балансувати

    Node** nodes = new Node * [totalNodes];

    int index = 0;
    storeNodes(root, nodes, index);

    root = buildBalancedTree(nodes, 0, totalNodes - 1);

    delete[] nodes;
}
// -----------------------------------------------------

Node* findMin(Node* root) {
    while (root->left != nullptr) root = root->left;
    return root;
}

void deleteNode(Node*& root, int key) {
    if (root == nullptr) return;

    if (key < root->data) {
        deleteNode(root->left, key);
    }
    else if (key > root->data) {
        deleteNode(root->right, key);
    }
    else {
        if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            root = temp;
        }
        else if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            root = temp;
        }
        else {
            Node* temp = findMin(root->right);
            root->data = temp->data;
            deleteNode(root->right, temp->data);
        }
    }
}

// Видалення цілої гілки (вузла з усіма нащадками)
void destroyBranch(Node*& root) {
    if (root == nullptr) return;
    destroyBranch(root->left);
    destroyBranch(root->right);
    delete root;
    root = nullptr;
}

void deleteBranchByKey(Node*& root, int key) {
    if (root == nullptr) return;
    if (key < root->data) {
        deleteBranchByKey(root->left, key);
    }
    else if (key > root->data) {
        deleteBranchByKey(root->right, key);
    }
    else {
        destroyBranch(root);
    }
}

int countNodesAtLevel(Node* root, int currentLevel, int targetLevel) {
    if (root == nullptr) return 0;
    if (currentLevel == targetLevel) return 1;

    return countNodesAtLevel(root->left, currentLevel + 1, targetLevel) +
        countNodesAtLevel(root->right, currentLevel + 1, targetLevel);
}

int main() {
    SetConsoleOutputCP(CP_UTF8);



    Node* root = nullptr;
    int choice;
    int val, count, level;

    do {
        cout << "\n=== МЕНЮ БІНАРНОГО ДЕРЕВА ===" << endl;
        cout << "1. Створити БДП з N елементів" << endl;
        cout << "2. Додати новий елемент" << endl;
        cout << "3. Вивести дерево на екран" << endl;
        cout << "4. Збалансувати дерево" << endl;
        cout << "5. Видалити вузол (0, 1 або 2 нащадки)" << endl;
        cout << "6. Видалити гілку (з усіма нащадками)" << endl;
        cout << "7. Кількість елементів на N-ому рівні" << endl;
        cout << "0. Вихід" << endl;
        cout << "Ваш вибір: ";
        cin >> choice;

        switch (choice) {
        case 1:
            destroyBranch(root);
            cout << "Введіть кількість елементів: ";
            cin >> count;
            root = createBST(count);
            break;
        case 2:
            cout << "Введіть значення для додавання: ";
            cin >> val;
            insertBST(root, val);
            cout << "Дерево після додавання:" << endl;
            printTree(root, 0, val);
            break;
        case 3:
            cout << "Структура дерева:" << endl;
            printTree(root, 0);
            break;
        case 4:
            balanceBST(root);
            cout << "Дерево збалансовано." << endl;
            printTree(root, 0);
            break;
        case 5:
            cout << "Введіть значення вузла для видалення: ";
            cin >> val;
            deleteNode(root, val);
            cout << "Дерево після видалення:" << endl;
            printTree(root, 0);
            break;
        case 6:
            cout << "Введіть корінь гілки для видалення: ";
            cin >> val;
            deleteBranchByKey(root, val);
            cout << "Дерево після видалення гілки:" << endl;
            printTree(root, 0);
            break;
        case 7:
            cout << "Введіть рівень ієрархії (корінь = 1 рівень): ";
            cin >> level;
            count = countNodesAtLevel(root, 1, level);
            cout << "Кількість елементів на рівні " << level << " дорівнює: " << count << endl;
            break;
        case 0:
            destroyBranch(root);
            cout << "Вихід..." << endl;
            break;
        default:
            cout << "Невірний вибір!" << endl;
        }
    } while (choice != 0);

    return 0;
}