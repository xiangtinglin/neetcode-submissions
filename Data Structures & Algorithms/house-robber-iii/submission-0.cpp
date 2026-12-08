// clang++ -Wall -Wextra -Werror -std=c++17 -o Test_int Test_int.cpp

# include <iostream>
# include <vector>
# include <unordered_map>

using namespace std;


/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */

/*
 [理解題目]
    # Given: the root of the binary tree
    # return: the maximum amount of money
    # note:
        1.can't: xtwo directly-linked houses were broken
    # thoughts:
        1.理解成：
            (1)House Robber I 的「相鄰 index 不能同時選」，現在變成 Binary Tree 的「父節點與直接子節點不能同時選」。
                規則：
                    搶目前節點 → 左右 child 都不能搶
                    不搶目前節點 → 左右 child 可以搶，也可以不搶
                    兄弟節點不直接相連，因此可以同時搶
            (2)「DP + tree」
            (3)subtree 必須回傳兩種狀態：
                skip：不搶目前 node 時，這棵 subtree 的最大金額
                rob：搶目前 node 時，這棵 subtree 的最大金額
                ->> 用containers存: pair<int, int>
            (4)這題的tree跟前面的linear結構不同:
                左右 subtree 的金額必須合併, 不能各自求出每條路徑最大值後，再直接比較
                ->> Tree 的左右分支有時需要相加；每個分支內部又要分別進行搶或不搶的選擇。
                ->> 每個node都有兩個情況: skipNode, takeNodes
                ->> containers: pair<int, int> 分別代表當前node skip/take 的最大數值

*/

/*
    # 最佳
 [1. Postorder DFS + Tree DP(optimal)]
    T:  O(n) for traversing whole tree each node for one time
    S:  O(n) for worse-case height of tree
*/

// struct TreeNode {
//     int val;
//     TreeNode* left;
//     TreeNode* right;
//     TreeNode() : val(0), left(nullptr), right(nullptr) {}
//     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
//     TreeNode(int x, TreeNode* left, TreeNode* right) : val(x), left(left), right(right) {}
// };

class Solution {
public:
    int rob(TreeNode* root) {
        // 1.initial
        // 2.call recursion dfs from root to bottom and then count / compare bottom up
        auto result = dfs(root);
        // 3.compare the top node(skip/take) and return
        return max(result.first, result.second);
    }
    // helper- dfs
    pair<int, int> dfs(TreeNode* node) { // pair<int skip, int take>
        // 1.if tree is empty
        if (!node) {
            return {0, 0};
        }
        // 2.left / right tree
        auto left = dfs(node->left);
        auto right = dfs(node->right);
        // 3.deal with current node: skip/take
        int skipNode = max(left.first, left.second) + max(right.first, right.second); // 不需實際列出4種可能
        int takeNode = node->val + left.first + right.first; // l r都不能選
        // 4.compare & return
        return {skipNode, takeNode};
    }
};



/*
 [2. Dynamic Programming (Memoization)] top-down recursion
    T: O(n)
       - Each node's DP result is fully computed once.
       - Later repeated calls return the memo result.
       - unordered_map lookup is O(1) on average.

    S: O(n)
       - O(n) for unordered_map<TreeNode*, int> memo.
       - O(h) for the recursion call stack.
         Worst case: O(n) for a skewed tree.
       - Total worst-case space: O(n).
    # thoughts:
        1. memo[node]
            = 以 node 為 root 的 subtree，在沒有 parent 限制下最多能搶多少
        2. act:
            先進入 root 後, 遞迴計算下面的 subtree
            leaf 最先完成答案
            答案由 leaf 往 parent 回傳
            root 最後加總並完成
*/

// class Solution {
//     // containers- memo
//     unordered_map<TreeNode* , int> memo;
// public:
//     int rob(TreeNode* root) {
//         // 1.initial
//         memo[nullptr] = 0;
//         // 2.call dfs & return
//         return dfs(root);
//     }
//     // helper- dfs
//     int dfs(TreeNode* node) {
//         // 1.if (already in memo)
//         if (memo.find(node) != memo.end()) {
//             return memo[node];
//         }
//         // --uncounted--
//         // 2.left, right subtree
//         int left = dfs(node->left);
//         int right = dfs(node->right);
//         // 3.skip current node
//         int skip = 0 + left + right;
//         // 4.take current node
//         int take = node->val;
//         if (node->left) { // 必要: 因為下面會指到孫節點
//             take += dfs(node->left->left);
//             take += dfs(node->left->right);
//         }
//         if (node->right) {
//             take += dfs(node->right->left);
//             take += dfs(node->right->right);
//         }
//         // 5.compare & assign & return
//         memo[node] = max(skip, take);
//         return memo[node];
//     }
// };



// int main() {
//     Solution sol;

//     TreeNode* root = new TreeNode(3);
//     root->left = new TreeNode(2);
//     root->right = new TreeNode(3);
//     root->left->left = new TreeNode(1);
//     root->left->right = nullptr;
//     root->right->left = nullptr;
//     root->right->right = new TreeNode(1);
//     cout << "Tree: " << endl;
//     cout << "      " << root->val << endl;
//     cout << "     / \\" << endl;
//     cout << "    " << root->left->val << "   " << root->right->val << endl;
//     cout << "   / \\   / \\" << endl;
//     cout << "  " << root->left->left->val << "   " << "null" << "   " << "null" << "   " << root->right->right->val << endl;
    
//     int result = sol.rob(root);
//     cout << "Maximum amount of money that can be robbed: " << result << endl;

//     return 0;
// }