// clang++ -Wall -Wextra -Werror -std=c++17 -o Test_int Test_int.cpp

// # include <iostream>
// # include <vector>

// using namespace std;


/*
 [理解題目]
    # goal: 
        eturn the kth largest element in the array
        Can you solve it without sorting?
    # note:
        1.可能為負: -10^4 <= nums[i] <= 10^4
        2.重複數字也佔名次
            Note that it is the kth largest element in the sorted order, not the kth distinct element.
*/


/*
 [1. Sorting]
    T: O(n log n).
       - O(n log n) for std::sort.
    S: 
       S: O(log n) auxiliary space for the recursion stack
       in the libstdc++ Introsort implementation.
*/

// class Solution {
// public:
//     int findKthLargest(vector<int>& nums, int k) {
//         // 1.initial
//         // 2.sort the nums(⚠️greater!)
//         sort(nums.begin(), nums.end(), [] (const int& a, const int& b) {
//             return a > b;
//         });
//         // 3.get the kth element & return
//         return nums[k - 1];
//     }
// };


/*
 [2. Min-Heap]
    T: O(n * log k).
       - O(n * log k).
          O(n) for traversing nums:
            O(log k) for operating minHeap(push/pop)
    S: O(k).
       - O(k) for auxiliary space: minHeap

    # thoughts:
        1.要 Kth, 除了sort 還能用 min heap, 先保留 k, 最後再pop top
*/

// class Solution {
// public:
//     int findKthLargest(vector<int>& nums, int k) {
//         // 1. initial
//         priority_queue<int, vector<int>, greater<int>> minHeap;
//         // 2. traversing nums to push into min-heap(k)
//         for (int n : nums) {
//             minHeap.push(n);
//             if ((int)minHeap.size() > k) {
//                 minHeap.pop();
//             }
//         }
//         // 3. final pop the top & return
//         return minHeap.top();
//     }
// };



/*
 [3. 🔥Quick select(難)]
    T:
       - traversing nums until finding the target k
            O(n^2) for worse-case of while loop & partition
            O(n) for average: n + n/2 + n/4 + ... < 2n，所以是 O(n)
    S: O(1)
       - O(1) for auxiliary space.

    # thoughts:
        1.搞懂pointers角色功能(3-ways):
            [ > pivot | == pivot | 未分類 | < pivot ]
                       eqL         i   eqR

            - eqL: 等值pivot的左界
            - eqR: 等值pivot的右界
            - i: 搜尋未分類的數
        2. rangeL 是左側大值區的下一個空位。i 到 rangeR 是未檢查區。兩者之間的 [rangeL, i - 1] 是已確認等於 pivot 的區間。
            目前的 nums[i]	 交換後要移動誰？	為什麼？
            > pivotValue	++rangeL、++i	大值已放到左邊。換回 i 的是已確認的等值，或這次是自己跟自己交換
            == pivotValue	++i	            把這格納入等值區
            < pivotValue	--rangeR	    從右端換進 i 的值還沒檢查，下一輪要再看同一格
*/

class Solution {
public:
    int findKthLargest(vector<int>& nums, int k) {
        // 1. initial
        int n = (int)nums.size();
        int L = 0, R = n - 1;
        int pivot = n - 1;
        int target = k - 1;
        // 2. traversing nums until finding the target k
        while (L <= R) {
            // (1) call helper func- QuickSelect(partition) & fit k or not
            pivot = partition(nums, target, L, R);
            if (pivot == target) {
                break;
            } else if (pivot > target) {
                R = pivot - 1;
            } else {
                L = pivot + 1;
            }
        }
        // 3.return
        return nums[pivot];
    }
private:
    // healper
    int partition(vector<int>& nums, int target, int rangeL, int rangeR) {
        // 1.initial
        int localPivot = nums[rangeR];
        // 2.traversing the range: compare the pivot with j ->> whether swap
        int i = rangeL;
        while (i <= rangeR) { // 不用 rangeL <= rangeR (ex. nums = [5]、k = 1 會出問題, while loop不會終止)
            if (nums[i] > localPivot) {
                swap(nums[i], nums[rangeL]);
                rangeL++;
                i++; // 換回 i 的是已確認的等值，或這次是自己跟自己交換
            } else if (nums[i] < localPivot) {
                swap(nums[i], nums[rangeR]);
                rangeR--;
            } else {
                i++;
            }
        }
        // 3.不用 final swap(i, pivot), 因為過程已經換了
        // 4.return index of pivot
        if (target < rangeL) {
            return rangeL;
        }
        if (rangeR < target) {
            return rangeR;
        }
        return target; // ⚠️‼️ C++ 的連續比較要用 && 拆開寫 (rangeL <= target && target <= rangeR)
    }
};



// int main() {
//     Solution sol;
//     vector<int> nums = {3, 6, 1, 5, 6, 1, 4, 4};
//     cout << "Input array: {";
//     string comma = "";
//     for (int n : nums) {
//         cout << comma;
//         cout << n;
//         comma = ", ";
//     }
//     cout << "}" << endl;

//     int k; 
    
//     while (true) {
//         cout << "Enter Kth largest: ";
//         cin >> k;
//         if (k >= 1 && k <= (int)nums.size()) {
//             int result = sol.findKthLargest(nums, k);
//             cout << "The " << k << "th largest element is: " << result << endl << endl;
//         } else {
//             cout << "Invalid input. Please enter a value between 1 and " << nums.size() << "." << endl;
//         }
//     }

//     return 0;
// }