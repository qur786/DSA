class Solution {
  public:
    int minCost(vector<int> &arr) {
      // code here
      int cost = 0;
      priority_queue<int, vector<int>, greater<>> pq;

      for (int n : arr)
        pq.push(n);

      while (pq.size() > 1) {
        int p1 = pq.top();
        pq.pop();
        int p2 = pq.top();
        pq.pop();

        int c = p1 + p2;
        cost += c;

        pq.push(c);
      }

      return cost;
    }
};