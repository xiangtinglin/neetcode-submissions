/**
 * Definition of Interval:
 * class Interval {
 * public:
 *     int start, end;
 *     Interval(int start, int end) {
 *         this->start = start;
 *         this->end = end;
 *     }
 * }
 */

/*
 [理解題目]
    # 核心重點: 
        find the "minimum number" of rooms required to schedule all meetings without any conflicts. ->> 找最大重疊數(任何時間點)
    # 舉例:
        時間軸：
            (0,40)   ───────────────────────────
            (5,10)       ─────
            (15,20)               ─────

            - 時間 5～10：有 2 場會議同時進行
            - 時間 15～20：也有 2 場
            - 最大重疊數是 2
    # 把問題轉換成比較簡單的形式？
        每一場會議只會產生兩種事件：
            - start：會議開始，需要占用一間房間
            - end：會議結束，釋放一間房間
        ->> 哪個會議用哪間都可
            因此，我們可以把所有開始時間和結束時間分開：
                intervals = [(0,40), (5,10), (15,20)]
                starts = [0, 5, 15]
        ->> 接著比較下一場會議開始之前，最早結束的會議是否已經結束？
    # Sol: 三種正式解法比較
        解法	          核心資料結構	   時間	        空間	適合情況
        開始／結束雙陣列   排序＋雙指標	    O(n log n)   O(n)	只要求最少房間數
        Min Heap	      Priority Queue  O(n log n)  O(n)	 模擬房間重用、較通用
        Event Sweep Line  事件陣列	      O(n log n)   O(n)	  最大重疊區間類問題

*/

/*
    [1. two pointers & sort]
        # 【解題模板】: Sweep Line（掃描線）
            以後看到「最大同時發生數量」的區間問題，可以想到：
                1. 分離所有 start 和 end
                2. 分別排序
                3. 用雙指標比較下一個 start 和最早的 end
                    start < end：新增一個重疊
                    start >= end：移除一個重疊
                6. 記錄最大重疊數

        T: O(n log n)
            - O(n): separate start and end times
            - O(n log n): sort startV
            - O(n log n): sort endV
            - O(n): two-pointer traversal
            => O(n log n)

        S: O(n)
            - O(n): startV
            - O(n): endV
            => O(2n) = O(n)
*/

// class Solution {
// public:
//     int minMeetingRooms(vector<Interval>& intervals) {
//         // 1.initial, containers: curRooms, result, start, end
//         int curRooms = 0, result = 0;
//         int n = (int)intervals.size();
//         vector<int> startV, endV;
//         // 2.apart intervals to vector<int> start, end
//         for (const Interval& interval : intervals) {
//             startV.push_back(interval.start);
//             endV.push_back(interval.end);
//         }
//         // 3.sort start, end
//         sort(startV.begin(), startV.end());
//         sort(endV.begin(), endV.end());
//         // 4.iterate all start array: 
//         int s = 0, e = 0; // two pointers
//         while (s < n) { 
//             // different situations to count curRooms, result & update two pointers: (1)new room: if (start[s] < end[e]) (2)release room
//             if (startV[s] < endV[e]) {
//                 curRooms++; // new room
//                 result = max(result, curRooms); // compare to keep historical maximum
//                 s++;
//             } else {
//                 curRooms--; // release
//                 e++;
//             }
//         }
//         // 5.return
//         return result;
//     }
// };


/*
 [2. Min-heap]
    T: O(n log n)
        - O(n log n): sort intervals by start time
        - O(n * log n): process n intervals
            top(): O(1)
            pop(): O(log n)
            push(): O(log n)

    S: O(n)
        - Min Heap stores at most n end times

    # 概念:
        依據上面思路, 按照會議的開始時間，依序處理每場會議。
        每遇到一場新會議，就問：目前最早結束的會議，是否已經結束？
        ->> 需要快速找到: 目前所有房間中，最早的結束時間(= min-heap適用)
    # act:
        1.
*/

// class Solution {
// public:
//     int minMeetingRooms(vector<Interval>& intervals) {
//         if (intervals.empty()) {
//             return 0;
//         };
//         // 1.inital, containers: minHeap
//         priority_queue<
//             int,          // Heap 儲存的資料型別
//             vector<int>,  // 底層使用 vector 儲存
//             greater<int>  // 較小值排在頂端
//         > minHeap;
//         // 2.sort intervals by .start
//         sort(intervals.begin(), intervals.end(), 
//             [](const Interval& a, const Interval& b) {
//                 return a.start < b.start; // 是否讓a排前面? true ->> 小到大
//             }
//         );
//         // 3.iterate each intervals: compare the start time with the minimum end in heap to pop/push
//         for (const Interval& i : intervals) {
//             if (!minHeap.empty() && i.start >= minHeap.top()) {
//                 minHeap.pop();
//                 minHeap.push(i.end);
//             } else {
//                 minHeap.push(i.end);
//             }
//         }
//         // 4.out of loop, return
//         return (int)minHeap.size();
//     }
// };


/*
 [3. Event Sweep Line]
    T: O(n log n).
       - O(n) for eventVecPair.push_back
       - O(2n log 2n) for sort the event vector
       - O(2n) for iterate each event to count the minimum rooms
    S: O(n).
       - O(2n) for vector<pair<int, int>> eventVecPair

    # thoughts:
        1.把start/end time視作單一事件 & 賦予意思: start = +1, end = -1
        2.拆開後, 所有events按照time排序(此時不分start or end, 只看早晚) & 計算 +1/-1 過程中紀錄同時在線使用最大值
*/

class Solution {
public:
    int minMeetingRooms(vector<Interval>& intervals) {
        // 1.initial, containers: vector<pair<int, int>>
        vector<pair<int, int>> eventVecPair;
        // 2.iterate each interval to push into event vector
        for (const Interval& i : intervals) {
            eventVecPair.push_back({i.start, 1});
            eventVecPair.push_back({i.end, -1});
        }
        // 3.sort the event vector
            // pair is sorted by time first, then by change.
            // At the same time, -1 comes before +1, ->> 否則有錯誤(多1)
            // so an ending meeting releases its room before another starts.
        sort(eventVecPair.begin(), eventVecPair.end());
        // 4.iterate each event to count the minimum rooms
        int tmp = 0, result = 0;
        for (const auto& p : eventVecPair) {
            tmp += p.second;
            result = max(tmp, result);
        }
        // 5.out of for loop: return
        return result;
    }
};