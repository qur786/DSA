class SORTracker {
private:
    static constexpr auto comparator1 = [](auto& a, auto& b) {
        return a.first == b.first ? a.second > b.second : a.first < b.first;
    };
    static constexpr auto comparator2 = [](auto& a, auto& b) {
        return a.first == b.first ? a.second < b.second : a.first > b.first;
    };
    priority_queue<pair<int, string>, vector<pair<int, string>>,
                   decltype(comparator1)>
        lower;
    priority_queue<pair<int, string>, vector<pair<int, string>>,
                   decltype(comparator2)>
        upper;
    int query = 0;
    void balance() {
        if (upper.size() < query) {
            upper.push(lower.top());
            lower.pop();
        } else if (upper.size() > query) {
            lower.push(upper.top());
            upper.pop();
        }
    }

public:
    SORTracker() {}

    void add(string name, int score) {
        upper.emplace(score, name);
        balance();
    }

    string get() {
        query += 1;
        auto [score, name] = lower.top();
        balance();
        return name;
    }
};

/**
 * Your SORTracker object will be instantiated and called as such:
 * SORTracker* obj = new SORTracker();
 * obj->add(name,score);
 * string param_2 = obj->get();
 */