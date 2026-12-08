/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
public:
    ListNode* mergeKLists(vector<ListNode*>& lists) {
        ListNode* dummy = new ListNode();
        ListNode* curr = dummy;
        auto comparator = [](ListNode* a, ListNode* b) {
            return a->val > b->val;
        };
        priority_queue<ListNode*, vector<ListNode*>, decltype(comparator)> pq(
            comparator);

        for (ListNode* l : lists)
            if (l)
                pq.emplace(l);

        while (!pq.empty()) {
            auto top = pq.top();
            pq.pop();
            curr->next = top;
            curr = curr->next;

            if (top->next)
                pq.emplace(top->next);
        }

        ListNode* result = dummy->next;
        delete dummy;

        return result;
    }
};