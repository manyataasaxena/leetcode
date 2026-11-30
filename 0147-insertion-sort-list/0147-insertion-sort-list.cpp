class Solution {
public:
    ListNode* insertionSortList(ListNode* head) {
        if (!head || !head->next) return head;

        ListNode* dummy = new ListNode(0, head);
        ListNode* lastSorted = head;
        ListNode* curr = head->next;

        while (curr != nullptr) {
            if (lastSorted->val <= curr->val) {
                // Fast path: current node is already in sorted order
                lastSorted = lastSorted->next;
            } else {
                // Find insertion position starting from dummy
                ListNode* prev = dummy;
                while (prev->next->val <= curr->val) {
                    prev = prev->next;
                }

                // Unlink curr and insert after prev
                lastSorted->next = curr->next;
                curr->next = prev->next;
                prev->next = curr;
            }
            curr = lastSorted->next;
        }

        ListNode* sortedHead = dummy->next;
        delete dummy;
        return sortedHead;
    }
};