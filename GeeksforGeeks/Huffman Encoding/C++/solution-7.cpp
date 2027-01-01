class Solution {
  private:
    struct Node {
        int freq, idx;
        Node *left = nullptr, *right = nullptr;

      public:
        Node(int freq, int idx, Node *left = nullptr, Node *right = nullptr)
            : freq(freq), idx(idx), left(left), right(right) {}
    };
    void traverse(Node *root, string &comb, vector<string> &answer) {
      if (!root)
        return;

      if (!root->left && !root->right) {
        answer.push_back(comb);
        return;
      }

      comb.push_back('0');
      traverse(root->left, comb, answer);
      comb.pop_back();

      comb.push_back('1');
      traverse(root->right, comb, answer);
      comb.pop_back();
    }

  public:
    vector<string> huffmanCodes(string &s, vector<int> f) {
      // code here
      auto comparator = [](Node *a, Node *b) {
        return a->freq == b->freq ? a->idx > b->idx : a->freq > b->freq;
      };
      priority_queue<Node *, vector<Node *>, decltype(comparator)> pq(
          comparator);
      int size = f.size();
      for (int i = 0; i < size; i++)
        pq.push(new Node(f[i], i));

      if (pq.size() == 1)
        return {"0"};

      while (pq.size() > 1) {
        auto a = pq.top();
        pq.pop();
        auto b = pq.top();
        pq.pop();
        pq.push(new Node(a->freq + b->freq, min(a->idx, b->idx), a, b));
      }

      vector<string> answer;
      answer.reserve(size);
      string comb;

      traverse(pq.top(), comb, answer);

      return answer;
    }
};