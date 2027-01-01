class Solution {
  public:
    int minCost(vector<int> &arr) {
      // code here
      priority_queue<int, vector<int>, greater<>> pq;
      long long cost = 0;
      for (int n : arr)
        pq.push(n);

      while (pq.size() > 1) {
        int a = pq.top();
        pq.pop();
        int b = pq.top();
        pq.pop();

        cost += a + b;
        pq.push(a + b);
      }

      return cost;
    }
};