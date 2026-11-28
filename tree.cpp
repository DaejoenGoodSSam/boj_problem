#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

struct Node {
    int data;
    Node* parent;
    vector<Node*> children;
};

Node* root = nullptr;

Node* findNode(Node* cur, int value) {
    if (cur == nullptr) {
        return nullptr;
    }
    if (cur->data == value) {
        return cur;
    }

    Node* tmp = nullptr;

    for (auto child : cur->children){
        tmp = findNode(child, value);
        if (tmp != nullptr) {
            return tmp;
        }
    }
    return nullptr;

}
bool exists(int value) {
    if (findNode(root, value) == nullptr) {
        return false;
    }
    return true;
}

void insertNode(int x, int y) {
    if (exists(y)) {
        cout << -1 << endl;
        return;
    }
    Node* node_x = findNode(root , x); 
    if (node_x == nullptr) {
        cout << -1 << endl;
    }
    else {
        Node* node_y = new Node {y, node_x, {}};
        node_x->children.push_back(node_y);
    }
}
void printParent(int x) {
    if (x == 1) {
        cout << -1 << endl;
        return;
    }
    Node* node_x = findNode(root , x);
    if (node_x == nullptr) {
        cout << -1 << endl;
        return;
    }
    
    cout << node_x -> parent -> data << endl;
    
}
void printChild(int x) {
    Node* node_x = findNode(root , x);
    if (node_x == nullptr) {
        cout << -1 << endl;
        return;
    }
    for (auto child : node_x -> children){
        cout << child -> data << endl;
    }
}
void deleteNode(int x) {
    if (exists(x) == false) {
        return;
    }
    Node* node_x = findNode(root , x);

}
void printMaxChild(int x) {
    if (exists(x) == false) {
        cout << -1 << endl;
        return;
    }
    int tmp = 0;
    Node* node_x = findNode(root , x);
    for (auto child : node_x -> children) {
        if (child -> data > tmp) {
            tmp = child -> data;
        }
    }
    cout << tmp << endl;
}
void preorder(Node* cur) {
    cout << cur -> data << " ";
    for (auto child : cur -> children) {
        preorder(child);
    }
}
void postorder(Node* cur) {
    for (auto child : cur -> children) {
        postorder(child);
    }
    cout << cur -> data << " "; 
}
queue<Node*> q;
void levelorder() {
    q.push(root);
    while(!q.empty()) {
        cout << q.front() -> data << " ";
        for (auto child : q.front() -> children) {
            q.push(child);
        }
        q.pop();
    }
}
int main () {ios_base::sync_with_stdio(0);
    cin.tie(0);
    root = new Node{1, nullptr, {}};

    int T;
    cin >> T;

    while (T--) {
        string cmd;
        cin >> cmd;

        if (cmd == "insert") {
            int x,y;
            cin >> x >> y;
            insertNode(x,y);
        }
        else if (cmd == "parent") {
            int x;
            cin >> x;
            printParent(x);
        }
        else if (cmd == "child") {
            int x;
            cin >> x;
            printChild(x);
        }
        else if (cmd == "maxChild") {
            int x;
            cin >> x;
            printMaxChild(x);
        }
        else if (cmd == "preorder") {
            preorder(root);
            cout << endl;
        }
        else if (cmd == "postorder") {
            postorder(root);
            cout << endl;
        }
        else if (cmd == "levelorder") {
            levelorder();
            cout << endl;
        }
    }

}