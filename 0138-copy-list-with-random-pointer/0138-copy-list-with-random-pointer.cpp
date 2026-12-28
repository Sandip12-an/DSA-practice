/*
// Definition for a Node.
class Node {
public:
    int val;
    Node* next;
    Node* random;

    Node(int _val) {
        val = _val;
        next = nullptr;
        random = nullptr;
    }
};
*/

class Solution {
public:
    Node* copyRandomList(Node* head) {
        if (!head) {
            return nullptr;
        }
        Node* curr = head;
        while (curr) {
            Node* copy = new Node(curr->val);
            copy->next = curr->next;
            curr->next = copy;
            curr = copy->next;
        }
        curr = head;
        while (curr) {
            if (curr->random) {
                curr->next->random = curr->random->next;
            }
            curr = curr->next->next;
        }
        Node dummy(0);
        Node* copyTail = &dummy;
        curr = head;

        while (curr) {
            Node* copy = curr->next;
            Node* nextOrig = copy->next;

            copyTail->next = copy;
            copyTail = copy;

            curr->next = nextOrig;
            curr = nextOrig;
        }

        return dummy.next;
    }
};
