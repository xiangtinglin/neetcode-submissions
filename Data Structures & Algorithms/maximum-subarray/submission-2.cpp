// clang++ -Wall -Wextra -Werror -std=c++17 -o Test_int Test_int.cpp

// # include <iostream>
// # include <vector>

// using namespace std;


/*
 [理解題目]
    # Target: 陣列中找出一段「連續、非空、長度不限」的區間，使其總和最大，並回傳。
    # constraints:
        1. array 不為空, 至少有1個: 1 <= nums.length <= 10^5
        2. element 有負數: -10^4 <= nums[i] <= 10^4
    # Follow up: 
        If you have figured out the O(n) solution, try coding another solution using the “divide and conquer approach”, which is more subtle.
    # thoughts:
        1. 直觀思考: 
            (1)Brute Force- double loop
            (2)Recursion dfs- 不能中斷選要連續（非每個數字都面臨2個選擇- 選/不選）
                ->> Recursion(dfs): 時間效率太差O(2^n)
    # Sol:
        | 學習順序 | 解法           | Time | Space | 學習重點 |
        | 1 | Brute Force         | O(n³) | O(1) | 窮舉所有可能 |
        | 2 | Improved Brute Force| O(n²) | O(1) | 消除重複加總 |
        | 3 | Dynamic Programming | O(n)  | O(n) | 消除重複比較 |
        | 4 | 🔥 Kadane's Algorithm| O(n) | O(1) | 消除不必要的記憶體 |
        | 5 | Recursion           | O(n²) | O(n) | 遞迴決策 |
        | 6 | Top-Down DP         | O(n)  | O(n) | Memoization |
        | 7 | Bottom-Up DP（雙狀態）| O(n)  | O(n) | 狀態轉移 |
        | 8 | Divide & Conquer    | O(n log n) | O(log n) | 分治法 |
*/

/*
 [1. Brute Force]
    T: O(n^2)
       O(n^2) for traversing nums bouble loop
    S: O(1) for auxiliary

    # Q: 太慢!!! Time Limit Exceeded
*/

// class Solution {
// public:
//     int maxSubArray(vector<int>& nums) {
//         // 1. initial
//         int n = (int)nums.size();
//         int res = nums[0]; // ⚠️初始化要注意負數比大小問題!!!
//         // 2. traversing nums to try different start & combination & note maximum
//         for (int i = 0; i < n; i++) {
//             int tmp = 0;
//             for (int j = i; j < n; j++) {
//                 tmp += nums[j];
//                 res = max(tmp, res);
//             }
//         }
//         // 3. return
//         return res;
//     }
// };



/*
 [2. Recursion- dfs]
    T: O(n^2)
       O(n^2) for calling recursion dfs
       尚未開始的狀態，可以繼續保持尚未開始。一旦進入 true 就不會回到 false。
       因此每一層只會多出一個節點。 T(n) = 1+2+3+ ... + n
    S: O(n) for auxiliary.
       O(n) for calling stack(recursion dfs)

    # thoughts:
        1. Recursion dfs- 不能中斷選要連續（非每個數字都面臨2個選擇- 選/不選）
            ->> 開始選擇後不能中斷穿插
            ->> 起始點是關鍵 ->> bool flag 標識
    # Q: 太慢!!! Time Limit Exceeded
*/

// class Solution {
// public:
//     int maxSubArray(vector<int>& nums) {
//         // 1. initial
//         bool flag = false;
//         int start = 0;
//         // 2. call recursion dfs to get max
//         // 3. return
//         return dfs(nums, start, flag);
//     }

// private:
//     // healper func
//     int dfs(vector<int>& nums, int index, bool flag) {
//         // 1. initial
//         int n = (int)nums.size();
//         // 2. edge case/at the end(final one)
//         if (index == (n - 1)) {
//             return (flag) ? max(0, nums[index]) : nums[index]; // 如已開始, 可決定要不要選最後一個; 如未開始, 必選至少1個（直接選最後）
//         }
//         // 3. if flag is true: (1)choose cur & keep going next (2)not choose cur & stop & return back
//         if (flag) {
//             return max(0, nums[index] + dfs(nums, index + 1, true)); // 已開始: 不選後back tracing 或 選+繼續call stack
//         }
//         // 4. if flag is false(not started): compare max(keep not choose & choose + keep going)
//         return max(
//             dfs(nums, index + 1, false), nums[index] + dfs(nums, index + 1, true)
//         );
//         // 5. return
//     }
// };



/*
 [3. Recursion + Memoization → Dynamic Programming (Top-Down)]
    T: O(n).
       - O(2*n) for creating & initializing vector<vector<int>> memo.
       - O(2*n) for calling recursion dfsMem with memoization.(每個狀態最多完整計算一次，之後的重複呼叫只需 O(1) 查表。Time = {狀態數量} * {每個狀態的額外工作量} = 2n * O(1)

    S: O(n) for auxiliary.
       O(2*n) for the memorization table.(vector<vector<int>> memo)
       O(n) for the recursion stack(dfsMem.)
    
    # Q: 本題 n 最大為 10^5, 即使用 Memoization，遞迴深度仍然可能造成 Stack Overflow。因此實際考試更推薦接下來的迭代寫法。

    # thoughts:
        1. Brute Force & Recursion dfs 都太慢, 能線性時間?
        2. 當已經有正確解法，但時間太慢時，先思考：
            我現在做了哪些重複的事情？
            哪些資訊其實不需要保留？
            能否利用上一次的結果，在 O(1) 內得到下一次的結果？ ->> DP !
        
        ->> Brute Force / Recursion 可以分別走向兩條最佳化路線。
            - DFS 會反覆計算相同的 (i, started)。
            - 利用 memo 記錄已計算過的答案。
            - 相同狀態直接回傳，避免重複展開遞迴。
    # Sol:
        Step 1. 找出 DFS 的重複工作(*):
            dfs(0,F)
                |
            dfs(1,F)  ----------------------   dfs(1,T)
                |                                  |
            dfs(2,F)  ------------ dfs(2,T)*   dfs(2,T)*
                |                      |           |
            dfs(3,F)  --dfs(3,T)*  dfs(3,T)*   dfs(3,T)*
        Step 2. Memoization（記憶化）
        Step 3. 如何選擇資料結構？
                (1)觀察 function: dfs(nums, index, started)
                    哪些參數會改變，而且會影響答案？
                    參數	    可能狀態
                    nums	    固定不變
                    index	    0 ~ n-1
                    started	    false、true
                    總共最多有：  2n
                    ->> 常見 2D 矩陣
                        (INT_MIN 代表尚未計算。本題合法答案不可能等於 INT_MIN，所以可以安全拿來作為標記。)
*/

// class Solution {
// public:
//     int maxSubArray(vector<int>& nums) {
//         // 1. initial, containers
//         int n = (int)nums.size();
//         vector<vector<int>> memo(n, vector<int>(2, INT_MIN));
//         // 2. call dfs
//         // 3. return
//         return dfsMem(nums, 0, false, memo);
//     }
// private:
//     // helper func- dfs
//     int dfsMem(vector<int>& nums, int index, bool started, vector<vector<int>>& memo) {
//         // 1. initial, containers
//         int tmpRes;
//         // 2. deal with situations
//         // 2-0. if is counted- memo[index][started] != INT_MIN
//         if (memo[index][started] != INT_MIN) {
//             return memo[index][started];
//         }
//         // 2-1. Base case- final one
//         if (index == (int)nums.size() - 1) {
//             tmpRes = (started) ? max(0, nums[index]) : nums[index];
//         }
//         // 2-2. normal case: keep going
//         else if (started) {
//             tmpRes = max(0, nums[index] + dfsMem(nums, index + 1, true, memo));
//         } else { // 未開始
//             tmpRes = max(0 + dfsMem(nums, index + 1, false, memo), nums[index] + dfsMem(nums, index + 1, true, memo));
//         }
//         // 3. return
//         memo[index][started] = tmpRes;
//         return tmpRes;
//     }
// };



/*
 [4. Dynamic Programming — Bottom-Up（雙狀態）]
    T: O(n).
       - O(n) for creating & initializing the 2D DP table.
       - O(n) for traversing nums from right to left.
       - O(1) for each state transition.
    S: O(n) for auxiliary space.
       - O(n) for the 2D DP table (n * 2).
       - O(1) for additional variables.

    # thoughts:
        1. 如何從 DP Top-Down 推導到 DP Bottom-Up？
            | Step 1. 找出上一個方法的瓶頸: Recursion + memorization  
                Top-Down DP 已經達到 O(n)，但是：
                - Recursion 需要額外的 Call Stack。
                - 存在 Function Call Overhead。
                - n 最大為 \(10^5\)，可能造成 Stack Overflow。
                Q: 能不能保留原本的狀態轉移邏輯，直接使用"迴圈"完成計算？
            | Step 2. 保留原本的 State 定義: dp[i][0]、dp[i][1]
            | Step 3. 將 Recursion 翻譯成 DP
                (1)已經開始（Stop or Extend）
                    - 原: max(0, nums[i] + dfsMem(nums, i + 1, true, memo));
                    - 改成: dp[i][1] = max(0, nums[i] + dp[i + 1][1]);
                (2)尚未開始（Skip or Start）
                    - 原:
                        max(
                            dfsMem(nums, i + 1, false, memo),
                            nums[i] + dfsMem(nums, i + 1, true, memo)
                        );
                    - 改成:
                        max(
                            0 + dp[i + 1][0],
                            nums[i] + dp[i + 1][1]
                        );
            | Step 4. Determine traversal direction.
                (1) Top-Down:
                    - Recursive calls: i -> i+1.
                    - Results are computed during stack unwinding.
                (2) Bottom-Up:
                    - dp[i] depends on dp[i+1].
                    - Must compute dp[i+1] before dp[i].
                    - Traverse from right to left.
*/

// class Solution {
// public:
//     int maxSubArray(vector<int>& nums) {
//         // 1.initial
//         int n = (int)nums.size();
//         vector<vector<int>> dp(n, vector<int>(2)); // 若沒指定, initial會是0
//         // 2.Base-case, 0: false; 1:true
//         dp[n - 1][0] = nums[n - 1]; // 最後一個若未開始, 必須至少一個
//         dp[n - 1][1] = max(0, nums[n - 1]); // 若已開始: 可繼續選 or 不選(stop)
//         // 3.traverse nums to fill the DP table(from right to left) & note max
//         for (int i = (n - 2); i >= 0; i--) { // ⚠️right to left(i--)
//             // (1)not started
//             dp[i][0] = max(0 + dp[i + 1][0], nums[i] + dp[i + 1][1]);
//             // (2)have started
//             dp[i][1] = max(0, nums[i] + dp[i + 1][1]); // 0 為到此結束, 不會繼續往下傳
//         }
//         // 4.return: 每輪都計算當前狀態對應dp格子內的max數值, 所以回傳最左邊的
//         return dp[0][0]; // 第一個開始前一定是 false: 0, 
//         /*
//         dp[0][1] 存在，但從原始問題的初始狀態不合法
//         ❌ 不能寫 max(dp[0][0], dp[0][1]); ->> ⚠️ 若是全負數 array 且 必須選至少一個, dp[0][1] 當下會馬上停止(雖然更大但不符合實際)
//         */
//     }
// };



/*
🏅最佳解:
 [5. Space-Optimized DP - Kadane's Algorithm(right to left)]- 2 variables instead of 2D table
    我的方法就是 Kadane's Algorithm 的反向等價版本，對應 NeetCode 第 6 種方法。 兩者的狀態定義及更新時機略有不同，但核心演算法相同。

    T: O(n).
       - O(n) for traversing nums with DP(2 variables instead of table, from right to left)
    S: O(1) for auxiliary space.

    # thoughts: 如何省空間? ->> 可以不要列表?
        Step 1. 觀察記憶體的使用情況:
            dp[i][0] = max(dp[i + 1][0], nums[i] + dp[i + 1][1]);
            dp[i][1] = max(0, nums[i] + dp[i + 1][1]);
                當計算 dp[1] 時: 需要 dp[2][0]、需要 dp[2][1] - 不需要 dp[3]。
                當計算 dp[0] 時: 需要 dp[1][0]、需要 dp[1][1] - 不需要 dp[2]、dp[3]。
            ->> 無論陣列有多長，每次都只需要下一列的兩個數值。
            ->> 因此可以用兩個變數取代整張 DP Table。
                int notStarted;  // 原本的 dp[i+1][0]
                int started;     // 原本的 dp[i+1][1]
*/

// class Solution {
// public:
//     int maxSubArray(vector<int>& nums) {
//         // 1. initial
//         int n = (int)nums.size();
//         // 2. traverse nums with DP(2 variables instead of table, from right to left)
//         int notStarted = nums[n - 1], started = max(0, nums[n - 1]);
//         for (int i = (n - 2); i >= 0; i--) {
//             notStarted = max(notStarted, nums[i] + started); // ⚠️ 順序不能對調->> 以免覆蓋前1個started數值
//             started = max(0, nums[i] + started);
//         }
//         // 3. return
//         return notStarted;
//     }
// };



/*
🏅最佳解:
 [6. Kadane's Algorithm]
    # Intuition:
        We want the maximum sum of a contiguous subarray. Kadane’s Algorithm is based on one simple observation:
            if the running sum becomes negative, keeping it will only reduce the sum of any future subarray
    T: O(n).
       - O(n) for traversing nums once & count curSum/maxSum (from left to right)
    S: O(1) for auxiliary space.
    
    # thoughts:
        變數	 功能	                              初始化目的
        maxSub	記錄目前找到的最大 Subarray Sum	       提供合法的比較基準
        curSum	記錄以目前位置結尾的最大 Subarray Sum	準備開始累加
*/

// class Solution {
// public:
//     int maxSubArray(vector<int>& nums) {
//         // 1. initial
//         // 2. traverse nums once & count curSum/maxSum (from left to right)
//         int curSum = 0;
//         int maxSum = nums[0]; // 可初始化任意數, 只是此寫法from left 先給nums[0]
//         for (int num : nums) {
//             if (curSum < 0) {
//                 curSum = 0; // 💡當前累積數curSum若為負數, 帶著繼續必更小->> 先記錄當前最大後reset再繼續
//             }
//             curSum += num;
//             maxSum = max(maxSum, curSum);
//         }
//         // 3. return
//         return maxSum;
//     }
// };



/*
 [7. Divide & Conquer]
    T: O(n * log n).
       - O(log n) recursion depth.
       - O(n) total work per recursion level.
        * note: 
            每一個子問題都要掃描自己的左右區間來尋找 Cross Max, 每層總工作量最多 O(n):
            T(n) = 2T(n/2) + O(n)。

    S: O(log n) for auxiliary space.
       - O(log n) for recursion stack.
       - O(1) extra space per stack frame.

    # thoughts:
        1.已有最佳解法了。練習用不同思路: 透過分解問題與合併答案來設計演算法。
        2.跟之前的recursion有什麼不同?:
            演算法	             Recursion	            Iteration
            Dynamic Programming	Top-Down DP	           Bottom-Up DP
            Divide & Conquer	Recursive Merge Sort   Bottom-Up Merge Sort
    # Sol:
        | Step 1. 什麼是 Divide & Conquer？
            Divide & Conquer（分治法）有三個核心步驟:
            |   | 名稱         | 思考方式 |
            | 1 | Divide 分割  | 能不能把大問題切成較小的同類問題？ |
            | 2 | Conquer 解決 | 能不能遞迴解決每個子問題？ |
            | 3 | Combine 合併 | 如何利用子問題的結果得到原始問題的答案？ |
        | Step 2. Divide後會發現: 任何合法的 Subarray 和中點的位置關係，必為以下三種情況之一:
            Case 1完全位於左側、Case 2: 包含中間元素、Case 3:完全位於右側
            ->> Case 2 需要設計合併方法, 其他可遞迴求解

    # Act:
        1. Divide:
           將 nums[l...r] 分割為左、中、右。
           - Left:  [l, m-1]
           - Mid:   m
           - Right: [m+1, r]

        2. Conquer:
           Maximum Subarray 必定屬於三種情況之一。
           (1) Entirely in the left half.
           (2) Entirely in the right half.
           (3) Contains the middle element.

        3. Combine:
           Cross Max 必須包含 nums[m]，且保持連續。
           ->> Left: maximum suffix sum.
           ->> Right: maximum prefix sum.

           crossMax = leftSum + nums[m] + rightSum;

        4. Return:
           max(leftMax, rightMax, crossMax).

    # Edge Cases:
        - Empty range: return INT_MIN.
        - Single element: return nums[l].
        - leftSum & rightSum can be 0.
        - Do NOT reset curSum during cross scans.
*/

class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        // 1.initial
        int n = (int)nums.size();
        int l = 0, r = n - 1;
        // 2.divide & conquer- call helper func- recursion dfs
        return dfs(nums, l, r);
        // 3.return
    }
private:
    // helper- divide & conquer(recursion dfs)
    int dfs(vector<int>& nums, int l, int r) {
        // 1.initial
        // 2.Base case
        if (l > r) {
            return INT_MIN; // 若為空subarray, 則不能是 0, 以免後面max() 被選到虛構的0
        }
        if (l == r) {
            return nums[l]; // 只有1個數, 直接回傳
        }

        // [divide]
        int m = l + (r - l) / 2;

        // [conquer]
        // 3.(1)leftMax
        int leftMax = dfs(nums, l, m - 1);
        // 3.(2)rightMax
        int rightMax = dfs(nums, m + 1, r);
        // 3.(3)crossMax
        int crossMax;
        int leftSum = 0, rightSum = 0, curSum = 0;
        for (int i = (m - 1); i >= l; i--) { // middle 往左累積
            curSum += nums[i];
            leftSum = max(leftSum, curSum);
        }

        curSum = 0;
        for (int j = (m + 1); j <= r; j++) {
            curSum += nums[j];
            rightSum = max(rightSum, curSum);
        }
        
        crossMax = leftSum + nums[m] + rightSum;
        // 4.return: compare & choose max
        return max({leftMax, crossMax, rightMax}); // maxSubArray在純左/純右/跨中間
    }
};


// int main() {
//     Solution sol;
//     vector<int> nums = {-2,1,-3,4,-1,2,1,-5,4};
//     string comma = "";

//     cout << "[Input array]: ";
//     for (int num : nums) {
//         cout << comma << num;
//         comma = ", ";
//     }
//     cout << endl;

//     int result = sol.maxSubArray(nums);
//     cout << "[Maximum subarray sum]: " << result << endl; // Expected output: 6

//     return 0;
// }