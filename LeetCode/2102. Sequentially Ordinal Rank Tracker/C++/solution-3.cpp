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
    int count = 0;
    void balance() {
        if (this->upper.size() > count) {
            this->lower.push(this->upper.top());
            this->upper.pop();
        } else if (this->upper.size() < count) {
            this->upper.push(this->lower.top());
            this->lower.pop();
        }
    }

public:
    SORTracker() {}

    void add(string name, int score) {
        this->upper.emplace(score, name);
        this->balance();
    }

    string get() {
        count += 1;
        string answer = this->lower.top().second;
        this->balance();

        return answer;
    }
};

/**
 * Your SORTracker object will be instantiated and called as such:
 * SORTracker* obj = new SORTracker();
 * obj->add(name,score);
 * string param_2 = obj->get();
 */