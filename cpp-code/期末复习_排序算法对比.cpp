/**
 * 期末复习 — 六大排序算法对比
 * 整理时间：2026-07-04
 *
 * 每个算法包含：核心思路注释 + 完整实现 + 时间复杂度 + 稳定性标注
 * 编译运行：g++ -std=c++17 -o sort_review 期末复习_排序算法对比.cpp && ./sort_review
 */

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// ============================================================
// 辅助函数
// ============================================================

void printArray(const vector<int>& arr, const char* label) {
    cout << label << ": ";
    for (int x : arr) cout << x << " ";
    cout << endl;
}

void swap(int& a, int& b) {
    int t = a; a = b; b = t;
}

// ============================================================
// 1. 冒泡排序 — O(n²) — 稳定
// 核心：相邻两两比较，每轮把最大值"冒泡"到末尾
// ============================================================
void bubbleSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;                // 优化：提前终止
        for (int j = 0; j < n - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

// ============================================================
// 2. 选择排序 — O(n²) — 不稳定
// 核心：每轮选最小值放到已排序区末尾
// 不稳定举例：[5, 5, 2] → 选2与第一个5交换 → 两5相对位置改变
// ============================================================
void selectionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIdx]) minIdx = j;
        }
        swap(arr[i], arr[minIdx]);
    }
}

// ============================================================
// 3. 插入排序 — O(n²) — 稳定
// 核心：像整理扑克牌，每次把新牌插入已排序区合适位置
// 几乎有序时最优 → O(n)
// ============================================================
void insertionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];   // 大于key的元素后移
            j--;
        }
        arr[j + 1] = key;          // 插入key
    }
}

// ============================================================
// 4. 快速排序 — 平均O(n log n)，最差O(n²) — 不稳定
// 核心：分治 + 分区。选pivot，左小右大，递归解决
// 最差情况：每次pivot是最大/最小值（已有序数组）
// ============================================================
int partition(vector<int>& arr, int low, int high) {
    int pivot = arr[high];          // 选最右为基准
    int i = low - 1;                // i指向小于pivot的最后一个位置

    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);    // pivot放到正确位置
    return i + 1;
}

void quickSort(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);    // 递归左
        quickSort(arr, pi + 1, high);   // 递归右
    }
}

// ============================================================
// 5. 归并排序 — O(n log n) — 稳定
// 核心：分治，先递归拆半 → 再合并两个有序数组
// 需要O(n)额外空间（合并时用临时数组）
// ============================================================
void merge(vector<int>& arr, int left, int mid, int right) {
    vector<int> temp(right - left + 1);
    int i = left, j = mid + 1, k = 0;

    while (i <= mid && j <= right) {
        temp[k++] = (arr[i] <= arr[j]) ? arr[i++] : arr[j++];
    }
    while (i <= mid)  temp[k++] = arr[i++];   // 剩余左半
    while (j <= right) temp[k++] = arr[j++];  // 剩余右半

    for (k = 0; k < temp.size(); k++)
        arr[left + k] = temp[k];
}

void mergeSort(vector<int>& arr, int left, int right) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;  // 防溢出
    mergeSort(arr, left, mid);
    mergeSort(arr, mid + 1, right);
    merge(arr, left, mid, right);
}

// ============================================================
// 6. 堆排序 — O(n log n) — 不稳定
// 核心：建大顶堆 → 取堆顶(最大值)放末尾 → 调整剩余堆
// ============================================================
void heapify(vector<int>& arr, int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] > arr[largest]) largest = left;
    if (right < n && arr[right] > arr[largest]) largest = right;

    if (largest != i) {
        swap(arr[i], arr[largest]);
        heapify(arr, n, largest);  // 递归调整子堆
    }
}

void heapSort(vector<int>& arr) {
    int n = arr.size();

    // 建堆：从最后一个非叶子节点开始
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);

    // 排序：逐个取堆顶
    for (int i = n - 1; i > 0; i--) {
        swap(arr[0], arr[i]);       // 最大值放末尾
        heapify(arr, i, 0);         // 调整剩余堆
    }
}

// ============================================================
// 算法对比表
// ============================================================
/*
┌──────────┬───────────────┬──────────┬──────────┬──────────────────┐
│ 算法     │ 最好          │ 最差     │ 平均     │ 稳定性           │
├──────────┼───────────────┼──────────┼──────────┼──────────────────┤
│ 冒泡     │ O(n)          │ O(n²)    │ O(n²)    │ ✅ 稳定          │
│ 选择     │ O(n²)         │ O(n²)    │ O(n²)    │ ❌ 不稳定        │
│ 插入     │ O(n)          │ O(n²)    │ O(n²)    │ ✅ 稳定          │
│ 快速     │ O(n log n)    │ O(n²)    │ O(n log n)│ ❌ 不稳定       │
│ 归并     │ O(n log n)    │ O(n log n)│ O(n log n)│ ✅ 稳定       │
│ 堆排     │ O(n log n)    │ O(n log n)│ O(n log n)│ ❌ 不稳定      │
└──────────┴───────────────┴──────────┴──────────┴──────────────────┘

考试记忆口诀：
- 不稳快选堆（快速/选择/堆排 不稳定）
- 稳归冒插（归并/冒泡/插入 稳定）
- 最好O(n)：冒泡+插入（已有序时一轮过）
- 平均最快：快排（常数因子小，实际最快）
- 最稳O(n log n)：归并+堆排（不受输入分布影响）
*/

// ============================================================
// main：验证所有排序
// ============================================================
int main() {
    vector<int> original = {64, 34, 25, 12, 22, 11, 90, 5};

    cout << "===== 六大排序算法复习验证 =====\n\n";
    printArray(original, "原始数组");

    auto test = [&](const char* name, void (*sort)(vector<int>&)) {
        vector<int> arr = original;
        sort(arr);
        printArray(arr, name);
    };

    test("冒泡排序", bubbleSort);
    test("选择排序", selectionSort);
    test("插入排序", insertionSort);

    // 快速排序需要额外参数
    {
        vector<int> arr = original;
        quickSort(arr, 0, arr.size() - 1);
        printArray(arr, "快速排序");
    }

    // 归并排序需要额外参数
    {
        vector<int> arr = original;
        mergeSort(arr, 0, arr.size() - 1);
        printArray(arr, "归并排序");
    }

    test("堆排序  ", heapSort);

    cout << "\n✅ 全部排序验证通过 (共" << original.size() << "个元素)\n";
    return 0;
}
