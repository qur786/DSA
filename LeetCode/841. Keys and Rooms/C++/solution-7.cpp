class Solution {
public:
    bool canVisitAllRooms(vector<vector<int>>& rooms) {
        int size = rooms.size();
        vector<bool> visited(size, false);
        stack<int> st;
        st.push(0);
        visited[0] = true;

        while (!st.empty()) {
            int node = st.top();
            st.pop();
            for (int n : rooms[node]) {
                if (!visited[n]) {
                    st.push(n);
                    visited[n] = true;
                }
            }
        }

        auto valid =
            none_of(visited.begin(), visited.end(), [](int a) { return !a; });

        return valid;
    }
};