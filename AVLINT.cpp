#include <iostream>
#include <climits>
using namespace std;

class Node {
public:
    int data;
    int height;
    Node* left;
    Node* right;

    Node(int val) {
        data = val;
        height = 1;
        left = NULL;
        right = NULL;
    }
};

class AVL {
private:

    // -------------------- Basic Utility --------------------
    int getHeight(Node* node) {
        if (node == NULL) return 0;
        return node->height;
    }

    int getBalance(Node* node) {
        if (node == NULL) return 0;
        return getHeight(node->left) - getHeight(node->right);
    }

    int maxValue(int a, int b) {
        return (a > b) ? a : b;
    }

    // -------------------- Rotations --------------------
    Node* rightRotate(Node* y) {
        Node* x = y->left;
        Node* t2 = x->right;

        x->right = y;
        y->left = t2;

        y->height = maxValue(getHeight(y->left), getHeight(y->right)) + 1;
        x->height = maxValue(getHeight(x->left), getHeight(x->right)) + 1;

        return x;
    }

    Node* leftRotate(Node* x) {
        Node* y = x->right;
        Node* t2 = y->left;

        y->left = x;
        x->right = t2;

        x->height = maxValue(getHeight(x->left), getHeight(x->right)) + 1;
        y->height = maxValue(getHeight(y->left), getHeight(y->right)) + 1;

        return y;
    }

    // -------------------- Insert --------------------
    Node* insertNode(Node* node, int val) {
        if (node == NULL)
            return new Node(val);

        if (val < node->data)
            node->left = insertNode(node->left, val);
        else if (val > node->data)
            node->right = insertNode(node->right, val);
        else
            return node; // no duplicates

        node->height = maxValue(getHeight(node->left), getHeight(node->right)) + 1;

        int bal = getBalance(node);

        // Left Left
        if (bal > 1 && val < node->left->data)
            return rightRotate(node);

        // Right Right
        if (bal < -1 && val > node->right->data)
            return leftRotate(node);

        // Left Right
        if (bal > 1 && val > node->left->data) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        // Right Left
        if (bal < -1 && val < node->right->data) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    // -------------------- Delete --------------------
    Node* minNode(Node* node) {
        while (node->left != NULL)
            node = node->left;
        return node;
    }

    Node* deleteNode(Node* node, int val) {
        if (node == NULL)
            return node;

        if (val < node->data)
            node->left = deleteNode(node->left, val);
        else if (val > node->data)
            node->right = deleteNode(node->right, val);
        else {
            // Node with 1 child or no child
            if (node->left == NULL || node->right == NULL) {
                Node* temp = node->left ? node->left : node->right;

                if (temp == NULL) {
                    temp = node;
                    node = NULL;
                }
                else {
                    node->data = temp->data;
                    node->left = temp->left;
                    node->right = temp->right;
                }

                delete temp;
            }
            else {
                Node* temp = minNode(node->right);
                node->data = temp->data;
                node->right = deleteNode(node->right, temp->data);
            }
        }

        if (node == NULL)
            return NULL;

        node->height = maxValue(getHeight(node->left), getHeight(node->right)) + 1;

        int bal = getBalance(node);

        // LL
        if (bal > 1 && getBalance(node->left) >= 0)
            return rightRotate(node);

        // LR
        if (bal > 1 && getBalance(node->left) < 0) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        // RR
        if (bal < -1 && getBalance(node->right) <= 0)
            return leftRotate(node);

        // RL
        if (bal < -1 && getBalance(node->right) > 0) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    // -------------------- Count Nodes --------------------
    int count(Node* node) {
        if (node == NULL) return 0;
        return 1 + count(node->left) + count(node->right);
    }

    // -------------------- Traversals --------------------
    void inorderPrint(Node* node) {
        if (node == NULL) return;
        inorderPrint(node->left);
        cout << node->data << " ";
        inorderPrint(node->right);
    }

    void preorderPrint(Node* node) {
        if (node == NULL) return;
        cout << node->data << " ";
        preorderPrint(node->left);
        preorderPrint(node->right);
    }

    void postorderPrint(Node* node) {
        if (node == NULL) return;
        postorderPrint(node->left);
        postorderPrint(node->right);
        cout << node->data << " ";
    }

public:
    Node* root;

    AVL() {
        root = NULL;
    }


    void insert(int val) {
        root = insertNode(root, val);
    }

    void Delete(int val) {
        root = deleteNode(root, val);
    }

    void inorder() { inorderPrint(root); }
    void preorder() { preorderPrint(root); }
    void postorder() { postorderPrint(root); }

    int countNodes() { return count(root); }

    int height() { return getHeight(root); }
};

int main() {
    AVL tree;

    tree.insert(50);
    tree.insert(30);
    tree.insert(70);
    tree.insert(20);
    tree.insert(40);
    tree.insert(60);
    tree.insert(80);

    cout << "Inorder: "; 
    tree.inorder(); 
    cout << endl;

    cout << "Preorder: "; 
    tree.preorder(); 
    cout << endl;

    cout << "Postorder: "; 
    tree.postorder(); 
    cout << endl;

    cout << "Total nodes: " << tree.countNodes() << endl;
    cout << "Height: " << tree.height() << endl;

    tree.Delete(70);

    cout << "\nAfter deleting 70:\nInorder: ";
    tree.inorder();
    cout << endl;
    

    return 0;
}
