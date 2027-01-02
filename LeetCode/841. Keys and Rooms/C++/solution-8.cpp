class Solution {
public:
    bool canVisitAllRooms(vector<vector<int>>& rooms) {
        int size = rooms.size();
        vector<bool> visited(size, false);
        stack<int> st;
        st.push(0);
        visited[0] = true;
        int count = 1;

        while (!st.empty()) {
            int node = st.top();
            st.pop();
            for (int n : rooms[node]) {
                if (!visited[n]) {
                    count += 1;
                    st.push(n);
                    visited[n] = true;
                }
            }
        }

        return count == size;
    }
};