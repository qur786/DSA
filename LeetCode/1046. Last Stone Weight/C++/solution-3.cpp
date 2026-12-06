class Solution {
public:
    int lastStoneWeight(vector<int>& stones) {
        priority_queue<int> pq;

        for (int s : stones)
            pq.push(s);

        while (pq.size() > 1) {
            int s1 = pq.top();
            pq.pop();
            int s2 = pq.top();
            pq.pop();

            int temp = abs(s2 - s1);

            if (temp > 0)
                pq.push(temp);
        }

        return pq.empty() ? 0 : pq.top();
    }
};