class Solution {
  public:
    int minCost(vector<int> &arr) {
      // code here
      priority_queue<int, vector<int>, greater<>> pq;
      for (int n : arr)
        pq.push(n);
      int cost = 0;

      while (pq.size() > 1) {
        auto r1 = pq.top();
        pq.pop();
        auto r2 = pq.top();
        pq.pop();

        int c = r1 + r2;
        cost += c;
        pq.push(c);
      }

      return cost;
    }
};