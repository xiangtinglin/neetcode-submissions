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
        T: O(n * log n).
           O(n) for iterating apart intervals to vector<int> start, end
           O(n * log n) for sort two vector
           O(n) for iterate all start array(while loop)
        S: O(n).
           O(2n) for apart intervals to vector<int> start, end
*/

class Solution {
public:
    int minMeetingRooms(vector<Interval>& intervals) {
        // 1.initial, containers: curRooms, result, start, end
        int curRooms = 0, result = 0;
        int n = (int)intervals.size();
        vector<int> startV, endV;
        // 2.apart intervals to vector<int> start, end
        for (const Interval& interval : intervals) {
            startV.push_back(interval.start);
            endV.push_back(interval.end);
        }
        // 3.sort start, end
        sort(startV.begin(), startV.end());
        sort(endV.begin(), endV.end());
        // 4.iterate all start array: 
        int s = 0, e = 0; // two pointers
        while (s < n) { 
            // different situations to count curRooms, result & update two pointers: (1)new room: if (start[s] < end[e]) (2)release room
            if (startV[s] < endV[e]) {
                curRooms++; // new room
                result = max(result, curRooms); // compare to keep historical maximum
                s++;
            } else {
                curRooms--; // release
                e++;
            }
        }
        // 5.return
        return result;
    }
};