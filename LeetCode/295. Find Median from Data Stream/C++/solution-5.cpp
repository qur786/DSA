class MedianFinder {
private:
    priority_queue<int> lower;
    priority_queue<int, vector<int>, greater<>> upper;
    void balance() {
        if (lower.size() > upper.size() + 1) {
            upper.push(lower.top());
            lower.pop();
        } else if (upper.size() > lower.size()) {
            lower.push(upper.top());
            upper.pop();
        }
    }

public:
    MedianFinder() {}

    void addNum(int num) {
        if (!upper.empty() && num > upper.top())
            upper.push(num);
        else
            lower.push(num);

        balance();
    }

    double findMedian() {
        if (lower.size() != upper.size())
            return (double)lower.top();

        return ((double)lower.top() + (double)upper.top()) / 2.0;
    }
};

/**
 * Your MedianFinder object will be instantiated and called as such:
 * MedianFinder* obj = new MedianFinder();
 * obj->addNum(num);
 * double param_2 = obj->findMedian();
 */