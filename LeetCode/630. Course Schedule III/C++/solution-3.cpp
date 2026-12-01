class Solution {
public:
    int scheduleCourse(vector<vector<int>>& courses) {
        int size = courses.size();
        sort(courses.begin(), courses.end(),
             [](const auto& v1, const auto& v2) { return v1[1] < v2[1]; });

        int t = 0;
        priority_queue<int> pq;

        for (int i = 0; i < size; i++) {
            t += courses[i][0];
            pq.push(courses[i][0]);

            if (t > courses[i][1]) {
                t -= pq.top();
                pq.pop();
            }
        }

        return pq.size();
    }
};