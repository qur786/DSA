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
    vector<int> largestValues(TreeNode* root) {
        if (!root)
            return {};
        queue<TreeNode*> nodes;
        nodes.push(root);
        vector<int> answer;

        while (!nodes.empty()) {
            int size = nodes.size();
            int maxVal = INT_MIN;

            for (int i = 0; i < size; i++) {
                auto node = nodes.front();
                nodes.pop();

                maxVal = max(maxVal, node->val);

                if (node->left)
                    nodes.push(node->left);
                if (node->right)
                    nodes.push(node->right);
            }

            answer.push_back(maxVal);
        }

        return answer;
    }
};