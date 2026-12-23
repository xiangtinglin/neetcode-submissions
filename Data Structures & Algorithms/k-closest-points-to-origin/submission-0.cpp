// clang++ -Wall -Wextra -Werror -std=c++17 -o Test_int Test_int.cpp

// # include <iostream>
// # include <vector>

// using namespace std;


/*
 [理解題目]
    # goal: 從所有點中，回傳距離原點最近的 k 個點。
        ->> 計算每個點離原點多遠，挑出最小的 k 個。
    # note:
        1. return the answer in any order.(unique)
        2. 只比大小: 
            不需要開根號, double dist = sqrt(x * x + y * y);
            - 避免不必要的 sqrt
            - 使用整數比較
            - 避免浮點數精度問題
        3. 1 <= k
        4. 可能為負: -10^4 <= xi, yi <= 10^4
    # question:
        1.第 k 名的距離出現並列，可能產生不同組答案!!!
            ->> 不會有此情況, 因為題目已設定: The answer is guaranteed to be unique (except for the order that it is in).(但能可能存在距離同的座標)
*/

/*
 [1. Sorting]
    T: O(n log n).
       - O(n log n) for sorting points by suqre of distance
       - O(k) for creating new vector & put k closest
    S: O(log n).
       - O(log n) or O(1) or O(n) for sorting points by suqre of distance(depends on what kind of sort & language)
       - O(k) for output space (not auxiliary space)

    # thoughts:
        1.先計算距離平方, 再排序對照對應座標: 用map?
            ->> ❌不用map, 時間複雜度O(n), 且多了空間
            ->> 設定sort規則取代map!!!
*/

// class Solution {
// public:
//     vector<vector<int>> kClosest(vector<vector<int>>& points, int k) {
//         // 1.initial
//         // 2.count the distance & sort
//         sort(points.begin(), points.end(), [] (const auto& a, const auto& b) { // 會直接改序原本array points
//             int dA = a[0] * a[0] + a[1] * a[1];
//             int dB = b[0] * b[0] + b[1] * b[1];
//             return dA < dB;
//         });
//         // 3.get k closest & return
//         return vector<vector<int>>(points.begin(), points.begin() + k); // 會建立一個新的 vector，把前 k 個點放進去
//     }
// };


/*
 [2. Max-Heap]
    T: O(n log k).
       1. Traverse all points:
          - O(n) iterations
          - Compute squared distance: O(1)
          - Heap push: O(log k)
          - size check: O(1)
          - If size > k, heap pop: O(log k)
          Total: O(n log k)
       2. Extract k points from heap:
          - top(): O(1)
          - res.push_back(): amortized O(1)
          - heap pop(): O(log k)
          Total: O(k log k)
       Overall:
          O(n log k + k log k)
          Since k <= n, simplify to O(n log k).

    S: O(k) auxiliary space, excluding output.
       - Max Heap stores at most k points: O(k)
       Output space:
       - res stores k points: O(k)
       Including output, total space is still O(k).

    # thoughts:
        1. Max Heap 的頂端正是最大值, 維持 k 個(超過就pop)：
             8  ← top，目前最差的候選
            / \
           2   5
    # Act:
        1. 計算距離平方
        2. 放入 Max Heap
        3. 如果 heap 數量超過 k，就刪除最遠的點
    # note: C++ 的 priority_queue 預設就是 Max Heap
*/

// class Solution {
// public:
//     vector<vector<int>> kClosest(vector<vector<int>>& points, int k) {
//         // 1.initial, containers
//         priority_queue<pair<int, vector<int>>> maxHeap; // C++ 預設 maxHeap
//         vector<vector<int>> res;
//         // 2.traversing the points to count distance/push & check if > k then pop top
//         for (const auto& p : points) {
//             int d = p[0] * p[0] + p[1] * p[1];
//             maxHeap.push({d, p}); // ⚠️heap用push, 不是push_back
//             if ((int)maxHeap.size() > k) {
//                 maxHeap.pop();
//             }
//         }
//         // 3.push k into res & return
//         while (!maxHeap.empty()) {
//             res.push_back(maxHeap.top().second);
//             maxHeap.pop();
//         }
//         return res;
//     }
// };



/*
 [3. min heap]
    n = points.size(), Heap capacity = n - k

    T: O(n log(n-k+1)). Worst case: O(n log n)
       1. Traverse all n points:
          - n iterations: O(n)
          - Compute squared distance: O(1)
          - Heap push: O(log(n-k+1))
          - Heap size check: O(1)

       2. During traversal, pop happens exactly k times:
          - top(): O(1)
          - res.push_back(): amortized O(1)
          - Heap pop: O(log(n-k+1))

       More precisely: O(n log(n-k+1) + k log(n-k+1))
       Since k <= n: O(n log(n-k+1))
       Worst case: O(n log n)

    S: O(n) for worse-case.
       Auxiliary space:
          - minHeap stores at most n-k points
            (temporarily n-k+1 before pop)
          - O(n-k)
       Output space:
          - res stores k points
          - O(k)
       Including output:
          O((n-k) + k) = O(n)

    # thoughts:
        1.用max-heap 最自然且c++的priority 預設
            ->> 但也能用min heap
*/

// class Solution {
// public:
//     vector<vector<int>> kClosest(vector<vector<int>>& points, int k) {
//         // 1.initial
//         vector<vector<int>> res;
//         using Element = pair<int, vector<int>>;
//         priority_queue<Element, vector<Element>, greater<Element>> minHeap;
//         // 2.traversing points to count & push into minHeap, if size > (n-k) then pop top to result vector
//         int n = (int)points.size();
//         for (const auto& p : points) {
//             int d = p[0] * p[0] + p[1] * p[1];
//             minHeap.push({d, p}); // ⚠️heap用push, 不是push_back
//             if ((int)minHeap.size() > (n - k)) {
//                 res.push_back(minHeap.top().second);
//                 minHeap.pop();
//             }
//         }
//         // 3.return
//         return res;
//     }
// };



/*
 [4. QuickSelect]
    T: Average: O(n); Worst: O(n²) 我的版本固定選最右邊作為 pivot，因此已排序或特殊輸入可能觸發最差情況。
       - O(n^2) for worse case keeping calling helper(quick select partition func) until meet target 
    S: O(k).
       - O(1) for auxiliary space
       - O(k) for output space

    # thoughts:
        1.從 Sorting 的瓶頸推導: Sorting 會把所有點完整排好 O(n log n)
            ->> 但題目只要求：找出最近的 k 個點，而且這 k 個點內部不必排序。
            ->> 所以我們其實只需要把陣列分成：[ 最近的 k 個點 | 其他點 ]
                (這就是 QuickSelect 的目標。)
        2.核心工具：Partition
            先選一個點作為 pivot，然後重新排列:
            距離 <= pivot 的點 | pivot | 距離 > pivot 的點
            ->> QuickSelect 不在意左半部內部順序，只在意 pivot 落在哪個 index。
            ->> 要找哪個index?: 最近的 k 個點
        3.搞懂pointers角色功能:
            [l ........ i-1][i ........ j-1][j ........ r-1][r]
                  小數區          大數區         未檢查       pivot
                <= pivot        > pivot

            - i：「下一個小數應放的位置」（可能指向第1個未檢查元素，不一定是第一個大數）
            - j：目前正在檢查的位置
            - r：pivot
            - l：此次範圍的固定左界
*/

class Solution {
public:
    vector<vector<int>> kClosest(vector<vector<int>>& points, int k) {
        // 1.initial
        int l = 0, r = (int)points.size() - 1;
        int pivot = (int)points.size(); // ⚠️initial 注意edge case! 當 k = point.size() 時 ->> index of pivot 永遠 != k ->> while loop 永遠出不來❗️ 2️⃣或是 改成 target = k-1
        // 2.keep calling helper(quick select partition func) until meet target
        while (pivot != k) {
            pivot = partition(points, l, r);
            if (pivot == k) {
                break;
            } else if (pivot < k) {
                l = pivot + 1;
            } else {
                r = pivot - 1;
            }
        }
        // 3.return the previous k half of points
        return vector<vector<int>>(points.begin(), points.begin() + k); // 不是 +(k - 1), 因為最後不包含 ->> [ , )
    }
private:
    // helper func
    // euclideanS formula
    int euclideanS(vector<int>& p) {
        return p[0] * p[0] + p[1] * p[1];
    }
    // quick select partition func
    int partition(vector<vector<int>>& points, int l, int r) {
        // 1.initial, pointers, dist
        int i = l;
        int pivotDist = euclideanS(points[r]);
        // 2.traversing points(j): compare the distance of pivot & j ->> whether swap(i, j)
        for (int j = l; j < r; j++) {
            if (euclideanS(points[j]) < pivotDist) {
                swap(points[i], points[j]);
                i++;
            }
        }
        // 3.final swap: pivot & i
        swap(points[i], points[r]);
        // 4.return index of pivot
        return i;
    }
};


// int main() {
//     Solution sol;
//     vector<vector<int>> points = {{3, 3}, {5, -1}, {-2, 4}};

//     cout << "[Input points]:";
//     string comma = "";
//     for (const auto& point : points) {
//         cout << comma << "[" << point[0] << ", " << point[1] << "]";
//         comma = ", ";
//     }
//     cout << endl;

//     int k;
//     cout << "[Enter the number of closest points to find]: ";
//     cin >> k;

//     vector<vector<int>> result = sol.kClosest(points, k);

//     cout << "[The closest " << k << " points to the origin are]:";
//     comma = "";
//     for (const auto& point : result) {
//         cout << comma << "[" << point[0] << ", " << point[1] << "]";
//         comma = ", ";
//     }
//     cout << endl;

//     return 0;
// }