#include <vector>

using namespace std;

class Solution {
public:
    vector<int> preorderTraversal(TreeNode* root) {
        vector<int> result;
        TreeNode* curr = root;

        while (curr != nullptr) {
            if (curr->left == nullptr) {
                result.push_back(curr->val);
                curr = curr->right;
            } else {
                // Find the rightmost node in the left subtree
                TreeNode* predecessor = curr->left;
                while (predecessor->right != nullptr && predecessor->right != curr) {
                    predecessor = predecessor->right;
                }

                if (predecessor->right == nullptr) {
                    // Establish temporary thread and visit root before left subtree
                    result.push_back(curr->val);
                    predecessor->right = curr;
                    curr = curr->left;
                } else {
                    // Thread already exists: left subtree is done, restore tree and go right
                    predecessor->right = nullptr;
                    curr = curr->right;
                }
            }
        }

        return result;
    }
};