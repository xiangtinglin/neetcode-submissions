// clang++ -Wall -Wextra -Werror -std=c++17 -o Test_int Test_int.cpp

// # include <iostream>
// # include <vector>

// using namespace std;

/*
 [理解題目]
    # Return:
        the “minimum” capability of the robber out of “all the possible ways” to steal “at least k” houses.
        ->> 把所有至少 k 個組合找出來, 分別取max, 再取min
    # note:
        1.steal at least k houses.
        2.capability: the maximum amount of money he steals from one house of all the houses he robbed.
        3.不能打亂 nums，因為房屋位置決定是否相鄰。

    # Sol:
        1.依據題意, 直觀暴力解: 把所有至少 k 個組合找出來, 分別取max, 再取min
            ->> Q: nums.length 最大為 \(10^5\), 每間房子都有「偷／不偷」的選擇，組合數量可能呈指數成長，接近：O(2^n)
            ->> 要省時間
        2.如何從暴力解想到 Binary Search？
            (1)暴力解最後做的事： 
                每個組合產生一個 capability, 最後找最小 capability 
                ->> 真正想找的是一個「數值答案」
                ->> 直接尋找最小值可能不符合k限制，所以反過來問：
                    如果猜 capability 是 x，它足以讓我偷到至少 k 間？
                    （把原本的最佳化問題：最小 capability 是多少？ 轉換成判斷問題：capability = x 可不可行？)
            (2)
                Binary Search：在 capability 數值範圍中左右縮小 
                Greedy scan：  在原始 nums 中從左到右檢查相鄰關係
                    ->> Greedy 能保證找到「最大可選數量」，漏掉其他同樣數量或更差的組合都沒有關係。

                Binary Search
                │
                │ 猜 capability = mid
                │
                └── Greedy
                    檢查在 nums[i] <= mid 的限制下，
                    最多能否偷到至少 k 間？
        # act:
            1. 對 capability 的數值範圍做 Binary Search。
            2. 每次猜 capability = mid。
            3. 保持 nums 原始順序，用 Greedy 檢查：
            能否選出 k 間 nums[i] <= mid 的不相鄰房屋？
            4. 找出第一個可行的 mid。
*/

/*
 [1. Binary + Greedy Search]
    T:  O(n * log(max(nums) - min(nums) + 1)).
        O(n * log(max(nums) - min(nums) + 1)) for while loop to iterate each nums
    S:  O(1).

*/

class Solution {
public:
    int minCapability(vector<int>& nums, int k) {
        // 1.initial
        // 2.Binary range: [min(nums[i]), max(nums[i])], 取mid假設= capability再判斷適合符合at least k
        int low = *min_element(nums.begin(), nums.end());
        int high = *max_element(nums.begin(), nums.end());

        while (low < high) {
            int mid = low + (high - low) / 2; // mid必為整數
            int cnt = 0;
            for (int i = 0; i < (int)nums.size(); i++) {
                if (nums[i] <= mid) {
                    cnt++;
                    i++; // 如果有take ->> 記得skip one adjacent!
                }
            }
            // out of for loop: update the range of capability
            if (cnt >= k) { // 不能 cnt == k 就急著return ->> 還要確定最小可行
                high = mid;
            } else {
                low = mid + 1;
            }
        }
        // 3.return 
        // （雖然過程中的 low 可能不在 nums，但最後的 low(第一個符合k的capability) 一定會等於某個 nums[i]）
        return low;
    }
};


/*
 [2. helper function 版本]
    # 這個版本有三個好處：
        - Binary Search 只負責尋找最小答案。
        - helper 只負責回答「這個 capability 可不可行？」
        - count >= k 時提早返回，不必繼續掃完整個陣列。
*/


// class Solution {
// public:
//     int minCapability(vector<int>& nums, int k) {
//         // 1.initial
//         // 2.Binary range: [min(nums[i]), max(nums[i])], 取mid假設= capability再判斷適合符合at least k
//         int low = *min_element(nums.begin(), nums.end());
//         int high = *max_element(nums.begin(), nums.end());

//         while (low < high) {
//             int mid = low + (high - low) / 2; // mid必為整數
//             // out of for loop: update the range of capability
//             if (canRobAtLeastK(nums, k, mid)) { // call helper func
//                 high = mid;
//             } else {
//                 low = mid + 1;
//             }
//         }
//         // 3.return 
//         // （雖然過程中的 low 可能不在 nums，但最後的 low(第一個符合k的capability) 一定會等於某個 nums[i]）
//         return low;
//     }
// private:
//     // helper func: 只回答y/n
//     bool canRobAtLeastK(vector<int>& nums, int k, int mid) {
//         int cnt = 0;
//         for (int i = 0; i < (int)nums.size(); i++) {
//             if (nums[i] <= mid) {
//                 cnt++;
//                 i++; // 如果有take ->> 記得skip one adjacent!
//             }
//             if (cnt >= k) {
//                 return true; // 可提早回傳
//             }
//         }
//         return false;
//     }
// };


// int main() {
//     Solution sol;
//     vector<int> nums;
//     int k;
//     cout << "[Enter the value of k]: "; cin >> k;
//     int n; cout << "[Enter the number of houses(n)]: "; cin >> n;
//     int maxNonAdjacentHouses = ceil(n / 2);
//     if (n < 1 || k < 1 || k > maxNonAdjacentHouses) {
//         cerr << "Invalid input: k must be between 1 and "
//              << maxNonAdjacentHouses << " for " << n << " houses." << endl;
//         return 1;
//     }

//     cout << "[Enter the values of nums]: ";
//     for (int i = 0; i < n; i++) {
//         int val; cin >> val;
//         nums.push_back(val);
//     }

//     cout << "[Answer(the minimum capability of the robber out of all the possible ways to steal at least k houses)]: " << sol.minCapability(nums, k) << endl; // Output: 5

//     return 0;
// }