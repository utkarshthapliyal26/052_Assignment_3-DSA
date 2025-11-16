#include <bits/stdc++.h>
using namespace std;

struct Building {
    string name;
    int block;
    string dept;
};

struct BSTNode {
    Building data;
    BSTNode* left;
    BSTNode* right;
    BSTNode(Building b) : data(b), left(NULL), right(NULL) {}
};

class BST {
public:
    BSTNode* root;
    BST() { root = NULL; }

    BSTNode* insertNode(BSTNode* node, Building b) {
        if (!node) return new BSTNode(b);
        if (b.block < node->data.block) node->left = insertNode(node->left, b);
        else node->right = insertNode(node->right, b);
        return node;
    }

    void insert(Building b) {
        root = insertNode(root, b);
    }

    bool search(BSTNode* node, int block) {
        if (!node) return false;
        if (node->data.block == block) return true;
        if (block < node->data.block) return search(node->left, block);
        return search(node->right, block);
    }

    void inorder(BSTNode* node) {
        if (!node) return;
        inorder(node->left);
        cout << node->data.name << " ";
        inorder(node->right);
    }

    void preorder(BSTNode* node) {
        if (!node) return;
        cout << node->data.name << " ";
        preorder(node->left);
        preorder(node->right);
    }

    void postorder(BSTNode* node) {
        if (!node) return;
        postorder(node->left);
        postorder(node->right);
        cout << node->data.name << " ";
    }

    int height(BSTNode* node) {
        if (!node) return 0;
        return 1 + max(height(node->left), height(node->right));
    }
};

struct AVLNode {
    Building data;
    AVLNode* left;
    AVLNode* right;
    int height;
    AVLNode(Building b) : data(b), left(NULL), right(NULL), height(1) {}
};

class AVL {
public:
    AVLNode* root;
    AVL() { root = NULL; }

    int getHeight(AVLNode* n) { return n ? n->height : 0; }

    int getBalance(AVLNode* n) { return n ? getHeight(n->left) - getHeight(n->right) : 0; }

    AVLNode* rightRotate(AVLNode* y) {
        cout << "RR rotation\n";
        AVLNode* x = y->left;
        AVLNode* T2 = x->right;
        x->right = y;
        y->left = T2;
        y->height = 1 + max(getHeight(y->left), getHeight(y->right));
        x->height = 1 + max(getHeight(x->left), getHeight(x->right));
        return x;
    }

    AVLNode* leftRotate(AVLNode* x) {
        cout << "LL rotation\n";
        AVLNode* y = x->right;
        AVLNode* T2 = y->left;
        y->left = x;
        x->right = T2;
        x->height = 1 + max(getHeight(x->left), getHeight(x->right));
        y->height = 1 + max(getHeight(y->left), getHeight(y->right));
        return y;
    }

    AVLNode* insertNode(AVLNode* node, Building b) {
        if (!node) return new AVLNode(b);

        if (b.block < node->data.block) node->left = insertNode(node->left, b);
        else node->right = insertNode(node->right, b);

        node->height = 1 + max(getHeight(node->left), getHeight(node->right));

        int balance = getBalance(node);

        if (balance > 1 && b.block < node->left->data.block) return rightRotate(node);
        if (balance < -1 && b.block > node->right->data.block) return leftRotate(node);
        if (balance > 1 && b.block > node->left->data.block) {
            cout << "LR rotation\n";
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }
        if (balance < -1 && b.block < node->right->data.block) {
            cout << "RL rotation\n";
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    void insert(Building b) {
        root = insertNode(root, b);
    }

    void inorder(AVLNode* node) {
        if (!node) return;
        inorder(node->left);
        cout << node->data.name << " ";
        inorder(node->right);
    }

    int heightTree(AVLNode* node) {
        return node ? node->height : 0;
    }
};

int main() {
    vector<Building> buildings = {
        {"Admin", 30, "Management"},
        {"Library", 10, "General"},
        {"CSE Block", 40, "CSE"},
        {"ECE Block", 25, "ECE"},
        {"Mechanical", 35, "ME"}
    };

    BST bst;
    AVL avl;

    for (auto b : buildings) {
        bst.insert(b);
        avl.insert(b);
    }

    cout << "BST inorder: ";
    bst.inorder(bst.root);
    cout << "\nBST preorder: ";
    bst.preorder(bst.root);
    cout << "\nBST postorder: ";
    bst.postorder(bst.root);
    cout << "\n\nAVL inorder: ";
    avl.inorder(avl.root);

    cout << "\n\nBST height: " << bst.height(bst.root);
    cout << "\nAVL height: " << avl.heightTree(avl.root);
}
