#include "red-black-tree.hpp"
#include <cassert>
#include <vector>
#include <string>

template<typename T>
int validate(const Node<T>* x, const Node<T>* parent){
    if (!x) return 1;
    if (x->parent != parent) return -1;
    if (x->left  && x->left->data  > x->data) return -1;
    if (x->right && x->right->data < x->data) return -1;

    if (x->color == RED){
        if (x->left && x->left->color == RED){
            return -1;
        }

        if (x->right && x->right->color == RED){
            return -1;
        }
    }

    int left = validate(x->left, x);
    int right = validate(x->right, x);

    if (left < 0 || right < 0 || left != right){
        return -1;
    }

    if (x->color == BLACK){
        return left + 1;
    } 
    return left;
}

template<typename T>
bool isValid(RedBlackTree<T> tree){
    if (tree.root == nullptr) {
        return true;
    }
    if (tree.root->color != BLACK){
        return false;
    }
    if (validate<T>(tree.root, nullptr) < 0){
        return false;
    }
    return true;
}

void testEmpty(){
    RedBlackTree<int> t;
    assert(t.size() == 0);
    assert(t.height() == 0);
    assert(t.root == nullptr);
    assert(t.find(10) == nullptr);
    assert(t.getVector().empty());
    t.remove(1);
    assert(t.size() == 0);
    assert(isValid(t));
}

void testInsertOne(){
    RedBlackTree<int> t(10);
    assert(isValid(t));
    assert(t.find(10) == t.root);
    assert(t.size() == 1);
    assert(t.height() == 0);
    t.remove(10);
    assert(t.root == nullptr);
    assert(t.size() == 0);
    assert(t.height() == 0);
    assert(isValid(t));
}

void testInsertMany(){
    RedBlackTree<int> t;
    int size = 63;

    for (int i = 0; i < size; i++){
        t.insert(i);
        assert(t.size() == i + 1);
        assert(t.height() <= 2 * 6);
        assert(isValid(t));
    }

    std::vector<int> u = t.getVector();
    std::vector<int> v;
    bool equal = true;
    bool isSorted = true;

    for (int i = 0; i < size; i++){
        v.push_back(i);
    }

    for (size_t i = 1; i < u.size(); i++){
        if (u[i-1] > u[i]){
            isSorted = false;
            break;
        }    
    }
    assert(isSorted);
    
    for (int i = 0; i < size; i++){
        if (u[i] != v[i]){
            equal = false;
            break;
        }
    }

    assert(equal);
    assert(isValid(t));

}

void testInsertOneRemoveOne(){
    RedBlackTree<int> t;

    t.insert(1);
    assert(isValid(t));
    assert(t.size() == 1);
    assert(t.height() == 0);
    assert(t.find(1) == t.root);

    t.remove(1);
    assert(t.size() == 0);
    assert(t.height() == 0);
    assert(t.find(1) == nullptr);
    assert(isValid(t));
}

void testInsertManyRemoveOne(){
    RedBlackTree<int> t;
    int size = 63;

    for (int i = 0; i < size; i++){
        t.insert(i);
        assert(t.size() == i + 1);
        assert(isValid(t));
    }

    assert(t.height() <= 2 * 6);


    std::vector<int> u = t.getVector();
    std::vector<int> v;
    bool equal = true;
    bool isSorted = true;

    for (int i = 0; i < size; i++){
        v.push_back(i);
    }

    for (size_t i = 1; i < u.size(); i++){
        if (u[i-1] > u[i]){
            isSorted = false;
            break;
        }    
    }
    assert(isSorted);

    for (int i = 0; i < size; i++){
        if (u[i] != v[i]){
            equal = false;
            break;
        }
    }

    assert(equal);

    t.remove(1);
    assert(t.size() == 62);
    assert(t.find(1) == nullptr);
    assert(isValid(t));
}

void testInsertManyRemoveMany(){
    RedBlackTree<int> t;
    int size = 100;

    for (int i = 0; i < size; i++){
        t.insert(i);
        assert(t.size() == i + 1);
        assert(isValid(t));
    }

    std::vector<int> u = t.getVector();
    std::vector<int> v;
    bool equal = true;
    bool isSorted = true;

    for (int i = 0; i < size; i++){
        v.push_back(i);
    }

    for (size_t i = 1; i < u.size(); i++){
        if (u[i-1] > u[i]){
            isSorted = false;
            break;
        }    
    }
    assert(isSorted);

    for (int i = 0; i < size; i++){
        if (u[i] != v[i]){
            equal = false;
            break;
        }
    }

    assert(equal);

    for (int i = 0; i < size - 63; i++){
        t.remove(i);
        assert(isValid(t));
    }

    assert(t.size() == 63);
    assert(t.height() <= 2 * 6);
    assert(t.find(1) == nullptr);
    assert(isValid(t));
}

void testInsertManyRemoveAll(){
    RedBlackTree<int> t;
    int size = 63;

    for (int i = 0; i < size; i++){
        t.insert(i);
        assert(t.size() == i + 1);
        assert(isValid(t));
    }

    assert(t.height() <= 2 * 6);


    std::vector<int> u = t.getVector();
    std::vector<int> v;
    bool equal = true;
    bool isSorted = true;

    for (int i = 0; i < size; i++){
        v.push_back(i);
    }

    for (size_t i = 1; i < u.size(); i++){
        if (u[i-1] > u[i]){
            isSorted = false;
            break;
        }    
    }
    assert(isSorted);

    for (int i = 0; i < size; i++){
        if (u[i] != v[i]){
            equal = false;
            break;
        }
    }

    assert(equal);

    for (int i = 1; i < size; i++){
        t.remove(i);
        assert(t.size() == size - i);
        assert(t.find(i) == nullptr);
        assert(isValid(t));
    }
    
}



void testInsertDuplicates(){
    RedBlackTree<int> t(10);

    t.insert(10);
    assert(t.size() == 1);
    assert(t.height() == 0);
    assert(isValid(t));


    t.remove(10);
    assert(t.find(10) == nullptr);
    assert(t.size() == 0);
    assert(t.height() == 0);
    assert(isValid(t));


    t.insert(10);
    assert(t.find(10) == t.root);
    assert(t.size() == 1);
    assert(t.height() == 0);
    assert(isValid(t));
}

void testCopyConstructor(){
    RedBlackTree<int> t;
    int size = 63;

    for (int i = 0; i < size; i++){
        t.insert(i);
        assert(isValid(t));
    }

    RedBlackTree<int> cpy(t);
    assert(isValid(cpy));
    assert(t.size() == cpy.size());
    assert(t.height() == cpy.height());


    std::vector<int> u = t.getVector();
    std::vector<int> v = cpy.getVector();
    bool equal = true;
    for (size_t i = 0; i < u.size(); i++){
        if (u[i] != v[i]){
            equal = false;
            break;
        }
    }

    assert(equal);

    t.remove(0);
    assert(isValid(t));
    assert(cpy.size() == size);
    assert(cpy.find(0) != nullptr);
    cpy.remove(10);
    assert(isValid(cpy));
    assert(t.size() == size - 1);
    assert(t.find(10) != nullptr);
    assert(isValid(t));

}

void testNodeConstructor(){
    Node<int>* r = new Node<int>(10); 
    RedBlackTree<int> t(r);
    assert(t.size() == 1);
    assert(t.height() == 0);
    assert(t.find(10) == t.root);
    assert(isValid(t));
}


void testWithStrings(){
    RedBlackTree<std::string> t;
    for (const char* s : {"pear", "apple", "blueberry", "kiwi", "banana", "cherry"}) t.insert(s);
    assert(isValid(t));
    t.remove(std::string("blueberry"));
    assert(isValid(t));

    std::vector<std::string> expected = {"apple", "banana", "cherry", "kiwi", "pear"};
    assert(t.getVector() == expected);
}

int main(){
    testEmpty();
    testInsertOne();
    testInsertMany();
    testInsertOneRemoveOne();
    testInsertManyRemoveOne();
    testInsertManyRemoveMany();
    testInsertManyRemoveAll();
    testInsertDuplicates();
    testCopyConstructor();
    testNodeConstructor();
    testWithStrings();
    return 0;
}