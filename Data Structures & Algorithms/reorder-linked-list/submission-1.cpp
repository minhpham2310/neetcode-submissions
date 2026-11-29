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
    void reorderList(ListNode* head) {
        ListNode* fastptr = head;
        ListNode* slowptr = head;
        while (fastptr && fastptr->next){
            fastptr = fastptr->next->next;
            slowptr = slowptr->next;
        }
        cout << slowptr->val << "\n";
        ListNode* iter = nullptr;
        while (slowptr){
            ListNode* cur = slowptr;
            slowptr=slowptr->next;
            cur->next = iter;
            iter = cur;
        }
        ListNode* cur = head;
        while (cur){
            ListNode* next = cur->next;
            cur->next = iter;
            cur = next;
            swap(cur, iter);
        }
    }
};
