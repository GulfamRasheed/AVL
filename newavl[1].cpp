#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
using namespace std;

struct AVLNode
{
    int data, height;
    int count;              // for handling duplicates
    AVLNode *left, *right;

    AVLNode(int data, AVLNode *left = NULL, AVLNode *right = NULL)
    {
        this->data = data;
        this->left = left;
        this->right = right;
        this->height = 0;
        this->count = 1;
    }
};

int max(const int a, const int b)
{
    return (a < b) ? b : a;
}

class BST
{
    AVLNode *root;

public:
    BST()
    {
        root = NULL;
    }

    // --------------------------------------------------
    // BASIC UTILITIES
    // --------------------------------------------------

    int getHeight(AVLNode *t) const
    {
        if (!t)
            return -1;
        return t->height;
    }

    int getBalance(AVLNode *t)
    {
        if (!t)
            return 0;
        return getHeight(t->left) - getHeight(t->right);
    }

    int getHeight() const
    {
        if (!root)
            return 0;
        return max(getHeight(root->left), getHeight(root->right)) + 1;
    }

    // --------------------------------------------------
    // ROTATIONS
    // --------------------------------------------------

    AVLNode *leftRotation(AVLNode *x)
    {
        AVLNode *y = x->right;
        AVLNode *T2 = y->left;

        y->left = x;
        x->right = T2;

        x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
        y->height = max(getHeight(y->left), getHeight(y->right)) + 1;

        return y;
    }

    AVLNode *rightRotation(AVLNode *y)
    {
        AVLNode *x = y->left;
        AVLNode *T2 = x->right;

        x->right = y;
        y->left = T2;

        y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
        x->height = max(getHeight(x->left), getHeight(x->right)) + 1;

        return x;
    }

    AVLNode *balanceNode(AVLNode *node)
    {
        int balance = getBalance(node);

        // Left Left
        if (balance > 1 && getBalance(node->left) >= 0)
            return rightRotation(node);

        // Left Right
        if (balance > 1 && getBalance(node->left) < 0)
        {
            node->left = leftRotation(node->left);
            return rightRotation(node);
        }

        // Right Right
        if (balance < -1 && getBalance(node->right) <= 0)
            return leftRotation(node);

        // Right Left
        if (balance < -1 && getBalance(node->right) > 0)
        {
            node->right = rightRotation(node->right);
            return leftRotation(node);
        }

        return node;
    }

    // --------------------------------------------------
    // INSERTION WITH DUPLICATE HANDLING
    // --------------------------------------------------

    AVLNode *insert(int value, AVLNode *node)
    {
        if (node == NULL)
            return new AVLNode(value);

        if (value < node->data)
            node->left = insert(value, node->left);
        else if (value > node->data)
            node->right = insert(value, node->right);
        else
        {
            node->count++;
            return node;
        }

        node->height = 1 + max(getHeight(node->left), getHeight(node->right));
        return balanceNode(node);
    }

    void insert(int value)
    {
        root = insert(value, root);
    }

    // --------------------------------------------------
    // DELETION
    // --------------------------------------------------

    AVLNode *findMin(AVLNode *node)
    {
        while (node->left != NULL)
            node = node->left;
        return node;
    }

    AVLNode *remove(int value, AVLNode *node)
    {
        if (!node)
            return node;

        if (value < node->data)
            node->left = remove(value, node->left);
        else if (value > node->data)
            node->right = remove(value, node->right);
        else
        {
            if (node->count > 1)
            {
                node->count--;
                return node;
            }

            if (!node->left || !node->right)
            {
                AVLNode *temp = node->left ? node->left : node->right;
                delete node;
                return temp;
            }

            AVLNode *temp = findMin(node->right);
            node->data = temp->data;
            node->count = temp->count;
            temp->count = 1;
            node->right = remove(temp->data, node->right);
        }

        node->height = 1 + max(getHeight(node->left), getHeight(node->right));
        return balanceNode(node);
    }

    void remove(int value)
    {
        root = remove(value, root);
    }

    // --------------------------------------------------
    // SEARCHING
    // --------------------------------------------------

    bool search(int key)
    {
        AVLNode *temp = root;

        while (temp != NULL)
        {
            if (key == temp->data)
                return true;
            else if (key < temp->data)
                temp = temp->left;
            else
                temp = temp->right;
        }
        return false;
    }

    // --------------------------------------------------
    // TRAVERSALS
    // --------------------------------------------------

    void inorder(AVLNode *node)
    {
        if (node)
        {
            inorder(node->left);
            cout << node->data << "(" << node->count << ") ";
            inorder(node->right);
        }
    }

    void preorder(AVLNode *node)
    {
        if (node)
        {
            cout << node->data << "(" << node->count << ") ";
            preorder(node->left);
            preorder(node->right);
        }
    }

    void postorder(AVLNode *node)
    {
        if (node)
        {
            postorder(node->left);
            postorder(node->right);
            cout << node->data << "(" << node->count << ") ";
        }
    }

    void levelOrder()
    {
        if (!root)
            return;

        queue<AVLNode *> q;
        q.push(root);

        while (!q.empty())
        {
            AVLNode *temp = q.front();
            q.pop();
            cout << temp->data << "(" << temp->count << ") ";

            if (temp->left)
                q.push(temp->left);
            if (temp->right)
                q.push(temp->right);
        }
        cout << endl;
    }

    void inorder()
    {
        inorder(root);
        cout << endl;
    }

    void preorder()
    {
        preorder(root);
        cout << endl;
    }

    void postorder()
    {
        postorder(root);
        cout << endl;
    }

    

    int countNodes(AVLNode *node)
    {
        if (node == NULL)
            return 0;
        return node->count + countNodes(node->left) + countNodes(node->right);
    }

    int countNodes()
    {
        return countNodes(root);
    }

    bool isBalanced(AVLNode *node)
    {
        if (node == NULL)
            return true;

        int balance = getBalance(node);
        if (balance > 1 || balance < -1)
            return false;

        return isBalanced(node->left) && isBalanced(node->right);
    }

    bool isBalanced()
    {
        return isBalanced(root);
    }

    int findMin()
    {
        AVLNode *temp = root;
        while (temp->left != NULL)
            temp = temp->left;
        return temp->data;
    }

    int findMax()
    {
        AVLNode *temp = root;
        while (temp->right != NULL)
            temp = temp->right;
        return temp->data;
    }

    bool isBST(AVLNode *node, int min, int max)
    {
        if (node == NULL)
            return true;

        if (node->data < min || node->data > max)
            return false;

        return isBST(node->left, min, node->data - 1) &&
               isBST(node->right, node->data + 1, max);
    }

    bool isValidBST()
    {
        return isBST(root, INT_MIN, INT_MAX);
    }

    int findKthSmallest(AVLNode *node, int &k)
    {
        if (!node)
            return -1;

        int left = findKthSmallest(node->left, k);
        if (left != -1)
            return left;

        k -= node->count;
        if (k <= 0)
            return node->data;

        return findKthSmallest(node->right, k);
    }

    int kthSmallest(int k)
    {
        return findKthSmallest(root, k);
    }

    // --------------------------------------------------
    // DESTRUCTOR
    // --------------------------------------------------

    void removeNodes(AVLNode *node)
    {
        if (node != NULL)
        {
            removeNodes(node->left);
            removeNodes(node->right);
            delete node;
        }
    }

    ~BST()
    {
        removeNodes(root);
    }
};
int main()
{
    BST tree;

    tree.insert(10);
    tree.insert(20);
    tree.insert(30);
    tree.insert(20); // duplicate
    tree.insert(40);
    tree.insert(50);
    tree.insert(25);

    cout << "Inorder traversal: ";
    tree.inorder();

    cout << "Preorder traversal: ";
    tree.preorder();

    cout << "Postorder traversal: ";
    tree.postorder();

    cout << "Level order traversal: ";
    tree.levelOrder();

    cout << "Tree height: " << tree.getHeight() << endl;
    cout << "Total nodes (including duplicates): " << tree.countNodes() << endl;
    cout << "Is balanced: " << (tree.isBalanced() ? "Yes" : "No") << endl;
    cout << "Is valid BST: " << (tree.isValidBST() ? "Yes" : "No") << endl;

    int k = 3;
    cout << k << "th smallest element: " << tree.kthSmallest(k) << endl;

    tree.remove(20);
    cout << "Inorder traversal after deleting 20: ";
    tree.inorder();

    return 0;
}
