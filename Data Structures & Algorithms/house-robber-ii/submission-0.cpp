
// clang++ .\Test.cpp -std=c++17 -o Test.exe
// .\Test.exe

// #include <iostream>
// #include <vector>

// using namespace std;

/*
 [理解題目]
    # note:
        1.The houses are arranged in a circle
        2.cannot rob two adjacent houses
    # thoughts:
        1.這題其實不是要重新發明一套 DP，而是： 
            ->> 把「環形房屋」拆成兩次「直線版 House Robber」，最後取最大值。
            ->> House Robber II = max（不看最後一間的 House Robber I，不看第一間的 House Robber I）。
        2.與 House Robber I 唯一的差別是：
            House Robber I：0 — 1 — 2 — 3
            House Robber II：0 — 1 — 2 — 3
                            └───────────┘
            ->> 因此，第 0 間和最後一間不能同時搶。
            ->> 可把「圓形」拆成「直線」理解:
                (1)情況 A：不考慮最後一間
                    處理 nums[0] ~ nums[n - 2]
                    這個範圍允許搶第一間，但沒有最後一間，因此不會出現首尾衝突。
                (2)情況 B：不考慮第一間
                    處理: nums[1] ~ nums[n - 1]
                    這個範圍允許搶最後一間，但沒有第一間，因此也不會出現首尾衝突。
                ->> 最後取兩者較大值：
                    max(
                        robRange(nums, 0, n - 2),
                        robRange(nums, 1, n - 1)
                    );
                ->> 合法選擇只有三種可能：
                    選擇情況	            落在哪個範圍
                    搶第一間、不搶最後一間	情況 A
                    不搶第一間、搶最後一間	情況 B
                    第一間和最後一間都不搶	A、B 都能涵蓋
                    ->> 因此，不會漏掉任何合法答案。

*/

/*
 [1. Dynamic Programming bottom-up (Space Optimized)]
    T:  O(n).
        O(2n) for calling twice helper func(dp) to iterate the rob range (~houses)
    S:  O(1). for some variables

    # thoughts:
        1.circle 可能導致adjacent排擠問題, 只有頭尾house ->> 分2種情境(排除頭/尾)計算dp, 再比較哪個dp最大

*/

class Solution {
public:
    int rob(vector<int>& nums) {
        // 1.initial
        int n = (int)nums.size();
        // 2.edge case
        if (nums.empty()) {
            return 0;
        }
        if (n == 1) {
            return nums[0];
        }
        if (n == 2) {
            return max(nums[0], nums[1]);
        }
        // 3.run bottom-up DP on two linear ranges and return the larger result.
        // 3.return
        return max(dpRange(nums, 0, n - 2), dpRange(nums, 1, n - 1));
    }
    // helper- dp
    int dpRange(vector<int>& nums, int start, int end) {
        // 1.intial: dp[start], dp[start + 1]
        int prev1 = 0, prev2 = 0, currentMax = 0;
        // 2.iterating the range from start to end & count each dp amount & then update, move on
        for (int i = start; i <= end; i++) {
            int skip = prev1;
            int take = prev2 + nums[i];
            currentMax = max(skip, take);
            prev2 = prev1;
            prev1 = currentMax;
        }
        // 3.return the final dp[end]
        return prev1;
    }
};


// int main() {
//     Solution sol;
//     vector<int> nums = {2, 3, 0, 2};
//     cout << "[Input(houses circle)]:";
//     for (int num : nums) {
//         cout << num << " ";
//     }
//     cout << endl;

//     int result = sol.rob(nums);
//     cout << "[Maximum amount that can be robbed]: " << result << endl; // Output: 3
    
//     return 0;
// }