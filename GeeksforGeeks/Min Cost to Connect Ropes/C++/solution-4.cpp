class Solution {
  public:
    int minCost(vector<int> &arr) {
      // code here
      priority_queue<int, vector<int>, greater<>> pq;

      for (int n : arr)
        pq.push(n);

      long long cost = 0;

      while (pq.size() > 1) {
        auto l = pq.top();
        pq.pop();
        auto r = pq.top();
        pq.pop();

        cost += l + r;

        pq.push(l + r);
      }

      return cost;
    }
};