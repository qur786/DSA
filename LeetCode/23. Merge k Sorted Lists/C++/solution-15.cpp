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
        auto comparator = [](ListNode* a, ListNode* b) {
            return a->val > b->val;
        };
        priority_queue<ListNode*, vector<ListNode*>, decltype(comparator)> pq(
            comparator);
        ListNode* dummy = new ListNode();
        ListNode* curr = dummy;

        for (auto& list : lists)
            if (list)
                pq.push(list);

        while (!pq.empty()) {
            auto node = pq.top();
            pq.pop();
            if (node) {
                curr->next = node;
                curr = curr->next;
                if (node->next)
                    pq.push(node->next);
            }
        }

        return dummy->next;
    }
};