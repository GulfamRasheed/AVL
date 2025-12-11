#include <iostream>
using namespace std;


class Node {
public:
    int data;
    Node* left;
    Node* right;
    int height;

    Node(int val) {
        data = val;
        left = nullptr;
        right = nullptr;
        height = 1;
    }
};

class AVLTree {
private:
    Node* root;

    int getHeight(Node* node) {
        if (node != nullptr)
            return node->height;
        else
            return 0;
    }

    int maxValue(int a, int b) {
        if (a > b) return a;
        else return b;
    }

    Node* rightRotate(Node* y) {
        Node* x = y->left;
        Node* T2 = x->right;

        x->right = y;
        y->left = T2;

        y->height = maxValue(getHeight(y->left), getHeight(y->right)) + 1;
        x->height = maxValue(getHeight(x->left), getHeight(x->right)) + 1;

        return x;
    }

    Node* leftRotate(Node* x) {
        Node* y = x->right;
        Node* T2 = y->left;

        y->left = x;
        x->right = T2;

        x->height = maxValue(getHeight(x->left), getHeight(x->right)) + 1;
        y->height = maxValue(getHeight(y->left), getHeight(y->right)) + 1;

        return y;
    }

    int getBalance(Node* node) {
        if (node != nullptr)
            return getHeight(node->left) - getHeight(node->right);
        else
            return 0;
    }

    Node* insertNode(Node* node, int key) {
        if (node == nullptr)
            return new Node(key);

        if (key < node->data)
            node->left = insertNode(node->left, key);
        else if (key > node->data)
            node->right = insertNode(node->right, key);
        else
            return node; 

        node->height = 1 + maxValue(getHeight(node->left), getHeight(node->right));
        int balance = getBalance(node);

        if (balance > 1 && key < node->left->data)
            return rightRotate(node);
        if (balance < -1 && key > node->right->data)
            return leftRotate(node);
        if (balance > 1 && key > node->left->data) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }
        if (balance < -1 && key < node->right->data) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    Node* minValueNode(Node* node) {
        Node* current = node;
        while (current->left != nullptr)
            current = current->left;
        return current;
    }

    Node* maxValueNode(Node* node) {
        Node* current = node;
        while (current->right != nullptr)
            current = current->right;
        return current;
    }

    Node* deleteNode(Node* node, int key) {
        if (node == nullptr)
            return node;

        if (key < node->data)
            node->left = deleteNode(node->left, key);
        else if (key > node->data)
            node->right = deleteNode(node->right, key);
        else {
            if (node->left == nullptr || node->right == nullptr) {
                Node* temp;
                if (node->left != nullptr)
                    temp = node->left;
                else
                    temp = node->right;

                if (temp == nullptr) {
                    temp = node;
                    node = nullptr;
                } else {
                    *node = *temp;
                }
                delete temp;
            } else {
                Node* temp = minValueNode(node->right);
                node->data = temp->data;
                node->right = deleteNode(node->right, temp->data);
            }
        }

        if (node == nullptr)
            return node;

        node->height = 1 + maxValue(getHeight(node->left), getHeight(node->right));
        int balance = getBalance(node);

        if (balance > 1 && getBalance(node->left) >= 0)
            return rightRotate(node);
        if (balance > 1 && getBalance(node->left) < 0) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }
        if (balance < -1 && getBalance(node->right) <= 0)
            return leftRotate(node);
        if (balance < -1 && getBalance(node->right) > 0) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    void inorder(Node* node) {
        if (node != nullptr) {
            inorder(node->left);
            cout << node->data << " ";
            inorder(node->right);
        }
    }

    void preorder(Node* node) {
        if (node != nullptr) {
            cout << node->data << " ";
            preorder(node->left);
            preorder(node->right);
        }
    }

    void postorder(Node* node) {
        if (node != nullptr) {
            postorder(node->left);
            postorder(node->right);
            cout << node->data << " ";
        }
    }

    bool search(Node* node, int key) {
        if (node == nullptr)
            return false;
        if (node->data == key)
            return true;
        else if (key < node->data)
            return search(node->left, key);
        else
            return search(node->right, key);
    }

    Node* successor(Node* node, int key) {
        Node* current = node;
        Node* succ = nullptr;
        while (current != nullptr) {
            if (key < current->data) {
                succ = current;
                current = current->left;
            } else if (key > current->data) {
                current = current->right;
            } else {
                if (current->right != nullptr) {
                    Node* temp = current->right;
                    while (temp->left != nullptr)
                        temp = temp->left;
                    succ = temp;
                }
                break;
            }
        }
        return succ;
    }

    Node* predecessor(Node* node, int key) {
        Node* current = node;
        Node* pred = nullptr;
        while (current != nullptr) {
            if (key > current->data) {
                pred = current;
                current = current->right;
            } else if (key < current->data) {
                current = current->left;
            } else {
                if (current->left != nullptr) {
                    Node* temp = current->left;
                    while (temp->right != nullptr)
                        temp = temp->right;
                    pred = temp;
                }
                break;
            }
        }
        return pred;
    }

public:
    AVLTree() { root = nullptr; }

    void insert(int key) { root = insertNode(root, key); }
    void Delete(int key) { root = deleteNode(root, key); }

    void inorder() { inorder(root); cout << endl; }
    void preorder() { preorder(root); cout << endl; }
    void postorder() { postorder(root); cout << endl; }

    bool search(int key) { return search(root, key); }

    int minValue() {
        Node* temp = root;
        if (temp == nullptr) return -1;
        while (temp->left != nullptr) temp = temp->left;
        return temp->data;
    }

    int maxValue() {
        Node* temp = root;
        if (temp == nullptr) return -1;
        while (temp->right != nullptr) temp = temp->right;
        return temp->data;
    }

    void Successor(int key) {
        Node* s = successor(root, key);
        if (s != nullptr) cout << "Successor of " << key << " is " << s->data << endl;
        else cout << "No successor for " << key << endl;
    }

    void Predecessor(int key) {
        Node* p = predecessor(root, key);
        if (p != nullptr) cout << "Predecessor of " << key << " is " << p->data << endl;
        else cout << "No predecessor for " << key << endl;
    }
};

int main() {
    AVLTree tree;

    tree.insert(50);
    tree.insert(30);
    tree.insert(70);
    tree.insert(20);
    tree.insert(40);
    tree.insert(60);
    tree.insert(80);
    tree.insert(10);
    tree.insert(25);
    tree.insert(35);

    cout << "Inorder: "; tree.inorder();
    cout << "Preorder: "; tree.preorder();
    cout << "Postorder: "; tree.postorder();

    cout << "Search 40: " << tree.search(40) << endl;
    cout << "Min: " << tree.minValue() << ", Max: " << tree.maxValue() << endl;

    tree.Successor(50);
    tree.Predecessor(50);

    tree.Delete(30);
    cout << "Inorder after deleting 30: "; tree.inorder();

    return 0;
}