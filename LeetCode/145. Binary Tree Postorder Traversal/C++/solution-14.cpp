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
        vector<int> answer;
        stack<TreeNode*> nodes;
        TreeNode *curr = root, *lastProcessed = nullptr;

        while (curr || !nodes.empty()) {
            while (curr) {
                nodes.push(curr);
                curr = curr->left;
            }

            auto node = nodes.top();

            if (node -> right && lastProcessed != node->right) {
                curr = node->right;
            } else {
                answer.push_back(node->val);
                lastProcessed = node;
                nodes.pop();
            }
        }

        return answer;
    }
};