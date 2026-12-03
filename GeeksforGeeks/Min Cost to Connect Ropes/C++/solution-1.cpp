class Solution {
  public:
    int minCost(vector<int> &arr) {
      // code here
      int cost = 0;
      priority_queue<int, vector<int>, greater<>> pq;

      for (int n : arr)
        pq.push(n);

      while (pq.size() > 1) {
        int l = pq.top();
        pq.pop();
        int r = pq.top();
        pq.pop();

        cost += l + r;

        pq.push(l + r);
      }

      return cost;
    }
};