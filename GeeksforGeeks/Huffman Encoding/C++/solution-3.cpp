class Solution {
  private:
    class Node {
      public:
        int freq, index;
        Node *left;
        Node *right;
        Node(int freq, int index, Node *left = nullptr, Node *right = nullptr) {
          this->freq = freq;
          this->index = index;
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
    vector<string> huffmanCodes(string &s, vector<int> &f) {
      int size = s.size();
      auto comparator = [](Node *a, Node *b) {
        return a->freq == b->freq ? a->index > b->index : a->freq > b->freq;
      };
      priority_queue<Node *, vector<Node *>, decltype(comparator)> pq(
          comparator);

      for (int i = 0; i < size; i++) {
        pq.emplace(new Node(f[i], i));
      }

      if (pq.size() == 1)
        return {"0"};

      while (pq.size() > 1) {
        auto l = pq.top();
        pq.pop();
        auto r = pq.top();
        pq.pop();
        int index = min(l->index, r->index);
        auto node = new Node(l->freq + r->freq, index, l, r);
        pq.emplace(node);
      }

      string comb;
      vector<string> answer;
      answer.reserve(size - 1);
      print(pq.top(), comb, answer);

      return answer;
    }
};