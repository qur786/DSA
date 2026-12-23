/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left),
 * right(right) {}
 * };
 */
class Solution {
public:
    int kthSmallest(TreeNode* root, int k) {
        TreeNode* curr = root;
        stack<TreeNode*> nodes;

        while (curr || !nodes.empty()) {
            while (curr) {
                nodes.push(curr);
                curr = curr->left;
            }

            k -= 1;
            auto node = nodes.top();
            nodes.pop();
            if (k == 0)
                return node->val;
            curr = node->right;
        }
        return 0;
    }
};