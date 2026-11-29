#ifndef RED_BLACK_TREE_HPP
#define RED_BLACK_TREE_HPP

#include <vector>


enum Color { RED, BLACK };

template<typename T>
class Node {
    public:
        T data;
        Color color;
        Node *left, *right, *parent;

        /*
            New nodes default to RED, since that is the color a freshly inserted node must have.
        */
        Node(const T& x, Color c = RED)
            : data(x), color(c), left(nullptr), right(nullptr), parent(nullptr) {}

        /*
            Returns the parent's sibling, or nullptr if there is no grandparent.
        */
        Node* uncle() const {
            if (parent == nullptr || parent->parent == nullptr) return nullptr;
            return parent->sibling();
        }

        /*
            Returns the other child of this node's parent, or nullptr if there is none.
        */
        Node* sibling() const {
            if (parent == nullptr) return nullptr;
            return (parent->left == this) ? parent->right : parent->left;
        }
};

template<typename T>
class RedBlackTree {
    public:
        Node<T>* root;
        RedBlackTree();
        RedBlackTree(const RedBlackTree&);
        RedBlackTree(Node<T>*);
        RedBlackTree(T);
        ~RedBlackTree();
        int size();
        int height();

        void insert(T);
        void insert(Node<T>*);

        void remove(T);
        void remove(Node<T>*);

        std::vector<T> getVector();
        Node<T>* find(T);
        
    private:
        int numberOfNodes;

        void leftRotate(Node<T>*&);
        void rightRotate(Node<T>*&);
        Node<T>* find(Node<T>*, T);
        void insert(Node<T>*, Node<T>*);
        void remove(Node<T>*, Node<T>*&);
        void transplant(Node<T>*&, Node<T>*, Node<T>*);
        void insertFixup(Node<T>*);
        void removeFixup(Node<T>*, Node<T>*);
        void inorder(Node<T>*, std::vector<T>&) const;
        Node<T>* getSuccessor(Node<T>*);

        static Node<T>* copySubtree(const Node<T>*, Node<T>*);
        static int countNodes(const Node<T>*);
        static int subtreeHeight(const Node<T>*);
        void deinitialize();
};

/* -------- CONSTRUCTORS --------*/

/*
    Empty constructor.
*/
template<typename T>
RedBlackTree<T>::RedBlackTree() : root(nullptr), numberOfNodes(0) {}

/*
    Copy constructor. Performs a deep copy so the two trees share no nodes.
*/
template<typename T>
RedBlackTree<T>::RedBlackTree(const RedBlackTree<T> &copy)
    : root(copySubtree(copy.root, nullptr)),
      numberOfNodes(copy.numberOfNodes) {}

/*
    Constructor, using an existing node as the root.
    The root is recolored black, as required by red-black tree rules.
*/
template<typename T>
RedBlackTree<T>::RedBlackTree(Node<T> *r) : root(r), numberOfNodes(0) {
    if (root == nullptr) return;
    root->parent = nullptr;
    root->color = BLACK;
    numberOfNodes = countNodes(root);
}

/*
    Constructor, creating a black root node from the provided data.
*/
template<typename T>
RedBlackTree<T>::RedBlackTree(T data)
    : root(new Node<T>(data, BLACK)), numberOfNodes(1) {}

/* -------- DESTRUCTOR --------*/

/*
    Destructor. Frees every node in the tree via deinitialize().
*/
template<typename T>
RedBlackTree<T>::~RedBlackTree() { deinitialize(); }

/* -------- MISC. HELPERS --------*/

/*
    Recursively deep-copies a subtree, preserving colors and wiring parent pointers.
*/
template<typename T>
Node<T>* RedBlackTree<T>::copySubtree(const Node<T>* source, Node<T>* parent) {
    if (source == nullptr) return nullptr;
    Node<T>* node = new Node<T>(source->data, source->color);
    node->parent = parent;
    node->left = copySubtree(source->left, node);
    node->right = copySubtree(source->right, node);
    return node;
}

/*
    Counts the nodes in a subtree.
*/
template<typename T>
int RedBlackTree<T>::countNodes(const Node<T>* node) {
    if (node == nullptr) return 0;
    return 1 + countNodes(node->left) + countNodes(node->right);
}

/*
    Height of a subtree, counted in nodes (empty = 0, single node = 1).
*/
template<typename T>
int RedBlackTree<T>::subtreeHeight(const Node<T>* node) {
    if (node == nullptr) return 0;
    int leftSubtreeHeight = subtreeHeight(node->left);
    int rightSubtreeHeight = subtreeHeight(node->right);
    return 1 + (leftSubtreeHeight > rightSubtreeHeight ? leftSubtreeHeight : rightSubtreeHeight);
}

template<typename T>
Node<T>* RedBlackTree<T>::getSuccessor(Node<T>* curr){
    curr = curr->right;
    while (curr != nullptr && curr->left != nullptr){
        curr = curr->left;
    }
    return curr;
}

/* -------- SIZE FUNCTIONS --------*/
/*
    Returns the number of nodes in the tree.
*/
template<typename T>
int RedBlackTree<T>::size(){ return this->numberOfNodes; }

template<typename T>
int RedBlackTree<T>::height() {
    if (this->root == nullptr) return 0;
    return subtreeHeight(this->root);
}

/* -------- INSERT FUNCTIONS --------*/

/*
    Restores red-black properties after inserting a RED node.
    A nullptr uncle counts as BLACK.
*/
template<typename T>
void RedBlackTree<T>::insertFixup(Node<T>* node){
    while (node != root && node->parent->color == RED) {
        // Parent is RED, so it isn't the root and a grandparent exists.
        Node<T>* parent = node->parent;
        Node<T>* grandparent = parent->parent;
        Node<T>* uncle = node->uncle();

        if (uncle != nullptr && uncle->color == RED) {
            // Recolor and continue fixing up from the grandparent.
            parent->color = BLACK;
            uncle->color = BLACK;
            grandparent->color = RED;
            node = grandparent;
        } else if (parent == grandparent->left) {
            // Node is an inner (right) child: rotate it into the outer position.
            if (node == parent->right) {
                node = parent;
                leftRotate(node);
                parent = node->parent;
            }
            parent->color = BLACK;
            grandparent->color = RED;
            rightRotate(grandparent);
        } else {
            // Mirror image: parent is a right child.
            if (node == parent->left) {
                node = parent;
                rightRotate(node);
                parent = node->parent;
            }
            parent->color = BLACK;
            grandparent->color = RED;
            leftRotate(grandparent);
        }
    }
    root->color = BLACK;
}
/*
    Helper function to insert a node into the tree.
    Walks down from root to find the insertion spot, links the node in, then fixes up colors.
*/
template<typename T>
void RedBlackTree<T>::insert(Node<T>* root, Node<T>* node){
    Node<T>* parent = nullptr;
    Node<T>* current = root;
    while (current != nullptr) {
        parent = current;
        current = (node->data <= current->data) ? current->left : current->right;
    }

    node->parent = parent;
    if (parent == nullptr) this->root = node;
    else if (node->data <= parent->data) parent->left = node;
    else parent->right = node;

    insertFixup(this->root, node);
}

/*
    Uses helper function to insert an already created node with a particular address.
    The tree takes ownership of the node, so it must be heap-allocated.
*/
template<typename T>
void RedBlackTree<T>::insert(Node<T>* node){
    if (node == nullptr) return;
    node->left = nullptr;
    node->right = nullptr;
    node->color = RED;
    insert(root, node);
    numberOfNodes++;
}

/*
    Uses insert(Node<T>*) in order to insert a node into the tree given only data content.
*/
template<typename T>
void RedBlackTree<T>::insert(T data) {
    insert(new Node<T>(data));
}



/* -------- REMOVE FUNCTIONS --------*/


/*
    u is the replacement for the node-to-be-removed (or, in this case, already removed) v.
*/
template<typename T>
void RedBlackTree<T>::removeFixup(Node<T>* x, Node<T>* parent) {
    // A red replacement absorbs the extra black.
    if (x != nullptr && x->color == RED) { x->color = BLACK; return; }
    if (x == root || parent == nullptr) return;

    // x may be nullptr, so find the sibling through parent rather than x->sibling().
    Node<T>* sibling = (parent->left == x) ? parent->right : parent->left;
    if (sibling == nullptr) { removeFixup(parent, parent->parent); return; }
    bool siblingOnLeft = (parent->left == sibling);

    if (sibling->color == RED) {
        parent->color = RED;
        sibling->color = BLACK;
        if (siblingOnLeft) rightRotate(parent); else leftRotate(parent);
        removeFixup(x, parent);              // x's parent is unchanged by the rotation
        return;
    }

    bool leftRed  = sibling->left  && sibling->left->color  == RED;
    bool rightRed = sibling->right && sibling->right->color == RED;

    if (leftRed || rightRed) {
        if (siblingOnLeft) {
            if (leftRed) {                   // LL
                sibling->left->color = sibling->color;
                sibling->color = parent->color;
                rightRotate(parent);
            } else {                         // LR
                sibling->right->color = parent->color;
                leftRotate(sibling);
                rightRotate(parent);
            }
        } else {
            if (rightRed) {                  // RR
                sibling->right->color = sibling->color;
                sibling->color = parent->color;
                leftRotate(parent);
            } else {                         // RL
                sibling->left->color = parent->color;
                rightRotate(sibling);
                leftRotate(parent);
            }
        }
        parent->color = BLACK;
    } else {                                 // sibling and both its children are black
        sibling->color = RED;
        if (parent->color == BLACK) removeFixup(parent, parent->parent);
        else parent->color = BLACK;
    }
}
/*
    Node-to-delete's address must be the address of the node in the tree.
*/
template<typename T>
void RedBlackTree<T>::remove(Node<T>* root, Node<T>*& node){
    if (node == nullptr) return;

    Color nodeColor = node->color;
    Node<T>* x = nullptr;        // node that moves into the removed spot (may be nullptr)
    Node<T>* xParent = nullptr;  // x's parent, tracked separately since x may be nullptr

    // Node has no children
    if (node->left == nullptr && node->right == nullptr){
        xParent = node->parent;
        if (this->root == node){
            this->root = nullptr;
        }
        //Node is a left child
        else if (node == node->parent->left){
            node->parent->left = nullptr;
        }
        //Node is a right child
        else {
            node->parent->right = nullptr;
        }
    }

    // Node has one child
    else if ((node->right != nullptr) != (node->left != nullptr)){
        if (node->left != nullptr){
            if (this->root == node){
                this->root = node->left;
            }
            //Node is a left child
            else if (node == node->parent->left){
                node->parent->left = node->left;
            }
            //Node is a right child
            else {
                node->parent->right = node->left;
            }

            node->left->parent = node->parent;
            x = node->left;

        } else {
            if (this->root == node){
                this->root = node->right;
            }
            //Node is a left child
            else if (node == node->parent->left){
                node->parent->left = node->right;
            }
            //Node is a right child
            else {
                node->parent->right = node->right;
            }

            node->right->parent = node->parent;
            x = node->right;
        }

        xParent = node->parent;
    }

    // Node has two children
    else{
        Node<T>* successor = getSuccessor(node);
        nodeColor = successor->color;   // successor is the node that actually leaves its spot
        x = successor->right;           // successor never has a left child

        // Detach successor from its old spot (unless it's node's direct right child)
        if (successor->parent == node){
            xParent = successor;
        } else {
            xParent = successor->parent;
            successor->parent->left = successor->right;
            if (successor->right != nullptr) successor->right->parent = successor->parent;
            successor->right = node->right;
            successor->right->parent = successor;
        }

        // Put successor in node's spot
        successor->parent = node->parent;
        if (this->root == node){
            this->root = successor;
        } else if (node == node->parent->left){
            node->parent->left = successor;
        } else {
            node->parent->right = successor;
        }

        successor->left = node->left;
        successor->left->parent = successor;
        successor->color = node->color;
    }

    delete node;
    node = nullptr;

    if (nodeColor == BLACK) removeFixup(x, xParent);
}

/*
    Uses helper function to delete node with particular address.
*/
template<typename T>
void RedBlackTree<T>::remove(Node<T>* node){
    if (node == nullptr) return;
    remove(root, node);
    numberOfNodes--;
}

/*
    Uses remove(Node<T>*) in order to delete node from tree given only its data content.
*/
template<typename T>
void RedBlackTree<T>::remove(T data){
    Node<T>* node = find(data);
    remove(node);
}



/* -------- ARRAY FUNCTION --------*/

/*
    Returns a vector with the data of each node in the tree in ascending order.
*/
template<typename T>
std::vector<T> RedBlackTree<T>::getVector(){
    std::vector<T> result;
    inorder(root, result);
    return result; // elements in sorted order
}

/*
    Helper function to get a vector with all node data in order.
*/
template<typename T>
void RedBlackTree<T>::inorder(Node<T>* node, std::vector<T>& out) const {
    if (node == nullptr) return;
    inorder(node->left, out);   // smaller values first
    out.push_back(node->data);  // then this node
    inorder(node->right, out);  // then larger values
}


/* -------- FIND FUNCTIONS --------*/

/*
    Helper function to do a traditional binary search.
*/
template<typename T>
Node<T>* RedBlackTree<T>::find(Node<T>* root, T data) {
    Node<T>* current = root;
    if (current == nullptr) {
        return nullptr; // Base case: node not found
    }

    if (data == current->data) {
        return current; // Node found, return pointer to data
    } else if (data < current->data) {
        return find(current->left, data); // Search in the left subtree
    } else {
        return find(current->right, data); // Search in the right subtree
    }
}

/*
    Utilize the helper to find the node's address.
    If node is not in tree, return nullptr.
*/
template<typename T>
Node<T>* RedBlackTree<T>::find(T data){
        return find(this->root, data);
}


/* -------- DEINITIALIZE FUNCTION --------*/
/*
    Deinitializes the tree, frees up memory previously utilized by the nodes.
    No nodes will be able to be accessed after deinitialization.
*/
template<typename T>
void RedBlackTree<T>::deinitialize() {
    // Remove every node except the root. Rotations during removal can change
    while (root != nullptr && (root->left != nullptr || root->right != nullptr)) {
        Node<T>* child = (root->left != nullptr) ? root->left : root->right;
        remove(child);
    }

    // Only the root is left
    delete root;
    root = nullptr;
}


/* -------- ROTATION FUNCTIONS --------*/
template<typename T>
void RedBlackTree<T>::leftRotate(Node<T> *&x) {
    if (x == nullptr || x->right == nullptr) return;

    Node<T>* y = x->right;
    x->right = y->left;

    if (y->left) y->left->parent = x;

    y->parent = x->parent;

    if (x->parent == nullptr) root = y;
    else if (x == x->parent->left) x->parent->left = y;
    else x->parent->right = y;

    y->left = x;
    x->parent = y;
}

template<typename T>
void RedBlackTree<T>::rightRotate(Node<T>*& x) {
    if (x == nullptr || x->left == nullptr) return;

    Node<T>* y = x->left;
    x->left = y->right;

    if (y->right) y->right->parent = x;

    y->parent = x->parent;

    if (x->parent == nullptr) root = y;
    else if (x == x->parent->right) x->parent->right = y;
    else x->parent->left = y;

    y->right = x;
    x->parent = y;
}

#endif