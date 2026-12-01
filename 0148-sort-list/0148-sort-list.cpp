class Solution {
private:
    // Splits the list after 'step' nodes and returns the head of the remaining list
    ListNode* split(ListNode* head, int step) {
        if (!head) return nullptr;
        for (int i = 1; head->next && i < step; ++i) {
            head = head->next;
        }
        ListNode* rest = head->next;
        head->next = nullptr;
        return rest;
    }

    // Merges two sorted lists, appends to 'tail', and returns the new tail
    ListNode* merge(ListNode* l1, ListNode* l2, ListNode* tail) {
        ListNode* curr = tail;
        while (l1 && l2) {
            if (l1->val < l2->val) {
                curr->next = l1;
                l1 = l1->next;
            } else {
                curr->next = l2;
                l2 = l2->next;
            }
            curr = curr->next;
        }
        curr->next = l1 ? l1 : l2;
        while (curr->next) {
            curr = curr->next;
        }
        return curr;
    }

public:
    ListNode* sortList(ListNode* head) {
        if (!head || !head->next) return head;

        int length = 0;
        for (ListNode* curr = head; curr; curr = curr->next) {
            length++;
        }

        ListNode dummy(0, head);
        for (int step = 1; step < length; step <<= 1) {
            ListNode* prev = &dummy;
            ListNode* curr = dummy.next;

            while (curr) {
                ListNode* left = curr;
                ListNode* right = split(left, step);
                curr = split(right, step);
                prev = merge(left, right, prev);
            }
        }

        return dummy.next;
    }
};