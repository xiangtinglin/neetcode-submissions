
// clang++ .\Test.cpp -std=c++17 -o Test.exe
// .\Test.exe

// #include <iostream>
// #include <vector>

// using namespace std;


/*
 [理解題目]
    # Given: an integer array nums representing the amount of money of each house,
    # return: the maximum amount of money you can rob tonight without alerting the police.
    # note:
        1.only one night!
        2.can't break two adjacent houses!
    
    # target: 選出一些不相鄰的元素，讓總和最大，回傳總和即可。
    # Core:
        每間房子只有「偷」或「不偷」兩種選擇；比較這兩種選擇最後能得到的最大總額。
    # Sol:
        方法	        計算方式	           儲存答案	       是否為 DP？
        1. Brute Force	遞迴，重複算子問題	    沒有快取	    否
        2. Top-down	    遞迴，算過就查快取	    一維 memo[i]	是，一維 DP
        3. Bottom-up	迴圈，依相依順序填表	一維 dp[i]	    是，一維 DP
*/


/*
 [Brute Force]
    T:  O(2^n). ->> for iterating nums (not take / take)
    S:  O(n). ->> for recursion call stack

    # thoughts:
        1.can't break two adjacent houses! ->> look up table: adj
        2.不知道該選哪個，就把兩種選擇都試過:
            | 選擇      | 目前拿到   | 接下來能考慮的範圍 |
            | 不偷 `i`  | `0`       | 從 `i + 1` 開始 |
            | 偷 `i`    | `nums[i]` | 從 `i + 2` 開始 |
          ->> 需要一個函數幫忙回答「剩下的房子最多能拿多少」。
            ->> 定義：
                dfs(i)：只考慮 index i 到最後一間房子時，能拿到的最大金額。
                定義很重要：dfs(i) 不代表一定偷第 i 間，它會比較偷與不偷。   
              ->> 兩種選擇就能寫成：
                    不偷 i：dfs(i + 1)
                    偷   i：nums[i] + dfs(i + 2)         
*/

// class Solution {
// public:
//     int rob(vector<int>& nums) {
//         // 1.call recursion dfs to count the maximun money & return
//         return dfs(nums, 0); // start from hums[0]
//     }
//     // helper- dfs
//     int dfs(vector<int>& nums, int i) {
//         // 1.initial
//         // 2.start from hums[0], range is in nums
//         if (i >= (int)nums.size()) {
//             return 0;
//         }
//         // 3.if choice is skip
//         int skip = 0 + dfs(nums, i + 1); // 下一個能偷
//         // 4.if take
//         int take = nums[i] + dfs(nums, i + 2); // 至少隔一個才能繼續偷
//         // 3.finish the process, compare and return
//         return max(skip, take);
//     }
// };



/*
 [2. Dynamic Programming (Top-Down)]: 遞迴 + Memoization（記憶化）。
    T:  O(n).
        O(n) for memo.assign
        O(n) for call recursion dfs
    S:  O(n).
        O(n) for memo
        O(n) for recursion call stack

    # thoughts:
        1.方法1 Bruete Force會有大量重複計算 the same subproblems many times. 如何省時間? 
            (1)紀錄下算好的數值 memo
            (2)區別尚未處理/處理好的label ->> 更省空間, 就在memo初始化時標註(不用額外開"visit"容器)

        2.To optimize this, we store the result for each index once it’s computed.
            At every house i, you still have two choices: 
            這裡的「累積」不是直接把右邊金額加起來，而是比較：
            memo[i] = max(
                右邊下一間開始的最佳答案,             // 不偷 i
                nums[i] + 右邊隔一間開始的最佳答案    // 偷 i
            );
    # note:
        Top-down 的「上、下」指的是問題的拆解層次，不是陣列的左右位置。
        在這題：
            - 上層大問題：dfs(0)，考慮全部房子，最多能偷多少？
            - 下層小問題：dfs(1)、dfs(2)，考慮剩下較少的房子，最多能偷多少？
            你從大問題開始： dfs(0)
                為了回答它，再往下拆成： dfs(0) = max(dfs(1), nums[0] + dfs(2));
                    接著 dfs(1) 又拆成更小的問題： dfs(1) = max(dfs(2), nums[1] + dfs(3));
        ->> 這種 「從大問題出發，需要什麼小問題，就呼叫它」 的方式，就叫 Top-down。加上 memo，便是 Top-down DP。
*/

// class Solution {
//     // 1.initial, containers: memo
//     vector<int> memo; // memo[index] ->> 當前index 往後"最大可能獲利"
// public:
//     int rob(vector<int>& nums) {
//         memo.assign((int)nums.size(), -1);
//         // 2.call recursion dfs(put the start node into it) and return
//         return dfs(nums, 0); // 從0開始
//     }
//     // helper- dfs
//     int dfs(vector<int>& nums, int index) {
//         // 1.if out of bound
//         if (index >= (int)nums.size()) { // 什麼都偷不到 ->> 0價值
//             return 0;
//         }
//         // 2.if in bound but 已完成計算
//         if (memo[index] != -1) {
//             return memo[index];
//         }
//         // 3.in bound & unvisited: call dfs & 紀錄memo
//         // (1)memo[index] = max(not / take)
//         memo[index] = max(0 + dfs(nums, index + 1), nums[index] + dfs(nums, index + 2)); // max(not take, take)
//         // 4.return memo[index]
//         return memo[index];
//     }
// };



/*
 [3. Dynamic Programming (Bottom-Up)]
    T:  O(n).
        O(n) for dp initializing
        O(n) for iterating nums for loop
    S:  O(n).
        O(n) for dp

    # thoughs:
        1.方法1&2都還是用遞迴 ->> 能不要遞迴?: Instead of deciding recursively, we build the answer step by step.
        2.都是DP, 方法2 3區別?
            都表示：從 i 到最後，最多能偷多少
                memo[i]  // Top-down 使用
                dp[i]    // Bottom-up 使用
            只是取得答案的方法不同：
                Top-down：需要答案時，呼叫函數；算過就直接拿: memo[i] = max(dfs(i + 1), nums[i] + dfs(i + 2));
                Bottom-up：右邊已經算好，直接讀陣列: dp[i] = max(dp[i + 1], nums[i] + dp[i + 2]);
        3.概念:
            For each house i, the maximum money we can have depends on:
                Not robbing it → same money as i + 1
                Robbing it → money at i + best up to i + 2
                ->> We choose the better of the two at every step.
    # note:
        1.此題目: 右-左, 左-右皆可, 依據前面適合先沿用「從 i 到最後」的定義(右-左)，把遞迴改成迴圈
*/

// class Solution {
// public:
//     int rob(vector<int>& nums) {
//         // 1.initial, container: dp
//         int n = (int)nums.size();
//         vector<int> dp(n); // // n 格，每格初始值為 0. 不初始化 -1 !!!(不需看處理過與否)
//         // 2.edge case: nums is empty or only one num
//         if (nums.empty()) {
//             return 0;
//         }
//         if (nums.size() == 1) {
//             return nums[0];
//         }
//         // 3.iterating each nums to count dp[index] (initial first 2 dp[index] first ->> not out of bound)
//         dp[n - 1] = nums[n - 1];
//         dp[n - 2] = max(nums[n - 1], nums[n - 2]);
//         for (int i = n - 3; i >= 0; i--) { // 注意: n = 2 情況
//             dp[i] = max(dp[i + 1], nums[i] + dp[i + 2]);
//         }
//         // 4.out of loop ->> return
//         return dp[0];
//     }
// };



/*
 [4. Dynamic Programming (Space Optimized)]
    T:  O(n).
        O(n) for dp initializing
        O(n) for iterating nums for loop
    S:  O(1).
        O(1) for 2 variables

    # thoughs:
        1.空間還能優化?
            目前的公式： dp[i] = max(dp[i + 1], nums[i] + dp[i + 2]);
            ->> 觀察：每次只需要右邊兩格，不需要保存整個 dp 陣列。
            ->> 因此可以用兩個變數取代
*/

class Solution {
public:
    int rob(vector<int>& nums) {
        // 1.initial, container: dp
        int n = (int)nums.size();
        int dpNext1, dpNext2;
        int dpCurrentMax;
        // 2.edge case: nums is empty or only one num
        if (nums.empty()) {
            return 0;
        }
        if (nums.size() == 1) {
            return nums[0];
        }
        // 3.iterating each nums to count dp[index] (initial first 2 dp[index] first ->> not out of bound)
        dpNext2 = nums[n - 1];
        dpNext1 = max(nums[n - 1], nums[n - 2]);
        for (int i = n - 3; i >= 0; i--) { // 注意: n = 2 情況!!!
            dpCurrentMax = max(dpNext1, nums[i] + dpNext2);
            dpNext2 = dpNext1; // 左移: 移動next1前, 先記下&update next2
            dpNext1 = dpCurrentMax;
        }
        // 4.out of loop ->> return
        return dpNext1;
    }
};



// int main() {
//     Solution sol;

//     vector<int> nums;
//     int n; 
//     cout << "[Enter the number of houses]: "; cin >> n; // Example: input 5
//     cout << "[input nums(" << n << ")]: ";
//     for (int i = 0; i < n; i++) { // Example: input 5 numbers
//         int num;
//         cin >> num;
//         nums.push_back(num);
//     }

//     cout << "Result: " << sol.rob(nums) << endl;
// }