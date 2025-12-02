#include <iostream>
#include <queue>
#include <stdexcept>
#include <algorithm>
#include <random>
#include <set>

// ===================== BST =====================
class BST {
private:
    struct Node {
        int key;
        Node* left;
        Node* right;

        Node(int k) : key(k), left(nullptr), right(nullptr) {}
    };

    Node* root = nullptr;

    Node* insert(Node* node, int key) {
        if (!node) {
            return new Node(key);
        }
        if (key < node->key) {
            node->left = insert(node->left, key);
        } else if (key > node->key) {
            node->right = insert(node->right, key);
        }
       
        return node;
    }

    bool search(Node* node, int key) const {
        if (!node) return false;
        if (key == node->key) return true;
        if (key < node->key) return search(node->left, key);
        return search(node->right, key);
    }

    Node* findMinNode(Node* node) const {
        if (!node) return nullptr;
        while (node->left) node = node->left;
        return node;
    }

    Node* findMaxNode(Node* node) const {
        if (!node) return nullptr;
        while (node->right) node = node->right;
        return node;
    }

    int height(Node* node) const {
        if (!node) return 0;
        int hl = height(node->left);
        int hr = height(node->right);
        return 1 + (hl > hr ? hl : hr);
    }

    void inorder(Node* node) const {
        if (!node) return;
        inorder(node->left);
        std::cout << node->key << " ";
        inorder(node->right);
    }

    void destroy(Node* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

    Node* remove(Node* node, int key) {
        if (!node) return nullptr;
        if (key < node->key) {
            node->left = remove(node->left, key);
        } else if (key > node->key) {
            node->right = remove(node->right, key);
        } else {
            // silinecek node
            if (!node->left && !node->right) {
                delete node;
                return nullptr;
            } else if (!node->left) {
                Node* tmp = node->right;
                delete node;
                return tmp;
            } else if (!node->right) {
                Node* tmp = node->left;
                delete node;
                return tmp;
            } else {
                Node* succ = findMinNode(node->right);
                node->key = succ->key;
                node->right = remove(node->right, succ->key);
            }
        }
        return node;
    }

public:
    ~BST() { destroy(root); }

    void insert(int key) { root = insert(root, key); }
    void remove(int key) { root = remove(root, key); }
    bool search(int key) const { return search(root, key); }

    int findMin() const {
        Node* m = findMinNode(root);
        if (!m) throw std::runtime_error("Tree is empty");
        return m->key;
    }

    int findMax() const {
        Node* m = findMaxNode(root);
        if (!m) throw std::runtime_error("Tree is empty");
        return m->key;
    }

    int height() const { return height(root); }

    void inorder() const { inorder(root); std::cout << "\n"; }

    void breadthFirst() const {
        if (!root) { std::cout << "(empty)\n"; return; }
        std::queue<Node*> q;
        q.push(root);
        while (!q.empty()) {
            Node* cur = q.front(); q.pop();
            std::cout << cur->key << " ";
            if (cur->left) q.push(cur->left);
            if (cur->right) q.push(cur->right);
        }
        std::cout << "\n";
    }
};

// ===================== AVL Tree =====================
class AVLTree {
private:
    struct Node {
        int key;
        int height;
        Node* left;
        Node* right;
        Node(int k) : key(k), height(1), left(nullptr), right(nullptr) {}
    };

    Node* root = nullptr;

    int nodeHeight(Node* n) const { return n ? n->height : 0; }

    int getBalance(Node* n) const {
        if (!n) return 0;
        return nodeHeight(n->left) - nodeHeight(n->right);
    }

    void updateHeight(Node* n) {
        if (n) {
            n->height = 1 + std::max(nodeHeight(n->left), nodeHeight(n->right));
        }
    }

    Node* rightRotate(Node* y) {
        Node* x = y->left;
        Node* T2 = x->right;

        x->right = y;
        y->left = T2;

        updateHeight(y);
        updateHeight(x);

        return x;
    }

    Node* leftRotate(Node* x) {
        Node* y = x->right;
        Node* T2 = y->left;

        y->left = x;
        x->right = T2;

        updateHeight(x);
        updateHeight(y);

        return y;
    }

    Node* rebalance(Node* node) {
        updateHeight(node);
        int balance = getBalance(node);

      
        if (balance > 1) {
            if (getBalance(node->left) < 0) {
                node->left = leftRotate(node->left); // LR
            }
            return rightRotate(node);                // LL
        }

       
        if (balance < -1) {
            if (getBalance(node->right) > 0) {
                node->right = rightRotate(node->right); // RL
            }
            return leftRotate(node);                    // RR
        }
        return node;
    }

    Node* insert(Node* node, int key) {
        if (!node) return new Node(key);

        if (key < node->key) {
            node->left = insert(node->left, key);
        } else if (key > node->key) {
            node->right = insert(node->right, key);
        } else {
            return node; // tekrar yok
        }

        return rebalance(node);
    }

    Node* findMinNode(Node* node) const {
        if (!node) return nullptr;
        while (node->left) node = node->left;
        return node;
    }

    Node* remove(Node* node, int key) {
        if (!node) return nullptr;

        if (key < node->key) {
            node->left = remove(node->left, key);
        } else if (key > node->key) {
            node->right = remove(node->right, key);
        } else {
           
            if (!node->left && !node->right) {
                delete node;
                return nullptr;
            } else if (!node->left) {
                Node* tmp = node->right;
                delete node;
                return tmp;
            } else if (!node->right) {
                Node* tmp = node->left;
                delete node;
                return tmp;
            } else {
                Node* succ = findMinNode(node->right);
                node->key = succ->key;
                node->right = remove(node->right, succ->key);
            }
        }

        return rebalance(node);
    }

    bool search(Node* node, int key) const {
        if (!node) return false;
        if (key == node->key) return true;
        if (key < node->key) return search(node->left, key);
        return search(node->right, key);
    }

    void inorder(Node* node) const {
        if (!node) return;
        inorder(node->left);
        std::cout << node->key << " ";
        inorder(node->right);
    }

    void destroy(Node* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    ~AVLTree() { destroy(root); }

    void insert(int key) { root = insert(root, key); }
    void remove(int key) { root = remove(root, key); }
    bool search(int key) const { return search(root, key); }

    int height() const { return nodeHeight(root); }

    void inorder() const { inorder(root); std::cout << "\n"; }

    void breadthFirst() const {
        if (!root) { std::cout << "(empty)\n"; return; }
        std::queue<Node*> q;
        q.push(root);
        while (!q.empty()) {
            Node* cur = q.front(); q.pop();
            std::cout << cur->key << " ";
            if (cur->left) q.push(cur->left);
            if (cur->right) q.push(cur->right);
        }
        std::cout << "\n";
    }
};

// ===================== Red-Black Tree =====================
class RBTree {
private:
    enum Color { RED, BLACK };

    struct Node {
        int key;
        Color color;
        Node* left;
        Node* right;
        Node* parent;

        Node(int k = 0, Color c = BLACK)
            : key(k), color(c), left(nullptr), right(nullptr), parent(nullptr) {}
    };

    Node* root;
    Node* NIL;   

    void leftRotate(Node* x) {
        Node* y = x->right;
        x->right = y->left;
        if (y->left != NIL) {
            y->left->parent = x;
        }
        y->parent = x->parent;
        if (x->parent == NIL) {
            root = y;
        } else if (x == x->parent->left) {
            x->parent->left = y;
        } else {
            x->parent->right = y;
        }
        y->left = x;
        x->parent = y;
    }

    void rightRotate(Node* y) {
        Node* x = y->left;
        y->left = x->right;
        if (x->right != NIL) {
            x->right->parent = y;
        }
        x->parent = y->parent;
        if (y->parent == NIL) {
            root = x;
        } else if (y == y->parent->right) {
            y->parent->right = x;
        } else {
            y->parent->left = x;
        }
        x->right = y;
        y->parent = x;
    }

    void insertFixup(Node* z) {
        while (z->parent->color == RED) {
            if (z->parent == z->parent->parent->left) {
                Node* y = z->parent->parent->right; // amca
                if (y->color == RED) {
                    // Case 1
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->right) {
                        // Case 2
                        z = z->parent;
                        leftRotate(z);
                    }
                    // Case 3
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    rightRotate(z->parent->parent);
                }
            } else { // simetrik
                Node* y = z->parent->parent->left;
                if (y->color == RED) {
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->left) {
                        z = z->parent;
                        rightRotate(z);
                    }
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    leftRotate(z->parent->parent);
                }
            }
        }
        root->color = BLACK;
    }

    void transplant(Node* u, Node* v) {
        if (u->parent == NIL) {
            root = v;
        } else if (u == u->parent->left) {
            u->parent->left = v;
        } else {
            u->parent->right = v;
        }
        v->parent = u->parent;
    }

    Node* treeMinimum(Node* x) const {
        while (x->left != NIL) {
            x = x->left;
        }
        return x;
    }

    void removeFixup(Node* x) {
        while (x != root && x->color == BLACK) {
            if (x == x->parent->left) {
                Node* w = x->parent->right; // kardeş
                if (w->color == RED) {
                    // Case 1
                    w->color = BLACK;
                    x->parent->color = RED;
                    leftRotate(x->parent);
                    w = x->parent->right;
                }
                if (w->left->color == BLACK && w->right->color == BLACK) {
                    // Case 2
                    w->color = RED;
                    x = x->parent;
                } else {
                    if (w->right->color == BLACK) {
                        // Case 3
                        w->left->color = BLACK;
                        w->color = RED;
                        rightRotate(w);
                        w = x->parent->right;
                    }
                    // Case 4
                    w->color = x->parent->color;
                    x->parent->color = BLACK;
                    w->right->color = BLACK;
                    leftRotate(x->parent);
                    x = root;
                }
            } else { // simetrik
                Node* w = x->parent->left;
                if (w->color == RED) {
                    w->color = BLACK;
                    x->parent->color = RED;
                    rightRotate(x->parent);
                    w = x->parent->left;
                }
                if (w->right->color == BLACK && w->left->color == BLACK) {
                    w->color = RED;
                    x = x->parent;
                } else {
                    if (w->left->color == BLACK) {
                        w->right->color = BLACK;
                        w->color = RED;
                        leftRotate(w);
                        w = x->parent->left;
                    }
                    w->color = x->parent->color;
                    x->parent->color = BLACK;
                    w->left->color = BLACK;
                    rightRotate(x->parent);
                    x = root;
                }
            }
        }
        x->color = BLACK;
    }

    void destroy(Node* node) {
        if (node == NIL) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

    Node* searchNode(Node* node, int key) const {
        while (node != NIL) {
            if (key == node->key) return node;
            if (key < node->key) node = node->left;
            else node = node->right;
        }
        return NIL;
    }

    int height(Node* node) const {
        if (node == NIL) return 0;
        int hl = height(node->left);
        int hr = height(node->right);
        return 1 + (hl > hr ? hl : hr);
    }

    void inorder(Node* node) const {
        if (node == NIL) return;
        inorder(node->left);
        std::cout << node->key << " ";
        inorder(node->right);
    }

public:
    RBTree() {
        NIL = new Node();
        NIL->color = BLACK;
        NIL->left = NIL->right = NIL->parent = NIL;
        root = NIL;
    }

    ~RBTree() {
        destroy(root);
        delete NIL;
    }

    void insert(int key) {
        Node* z = new Node(key, RED);
        z->left = z->right = z->parent = NIL;

        Node* y = NIL;
        Node* x = root;

        while (x != NIL) {
            y = x;
            if (key < x->key) x = x->left;
            else if (key > x->key) x = x->right;
            else {
               
                delete z;
                return;
            }
        }

        z->parent = y;
        if (y == NIL) {
            root = z;
        } else if (key < y->key) {
            y->left = z;
        } else {
            y->right = z;
        }

        insertFixup(z);
    }

    void remove(int key) {
        Node* z = searchNode(root, key);
        if (z == NIL) return;

        Node* y = z;
        Node* x;
        Color yOriginalColor = y->color;

        if (z->left == NIL) {
            x = z->right;
            transplant(z, z->right);
        } else if (z->right == NIL) {
            x = z->left;
            transplant(z, z->left);
        } else {
            y = treeMinimum(z->right);
            yOriginalColor = y->color;
            x = y->right;
            if (y->parent == z) {
                x->parent = y;
            } else {
                transplant(y, y->right);
                y->right = z->right;
                y->right->parent = y;
            }
            transplant(z, y);
            y->left = z->left;
            y->left->parent = y;
            y->color = z->color;
        }

        delete z;

        if (yOriginalColor == BLACK) {
            removeFixup(x);
        }
    }

    bool search(int key) const {
        return searchNode(root, key) != NIL;
    }

    int height() const {
        return height(root);
    }

    void inorder() const {
        inorder(root);
        std::cout << "\n";
    }

    void breadthFirst() const {
        if (root == NIL) {
            std::cout << "(empty)\n";
            return;
        }
        std::queue<Node*> q;
        q.push(root);
        while (!q.empty()) {
            Node* cur = q.front(); q.pop();
            std::cout << cur->key << " ";
            if (cur->left != NIL) q.push(cur->left);
            if (cur->right != NIL) q.push(cur->right);
        }
        std::cout << "\n";
    }
};

// ===================== Deney fonksiyonları =====================

void experiment_random() {
    std::mt19937 rng(123456); // sabit seed
    std::uniform_int_distribution<int> dist(1, 1000000000);

    int ns[] = {100, 200, 500, 1000, 2000, 5000, 10000};
    int trials = 5; // her n için 5 tekrar

    std::cout << "Random keys (average over " << trials << " trials)\n";
    std::cout << "n bst_height avl_height rb_height\n";

    for (int n : ns) {
        long long bst_sum = 0;
        long long avl_sum = 0;
        long long rb_sum  = 0;

        for (int t = 0; t < trials; ++t) {
            BST bst;
            AVLTree avl;
            RBTree rbt;

            std::set<int> used;
            while ((int)used.size() < n) {
                int k = dist(rng);
                if (used.insert(k).second) {
                    bst.insert(k);
                    avl.insert(k);
                    rbt.insert(k);
                }
            }

            bst_sum += bst.height();
            avl_sum += avl.height();
            rb_sum  += rbt.height();
        }

        double bst_avg = (double)bst_sum / trials;
        double avl_avg = (double)avl_sum / trials;
        double rb_avg  = (double)rb_sum  / trials;

        std::cout << n << " "
                  << bst_avg << " "
                  << avl_avg << " "
                  << rb_avg  << "\n";
    }
}

void experiment_monotone() {
    int ns[] = {100, 200, 500, 1000, 2000, 5000, 10000};

    std::cout << "\nMonotone increasing keys (1..n)\n";
    std::cout << "n bst_height avl_height rb_height\n";

    for (int n : ns) {
        BST bst;
        AVLTree avl;
        RBTree rbt;

        for (int k = 1; k <= n; ++k) {
            bst.insert(k);
            avl.insert(k);
            rbt.insert(k);
        }

        std::cout << n << " "
                  << bst.height() << " "
                  << avl.height() << " "
                  << rbt.height() << "\n";
    }
}

// ===================== main =====================

int main() {
    experiment_random();
    experiment_monotone();
    return 0;
}
