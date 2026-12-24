/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode(int x) : val(x), left(NULL), right(NULL) {}
 * };
 */
class Codec {
public:
    // Encodes a tree to a single string.
    string serialize(TreeNode* root) {
        if (!root)
            return "";
        queue<TreeNode*> nodes;
        nodes.push(root);
        string result;
        while (!nodes.empty()) {
            int size = nodes.size();
            for (int i = 0; i < size; i++) {
                auto node = nodes.front();
                nodes.pop();
                if (!result.empty())
                    result.push_back(',');
                result.append(node ? to_string(node->val) : "#");

                if (node) {
                    nodes.push(node->left);
                    nodes.push(node->right);
                }
            }
        }
        return result;
    }

    // Decodes your encoded data to tree.
    TreeNode* deserialize(string data) {
        if (data.empty())
            return nullptr;
        stringstream ss(data);
        string word;
        getline(ss, word, ',');
        TreeNode* root = new TreeNode(stoi(word));
        queue<TreeNode*> nodes;
        nodes.push(root);
        while (!nodes.empty()) {
            auto node = nodes.front();
            nodes.pop();
            if (getline(ss, word, ','))
                if (word != "#") {
                    node->left = new TreeNode(stoi(word));
                    nodes.push(node->left);
                }
            if (getline(ss, word, ',')) {
                if (word != "#") {
                    node->right = new TreeNode(stoi(word));
                    nodes.push(node->right);
                }
            }
        }
        return root;
    }
};

// Your Codec object will be instantiated and called as such:
// Codec ser, deser;
// TreeNode* ans = deser.deserialize(ser.serialize(root));