#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

struct Node {
    char name;
    Node* left_child;
    Node* right_child;
    Node* parent;
};
Node* rt_node = nullptr;

Node* findNode(Node* cur, int value) {
    if (cur == nullptr) {
        return nullptr;
    }
    if (cur->name == value) {
        return cur;
    }

    Node* tmp = nullptr;

    tmp = findNode(cur->left_child, value);
    if (tmp != nullptr) {
            return tmp;
    }
    tmp = findNode(cur->right_child, value);
    if (tmp != nullptr) {
            return tmp;
    }
    return nullptr;

}
bool exists(int value) {
    if (findNode(rt_node, value) == nullptr) {
        return false;
    }
    return true;
}

void insertNode(char cur, char left, char right) {
    Node* node_cur = findNode(rt_node , cur);
    Node* node_left = nullptr;
    Node* node_right = nullptr;
    if (left != '.') 
        node_left = new Node {left, nullptr, nullptr, node_cur};
    if (right != '.')
        node_right = new Node {right, nullptr, nullptr, node_cur};
    node_cur->left_child = node_left;
    node_cur->right_child = node_right;
}


void preorder(Node* cur) {
    if (cur == nullptr) {
        return;
    }
    cout << cur -> name;
    preorder(cur -> left_child);
    preorder(cur -> right_child);
}
void inorder(Node* cur) {
    if (cur == nullptr) {
        return;
    }
    inorder(cur -> left_child);
    cout << cur -> name;
    inorder(cur -> right_child);
}
void postorder(Node* cur) {
    if (cur == nullptr) {
        return;
    }
    postorder(cur -> left_child);
    postorder(cur -> right_child);
    cout << cur -> name;
}
int main () {ios_base::sync_with_stdio(0); cin.tie(0);
    int N;
    char tmp, ttmp, tttmp;
    cin >> N;
    rt_node = new Node{'A', nullptr, nullptr, nullptr};
    for (int i = 0; i < N; i++) {
        cin >> tmp >> ttmp >> tttmp;
        insertNode(tmp, ttmp, tttmp);
    }
    preorder(rt_node);
    cout << endl;
    inorder(rt_node);
    cout << endl;
    postorder(rt_node);
}