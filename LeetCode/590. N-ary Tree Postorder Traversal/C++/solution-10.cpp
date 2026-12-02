/*
// Definition for a Node.
class Node {
public:
    int val;
    vector<Node*> children;

    Node() {}

    Node(int _val) {
        val = _val;
    }

    Node(int _val, vector<Node*> _children) {
        val = _val;
        children = _children;
    }
};
*/

class Solution {
public:
    vector<int> postorder(Node* root) {
        if (!root)
            return {};
        stack<pair<Node*, bool>> nodes;
        nodes.emplace(root, false);
        vector<int> answer;

        while (!nodes.empty()) {
            auto& node = nodes.top();

            if (node.second) {
                answer.push_back(node.first->val);
                nodes.pop();
            } else {
                for (auto it = node.first->children.rbegin();
                     it != node.first->children.rend(); it++)
                    nodes.emplace(*it, false);

                node.second = true;
            }
        }

        return answer;
    }
};