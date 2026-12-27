#include "../include.h"

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
};

class Solution {
public:
    #define OFFSET 1000
    typedef priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> Bucket;

    Bucket buckets[2 * OFFSET + 1];
    int begin = 0, end = 0;

    vector<int> getItems(Bucket& b) {
        vector<int> ret;

        while (!b.empty()) {
            ret.push_back(b.top().second);
            b.pop();
        }

        return std::move(ret);
    }

    void dfs(TreeNode *node, int row, int col) {
        if (node == nullptr) {
            return;
        }

        begin = min(begin, col);
        end = max(end, col);

        buckets[OFFSET + col].push({row, node->val});

        dfs(node->left, row + 1, col - 1);
        dfs(node->right, row + 1, col + 1);
    }

    vector<vector<int>> verticalTraversal(TreeNode* root) {
        dfs(root, 0, 0);

        vector<vector<int>> ret;

        for (int i = begin; i <= end; i++) {
            if (!buckets[OFFSET + i].empty()) {
                ret.push_back(getItems(buckets[OFFSET + i]));
            }
        }

        return ret;
    }
};