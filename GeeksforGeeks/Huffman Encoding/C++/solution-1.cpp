class Solution {
  private:
    class Node {
      public:
        int val;
        Node *left;
        Node *right;
        Node(int val, Node *left = nullptr, Node *right = nullptr) {
          this->val = val;
          this->left = left;
          this->right = right;
        }
    };
    void print(Node *root, string &comb, vector<string> &answer) {
      if (!root)
        return;

      if (!root->left && !root->right) {
        answer.push_back(comb);
        return;
      }

      comb.push_back('0');
      print(root->left, comb, answer);
      comb.pop_back();
      comb.push_back('1');
      print(root->right, comb, answer);
      comb.pop_back();
    }

  public:
    vector<string> huffmanCodes(string &s, vector<int> f) {
      // code here
      map<pair<int, int>, Node *> nodes;

      int size = s.size();

      for (int i = 0; i < size; i++) {
        nodes[make_pair(f[i], i)] = new Node(f[i]);
      }

      priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;

      for (int i = 0; i < size; i++) {
        pq.emplace(f[i], i);
        nodes[pq.top()] = new Node(f[i]);
      }

      if (pq.size() == 1)
        return {"0"};

      while (pq.size() > 1) {
        auto [l, idx1] = pq.top();
        pq.pop();
        auto [r, idx2] = pq.top();
        pq.pop();
        int index = min(idx1, idx2);
        auto node = new Node(l + r, nodes[make_pair(l, idx1)],
                             nodes[make_pair(r, idx2)]);
        pq.emplace(node->val, index);
        nodes[make_pair(node->val, index)] = node;
      }

      string comb;
      vector<string> answer;
      print(nodes[pq.top()], comb, answer);

      return answer;
    }
};