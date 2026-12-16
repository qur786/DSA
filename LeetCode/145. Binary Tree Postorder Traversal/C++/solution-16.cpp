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
    vector<int> postorderTraversal(TreeNode* root) {
        if (!root)
            return {};

        TreeNode* curr = root;
        stack<TreeNode*> nodes;
        vector<int> answer;
        TreeNode* lastNode = nullptr;

        while (curr || !nodes.empty()) {
            while (curr) {
                nodes.push(curr);
                curr = curr->left;
            }

            auto node = nodes.top();
            if (!node->right || node->right == lastNode) {
                answer.push_back(node->val);
                lastNode = node;
                nodes.pop();
            } else
                curr = node->right;
        }

        return answer;
    }
};