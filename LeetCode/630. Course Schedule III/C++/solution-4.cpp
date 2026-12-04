class Solution {
public:
    int scheduleCourse(vector<vector<int>>& courses) {
        int size = courses.size();
        long long t = 0;
        sort(courses.begin(), courses.end(),
             [](auto a, auto b) { return a[1] < b[1]; });
        priority_queue<int> durations;

        for (int i = 0; i < size; i++) {
            durations.push(courses[i][0]);
            t += courses[i][0];

            if (t > courses[i][1]) {
                t -= durations.top();
                durations.pop();
            }
        }

        return durations.size();
    }
};