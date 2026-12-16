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
    vector<int> preorderTraversal(TreeNode* root) {
        if (!root)
            return {};
        stack<TreeNode*> nodes;
        nodes.push(root);
        vector<int> answer;

        while (!nodes.empty()) {
            int size = nodes.size();

            for (int i = 0; i < size; i++) {
                auto node = nodes.top();
                nodes.pop();
                answer.push_back(node->val);
                if (node->right)
                    nodes.push(node->right);
                if (node->left)
                    nodes.push(node->left);
            }
        }

        return answer;
    }
};