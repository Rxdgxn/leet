#include "../include.h"

class Node {
public:
    int val;
    Node* left;
    Node* right;
    Node* next;
};

class Solution {
public:
    Node* connect(Node* root) {
        if (root == nullptr) {
            return nullptr;
        }

        int nodes_per_level = 1;
        queue<Node*> q;
        q.push(root);

        while (!q.empty()) {
            Node *prev = q.front();
            q.pop();

            if (prev->left != nullptr) {
                q.push(prev->left);
                q.push(prev->right);
            }

            for (int i = 1; i < nodes_per_level; i++) {
                Node *n = q.front();
                q.pop();

                prev->next = n;
                prev = n;

                if (n->left != nullptr) {
                    q.push(n->left);
                    q.push(n->right);
                }
            }

            prev->next = nullptr;
            nodes_per_level <<= 1;
        }

        return root;
    }
};