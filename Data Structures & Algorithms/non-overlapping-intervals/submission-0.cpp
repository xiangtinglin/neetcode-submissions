// clang++ -Wall -Wextra -Werror -std=c++17 -o Test_int Test_int.cpp

// # include <iostream>
// # include <vector>
// # include <algorithm>

// using namespace std;

/*
 [理解題目]
    # target:
        - to make the rest of the intervals non-overlapping.
        - return the minimum number of intervals you need to remove 
    # note:
        1.def of non-overlapping: For example, [1, 2] and [2, 3] are non-overlapping.
        2.至少1個: 1 <= intervals.length <= 10^5
        3.可為負數: -5 * 10^4 <= starti < endi <= 5 * 10^4
            ->> 注意初始化: 不能隨意賦值
    # thoughts:
        1.第一個關鍵轉換:
            直接思考「最少刪掉幾個」不太直觀。
            反過來想：如果要刪得最少，就等於要留下最多的互不重疊區間。 ->> 最少刪除數量 = n - max(kept)
            ->> 原問題可以改寫成：如何從所有區間中，挑出數量最多、彼此不重疊的區間？
                (這個轉換就是後面暴力法、DP 和 Greedy 的共同起點。)
    # Sol:
        | 方法                       | 複雜度       | 學習目的 |
        | 1. Brute-force Recursion  | `O(2^n)`     | 從 `skip/take` 建立完整搜尋 |
        | 2. Greedy — Sort by Start | `O(n log n)` | 重疊時保留較小的 `end` |
        | 3. Greedy — Sort by End   | `O(n log n)` | 標準、最簡潔的正式解法 |
*/


/*
 [1. Recursion(sorted)]
    T: O(2^n).
       - O(n log n) for sorting intervals
       - O(2^n) for calling recursion dfs
    S: O(n)
       - O(log n) for sorting intervals
       - O(n) for calling recursion stack dfs with decisions of n times.

    # thoughts:
        1.要留下最多的互不重疊區間。
            ->> 拆解成: 每個區間面臨2個選擇(1)skip (2)take: prerequisite is not overlapped with prev
            ->> DFS 找出最多可以保留的互不重疊區間數 maxKept
                minRemoved = n - maxKept
*/

// class Solution {
// public:
//     int eraseOverlapIntervals(vector<vector<int>>& intervals) {
//         // 1.intitial, containers
//         sort(intervals.begin(), intervals.end()); // sort needed before traversing intervals and call recursion
//         // 2.call dfs with parameter(index, prev) to get max(take) to count min(num of remove)
//         // 3.return
//         return (int)intervals.size() - dfs(intervals, 0, -1);
//     }
// private:
//     // helper func- recursion dfs
//     int dfs(vector<vector<int>>& intervals, int index, int prevIndex) {
//         // 1.edge case/ if end
//         int n = (int)intervals.size();
//         if (index == n) {
//             return 0;
//         }
//         // 2.skip
//         int curN = 0 + dfs(intervals, index + 1, prevIndex); // skip 當前時
//         // 3.deal with "take" to count max(take)
//         if (prevIndex == -1 || intervals[prevIndex][1] <= intervals[index][0]) { // take: 一開始 或 沒重疊
//             curN = max(curN, 1 + dfs(intervals, index + 1, index));
//         }
//         // 4.return
//         return curN;
//     }
// };



/*
 [2. Greedy- Sort by start]
    T: O(n log n).
       O(n log n) for sorting by start
       O(n) for traversing intervals to compare & count
    S: O(log n) or O(1) or O(n) depending on the sorting algorithm.
        (C++ std::sort 通常是原地交換，但仍有 O(log n) 的內部 stack；若忽略排序內部空間，才會把 Greedy 額外空間寫成 O(1)。而其他像是Merge sort則是O(ns))

    # thoughts:
        1.Greedy 不會同時嘗試：skip 與 take
            ->> 遇到兩個區間重疊時，它直接作出一個選擇：保留結束時間比較早的區間，刪除結束時間比較晚的區間。
                (一般來說，局部最好確實不一定能推出全域最好。這題之所以可以，是因為能用「交換論證」證明：把較晚結束者換成較早結束者，永遠不會傷害後續解答。)
*/

// class Solution {
// public:
//     int eraseOverlapIntervals(vector<vector<int>>& intervals) {
//         // 1.initial
//         // 2.sort by start
//         sort(intervals.begin(), intervals.end());
//         // 3.traversing intervals to compare prev/cur intervals & count num of minRemove
//         int n = (int)intervals.size();
//         int res = 0;
//         int prevE = intervals[0][1]; // 記得放著!!!
//         for (int i = 1; i < n; i++) { // 從 1 開始
//             int s = intervals[i][0], e = intervals[i][1];
//             // (1)not overlap
//             if (prevE <= s) {
//                 prevE = e;
//             } else {
//             // (2)overlap
//                 res++;
//                 prevE = min(prevE, e);
//             }
//         }
//         // 4.return
//         return res;
//     }
// };



/*
 [3. Greedy- sort by end]
    T/S: 同2. Greedy- sort by start

    # thoughts: 
        如果一開始就按照 end 從小到大排序, 結束較早的區間一定排前面, 遇到重疊時，就不需要再比較 min()，因為前一個保留的區間本來就結束較早。
*/

class Solution {
public:
    int eraseOverlapIntervals(vector<vector<int>>& intervals) {
        sort(intervals.begin(), intervals.end(), [] (auto& a, auto& b) {
            return a[1] < b[1]; // end 由小到大
        });

        int n = (int)intervals.size();
        int prevE = intervals[0][1];
        int res = 0;
        for (int i = 1; i < n; i++) { // 注意用 ; 不是 ,
            int s = intervals[i][0], e = intervals[i][1];
            if (prevE <= s) {
                prevE = e;
            } else {
                res++;
                // 🚫不可用: prevE = intervals[i - 1][1]; 
                // prevE 的正確意義->> 不是陣列中前一個區間的結束位置。而是：最後一個真正被保留區間的結束位置。(因此不能用：intervals[i - 1][1], 因為可能已經被刪除)
            }
        }
        return res;
    }
};


// int main() {
//     Solution sol;
//     vector<vector<int>> intervals = {{1,2},{2,3},{3,4},{1,3}};

//     cout << "Input intervals: ";
//     string comma = "";
//     for (const auto& interval : intervals) {
//         cout << comma << "[" << interval[0] << "," << interval[1] << "]";
//         comma = ", ";
//     }
//     cout << endl;

//     cout << "Minimum number of intervals to remove: ";
//     cout << sol.eraseOverlapIntervals(intervals) << endl; // Output: 1

//     return 0;
// }