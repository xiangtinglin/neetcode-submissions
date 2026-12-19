
// clang++ .\Test.cpp -std=c++17 -o Test.exe
// .\Test.exe

// #include <iostream>
// #include <vector>

// using namespace std;


/*
 [理解題目]
    # note:
        1.newInterval.length == 2, 只需要處理一組
        2.端點相同也算重疊，例如 [1,2] 與 [2,3] 要合成 [1,3]
        3.intervals 可能為空: 0 <= intervals.length <= 104
    # 核心:
        將新區間放進已排序且互不重疊的區間陣列，並把它碰到的所有區間合併。
*/


/*
 [1. Approach: One-pass Greedy Linear Scan | NeetCode: 3. Greedy]
    T: O(n).
       O(n) for iterating intervals to compare & push
    S: 
       O(1) extra space.
       O(n) space for the output list.

    # thoughts:
        1.iterating intervals to compare the start/end of newInterval whith each interval to check whether overlapping or not.
    # 
        
*/

// class Solution {
// public:
//     vector<vector<int>> insert(vector<vector<int>>& intervals, vector<int>& newInterval) {
//         // 0.edge case
//         if (intervals.empty()) {
//             return {newInterval};
//         }
//         // 1.initial
//         vector<vector<int>> result;
//         // 2.iterating intervals to compare the start/end of newInterval whith each interval to check whether overlapping or not & deal with it.
//         int s = newInterval[0], e = newInterval[1];
//         int n = (int)intervals.size();
//         for (int i = 0; i < n; i++) {
//             // (1)not overlapping(front/behind)
//             if (intervals[i][1] < s) { // 不重疊的2種情況要分開處理!(front)
//                 result.push_back(intervals[i]);
//             } else if (e < intervals[i][0]) { // behind: 一旦進入此條件, 代表後續無須檢查可收尾了
//                 result.push_back({s, e});
//                 result.insert(result.end(), intervals.begin() + i, intervals.end());
//                 return result; // 直接回傳
//             } else {
//             // (2)overlapping
//                 s = min(intervals[i][0], s), e = max(intervals[i][1], e);
//             }
//         }
//         // 3.out of for loop: 最終版本的newInterval在最後, 記得push
//         result.push_back({s, e});
//         // 4.result
//         return result;
//     }
// };


/*
 [2.Linear Search]
    T: O(n).
        O(n) for Each interval is examined and appended at most once. (res.push_back() takes O(1) amortized time.)
       O(n + 1) for traversing whole intervals to push into res O(1)
    S: 
       O(1) extra space.
       O(n) space for the output list.

    # thoughts: 
        1.Since the intervals are already sorted, we can process them in one pass and split the work into three simple parts:
        2.from left to right(traversing)
*/

class Solution {
public:
    vector<vector<int>> insert(vector<vector<int>>& intervals, vector<int>& newInterval) {
        int s = newInterval[0], e = newInterval[1];
        int i = 0;
        int n = (int)intervals.size();
        vector<vector<int>> res;
        // 1.before
        while (i < n && intervals[i][1] < s) {
            res.push_back(intervals[i]);
            i++;
        }
        // 2.overlap
        while (i < n && intervals[i][0] <= e) { // 能走到這必: intervals[i][1] >= s
            s = min(intervals[i][0], s);
            e = max(intervals[i][1], e);
            i++;
        }
        res.push_back({s, e});
        // 3.after
        while (i < n) { // 剩下的都是after
            res.push_back(intervals[i]);
            i++;
        }
        return res;
    }
};



// int main() {
//     Solution sol;
//     vector<vector<int>> intervals = {
//         {1, 3},
//         {6, 9},
//         {8, 10},
//         {10, 12}
//     };
//     vector<int> newInterval = {2, 5};
//     vector<vector<int>> result = sol.insert(intervals, newInterval);
    
//     cout << "Sorted intervals: ";
//     string comma = "";
//     for (const auto& interval : intervals) {
//         cout << comma;
//         cout << "[" << interval[0] << ", " << interval[1] << "] ";
//         comma = ", ";
//     }
//     cout << endl;

//     cout << "New interval: [" << newInterval[0] << ", " << newInterval[1] << "]" << endl;

//     comma = "";
//     cout << "Result: ";
//     for (const auto& interval : result) {
//         cout << comma;
//         cout << "[" << interval[0] << ", " << interval[1] << "] ";
//         comma = ", ";
//     }   
//     cout << endl;

// };