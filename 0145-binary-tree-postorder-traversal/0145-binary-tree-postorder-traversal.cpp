#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    vector<int> postorderTraversal(TreeNode* root) {
        vector<int> result;
        TreeNode* curr = root;

        while (curr != nullptr) {
            if (curr->right == nullptr) {
                result.push_back(curr->val);
                curr = curr->left;
            } else {
                // Find the leftmost node in the right subtree
                TreeNode* successor = curr->right;
                while (successor->left != nullptr && successor->left != curr) {
                    successor = successor->left;
                }

                if (successor->left == nullptr) {
                    // Establish temporary thread and visit root before right subtree
                    result.push_back(curr->val);
                    successor->left = curr;
                    curr = curr->right;
                } else {
                    // Thread already exists: right subtree is done, restore tree and go left
                    successor->left = nullptr;
                    curr = curr->left;
                }
            }
        }

        // Reverse (Root -> Right -> Left) to get Postorder (Left -> Right -> Root)
        reverse(result.begin(), result.end());
        return result;
    }
};