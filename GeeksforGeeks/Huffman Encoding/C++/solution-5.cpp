class Solution {
  private:
    class Node {
      public:
        int freq, idx;
        Node *left, *right;
        Node(int freq, int idx, Node *left = nullptr, Node *right = nullptr) {
          this->freq = freq;
          this->idx = idx;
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
      int size = f.size();
      auto comparator = [](Node *a, Node *b) {
        return a->freq == b->freq ? a->idx > b->idx : a->freq > b->freq;
      };
      priority_queue<Node *, vector<Node *>, decltype(comparator)> pq(
          comparator);

      for (int i = 0; i < size; i++) {
        pq.push(new Node(f[i], i));
      }

      if (pq.size() == 1)
        return {"0"};

      while (pq.size() > 1) {
        auto n1 = pq.top();
        pq.pop();
        auto n2 = pq.top();
        pq.pop();
        int fr = n1->freq + n2->freq;
        Node *n = new Node(fr, min(n1->idx, n2->idx), n1, n2);
        pq.push(n);
      }
      string comb;
      vector<string> answer;
      print(pq.top(), comb, answer);
      return answer;
    }
};