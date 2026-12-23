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
    int getMinimumDifference(TreeNode* root) {
        stack<TreeNode*> nodes;
        TreeNode* curr = root;
        int ans = INT_MAX;
        int preVal = INT_MIN;

        while (!nodes.empty() || curr) {
            while (curr) {
                nodes.push(curr);
                curr = curr->left;
            }
            auto node = nodes.top();
            nodes.pop();
            if (preVal != INT_MIN)
                ans = min(ans, node->val - preVal);
            preVal = node->val;
            curr = node->right;
        }

        return ans;
    }
};