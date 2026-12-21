
// clang++ .\Test.cpp -std=c++17 -o Test.exe
// .\Test.exe

// #include <iostream>
// #include <vector>
// #include <map>

// using namespace std;


/*
 [理解題目]
    # thoughts:
        1.treversing the whole intervals 
        2.sort needed
        3.side-by-side comparison
    # note:
        1. 1 <= intervals.length <= 10^4 
    # Sol:
        | 方法              | 時間            | 額外空間（不含輸出） | 是否優化 |
        | Sorting + Merge   | \(O(n\log n)\) | 通常 \(O(\log n)\)  | 最通用、首選 |
        | Sweep Line + `map`| \(O(n\log n)\) | \(O(n)\)           | 沒優化複雜度，反而較耗空間 |
        | Coordinate Array  | \(O(n+m)\)     | \(O(m)\)           | 座標範圍小時，時間可能更快 |
        __________________________
        Sorting + Merge：最通用，這題首選。
        Sweep Line：這題沒有複雜度優勢，但能推廣到重疊數量與時間事件問題。
        Coordinate Array：在座標範圍小時，可以用 O(m) 空間換取 O(n+m) 時間。
*/

/*
 [1. Sorting & trversing while loop]
    T: O(n log n).
       O(n log n + n) sort the array, then traversing the intervals
    S: 
       O(1) or O(n) space depending on the sorting algorithm.
       O(n) for output list
*/

// class Solution {
// public:
//     vector<vector<int>> merge(vector<vector<int>>& intervals) {
//         // 1.inital
//         vector<vector<int>> res;
//         // 2.sort the array (by the start time)
//         sort(intervals.begin(), intervals.end());

//         int n = (int)intervals.size();
//         // 3.traversing the intervals
//         for (int i = 0; i < n; i++) {
//             // (1)side-by-side comparison: overlapping or note(before)- 2 type situations without after
//             int s = intervals[i][0], e = intervals[i][1];
//             while (i < (n - 1) && e >= intervals[i + 1][0]) { // deal with overlapping, 能到此一定符合 current.end >= next.start
//                 e = max(e, intervals[i + 1][1]);
//                 i++; // update!!!
//             }
//             // without after: sorted to comfirm no any one case
//             res.push_back({s, e}); // 如果沒進while loop: e < next.start ->> before, 直接push 
//         }
//         // 4.return
//         return res;
//     }
// };


/*
 [2. sweep line & map]
    Let:
        n = number of intervals
        K = number of distinct event positions, K <= 2n

    T: O(n log K + K) = O(n log n) in the worst case.
       - O(n * log K) for traversing intervals to build eventMP: each map search/insertion costs O(log K)
       - O(K) for traversing all distinct events to count & merge/push.

    S: O(K) = O(n) in the worst case.
       - O(K) auxiliary space for eventMP
       - O(n) output space for res

       Since K <= 2n:
       O(n) auxiliary space in the worst case.
*/

class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        // 1.initial, containers: map
        vector<vector<int>> res;
        map<int, int> eventMP; // C++ 的map key有序
        for (const auto& eachI : intervals) {
            eventMP[eachI[0]]++;
            eventMP[eachI[1]]--;
        }
        // 2.traversing the map to count & copare the situations
        bool RoundStart = false;
        int start, activate = 0;
        for (const auto& [position, cnt] : eventMP) {
            if (!RoundStart) {
                start = position;
                RoundStart = true; // update
            }
            activate += cnt;
            
            if (activate == 0) {
                res.push_back({start, position});
                activate = 0;
                RoundStart = false;
            }
        }
        // 3.return
        return res;
    }
};



// int main() {
//     Solution sol;
//     vector<vector<int>> intervals = {{1, 3}, {8, 10}, {2, 9}, {15, 18}};
//     vector<vector<int>> mergedIntervals = sol.merge(intervals);

//     cout << "Original Intervals: ";
//     string comma = "";
//     for (const auto& interval : intervals) {
//         cout << comma << "[" << interval[0] << ", " << interval[1] << "]";
//         comma = ", ";
//     }
//     cout << endl;

//     cout << "Merged Intervals: ";
//     comma = "";
//     for (const auto& interval : mergedIntervals) {
//         cout << comma << "[" << interval[0] << ", " << interval[1] << "]";
//         comma = ", ";
//     }
//     cout << endl;

//     return 0;
// }