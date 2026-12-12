#include <stack>

using namespace std;

class BSTIterator {
private:
    stack<TreeNode*> st;

    void pushLeftSpine(TreeNode* node) {
        while (node != nullptr) {
            st.push(node);
            node = node->left;
        }
    }

public:
    BSTIterator(TreeNode* root) {
        pushLeftSpine(root);
    }

    int next() {
        TreeNode* curr = st.top();
        st.pop();
        if (curr->right != nullptr) {
            pushLeftSpine(curr->right);
        }
        return curr->val;
    }

    bool hasNext() {
        return !st.empty();
    }
};