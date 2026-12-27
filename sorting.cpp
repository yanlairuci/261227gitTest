// 十种排序算法的 C++17 示例。默认运行文中的数组，也可从命令行传入整数。
// g++ -std=c++17 -O2 sorting.cpp -o sorting
// cl /std:c++17 /EHsc /utf-8 /O2 sorting.cpp

#include <algorithm>
#include <array>
#include <cstddef>
#include <exception>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

using std::size_t;
using std::vector;

// 用 long long 算值域和偏移量，避免两个 int 直接相减时溢出。
static_assert(std::numeric_limits<int>::digits <= 31,
              "This example expects int to be at most 32 bits.");

// 01. 冒泡排序
void bubbleSort(vector<int>& a) {
    for (size_t end = a.size(); end > 1; --end) {
        bool swapped = false;
        for (size_t j = 1; j < end; ++j) {
            if (a[j - 1] > a[j]) {
                std::swap(a[j - 1], a[j]);
                swapped = true;
            }
        }
        if (!swapped) break;  // 整趟没有交换，已经有序
    }
}

// 02. 插入排序
void insertionSort(vector<int>& a) {
    for (size_t i = 1; i < a.size(); ++i) {
        const int key = a[i];
        size_t j = i;
        while (j > 0 && a[j - 1] > key) {
            a[j] = a[j - 1];  // 较大的元素右移一格
            --j;
        }
        a[j] = key;
    }
}

// 03. 快速排序
void quickRange(vector<int>& a, size_t left, size_t right) {
    while (right - left > 1) {
        const int pivot = a[left + (right - left) / 2];
        size_t lt = left, i = left, gt = right;
        // [left, lt) 小于， [lt, i) 等于， [i, gt) 未知， [gt, right) 大于
        while (i < gt) {
            if (a[i] < pivot) {
                std::swap(a[lt], a[i]);
                ++lt;
                ++i;
            } else if (a[i] > pivot) {
                --gt;
                std::swap(a[i], a[gt]);  // 换过来的数还没检查
            } else {
                ++i;
            }
        }
        // 只递归处理较短的一段，较长的一段用外层循环处理。
        if (lt - left < right - gt) {
            quickRange(a, left, lt);
            left = gt;
        } else {
            quickRange(a, gt, right);
            right = lt;
        }
    }
}

void quickSort(vector<int>& a) {
    quickRange(a, 0, a.size());
}

// 04. 选择排序
void selectionSort(vector<int>& a) {
    for (size_t i = 0; i + 1 < a.size(); ++i) {
        size_t minIndex = i;
        for (size_t j = i + 1; j < a.size(); ++j) {
            if (a[j] < a[minIndex]) minIndex = j;
        }
        if (minIndex != i) std::swap(a[i], a[minIndex]);
    }
}

// 05. 计数排序
void countingSort(vector<int>& a) {
    if (a.size() < 2) return;
    const auto [lo, hi] = std::minmax_element(a.begin(), a.end());
    const long long minValue = *lo;
    const long long range = *hi - minValue + 1;
    if (range > 1'000'000) {
        throw std::length_error("counting range exceeds 1000000");
    }

    vector<size_t> endPos(static_cast<size_t>(range), 0);
    for (int x : a) ++endPos[static_cast<size_t>(x - minValue)];
    for (size_t i = 1; i < endPos.size(); ++i) {
        endPos[i] += endPos[i - 1];  // 该值及更小值的总个数
    }

    vector<int> out(a.size());
    for (size_t i = a.size(); i > 0; --i) {
        const int x = a[i - 1];
        const size_t key = static_cast<size_t>(x - minValue);
        out[--endPos[key]] = x;  // 从该值可用位置的最右端开始填
    }
    a.swap(out);
}

// 06. 希尔排序
void shellSort(vector<int>& a) {
    for (size_t gap = a.size() / 2; gap > 0; gap /= 2) {
        for (size_t i = gap; i < a.size(); ++i) {
            const int key = a[i];
            size_t j = i;
            while (j >= gap && a[j - gap] > key) {
                a[j] = a[j - gap];
                j -= gap;
            }
            a[j] = key;
        }
    }
}

// 07. 归并排序
void mergeRange(vector<int>& a, vector<int>& buf, size_t left, size_t right) {
    if (right - left < 2) return;
    const size_t mid = left + (right - left) / 2;
    mergeRange(a, buf, left, mid);
    mergeRange(a, buf, mid, right);

    size_t i = left, j = mid, k = left;
    while (i < mid && j < right) {
        if (a[i] <= a[j]) {  // 相等时先取左边
            buf[k++] = a[i++];
        } else {
            buf[k++] = a[j++];
        }
    }
    while (i < mid) buf[k++] = a[i++];
    while (j < right) buf[k++] = a[j++];
    for (size_t p = left; p < right; ++p) a[p] = buf[p];
}

void mergeSort(vector<int>& a) {
    vector<int> buf(a.size());  // 整个排序过程共用一块缓冲区
    mergeRange(a, buf, 0, a.size());
}

// 08. 基数排序
void radixSort(vector<int>& a) {
    if (a.size() < 2) return;
    const auto [lo, hi] = std::minmax_element(a.begin(), a.end());
    const long long offset = *lo < 0 ? -static_cast<long long>(*lo) : 0;
    const long long maxKey = *hi + offset;
    vector<int> out(a.size());

    for (long long place = 1; place <= maxKey; place *= 10) {
        auto digit = [place, offset](int x) {
            return static_cast<size_t>((x + offset) / place % 10);
        };
        std::array<size_t, 10> endPos{};  // 每一位都要重新清零
        for (int x : a) ++endPos[digit(x)];
        for (size_t i = 1; i < endPos.size(); ++i) {
            endPos[i] += endPos[i - 1];
        }
        for (size_t i = a.size(); i > 0; --i) {
            const int x = a[i - 1];
            out[--endPos[digit(x)]] = x;  // 按当前位排，保存原数
        }
        a.swap(out);
    }
}

// 09. 桶排序
void bucketSort(vector<int>& a) {
    if (a.size() < 2) return;
    const auto [lo, hi] = std::minmax_element(a.begin(), a.end());
    const long long minValue = *lo;
    const long long range = *hi - minValue + 1;
    const long long b = static_cast<long long>(a.size());
    const long long width = (range - 1) / b + 1;  // 向上取整
    vector<vector<int>> buckets(a.size());

    for (int x : a) {
        const size_t id = static_cast<size_t>((x - minValue) / width);
        buckets[id].push_back(x);
    }
    size_t next = 0;
    for (auto& bucket : buckets) {
        insertionSort(bucket);  // 复用第 2 节的稳定插入排序
        for (int x : bucket) a[next++] = x;
    }
}

// 10. 堆排序
void siftDown(vector<int>& a, size_t root, size_t len) {
    while (root < len / 2) {  // 有左孩子才需要继续
        size_t child = 2 * root + 1;
        if (child + 1 < len && a[child + 1] > a[child]) {
            ++child;  // 选择较大的孩子
        }
        if (a[root] >= a[child]) break;
        std::swap(a[root], a[child]);
        root = child;
    }
}

void heapSort(vector<int>& a) {
    const size_t n = a.size();
    for (size_t i = n / 2; i > 0; --i) {
        siftDown(a, i - 1, n);  // 从最后一个非叶节点开始建堆
    }
    for (size_t end = n; end > 1; --end) {
        std::swap(a[0], a[end - 1]);
        siftDown(a, 0, end - 1);  // 已排好的后缀不再参与
    }
}

// 11. 演示程序
int main(int argc, char* argv[]) {
    vector<int> input{4, 2, 3, 4, 1};
    if (argc > 1) {
        input.clear();
        for (int i = 1; i < argc; ++i) {
            try {
                const std::string arg = argv[i];
                size_t used = 0;
                const int x = std::stoi(arg, &used);
                if (used != arg.size()) throw std::invalid_argument("integer");
                input.push_back(x);
            } catch (const std::exception&) {
                std::cerr << "Invalid integer: " << argv[i] << '\n';
                return 2;
            }
        }
    }

    struct Method {
        const char* name;
        void (*run)(vector<int>&);
    };
    const Method methods[] = {
        {"bubbleSort", bubbleSort},       {"insertionSort", insertionSort},
        {"quickSort", quickSort},         {"selectionSort", selectionSort},
        {"countingSort", countingSort},   {"shellSort", shellSort},
        {"mergeSort", mergeSort},         {"radixSort", radixSort},
        {"bucketSort", bucketSort},       {"heapSort", heapSort}
    };

    auto expected = input;
    std::sort(expected.begin(), expected.end());  // 只用来核对答案
    for (const auto& method : methods) {
        auto a = input;  // 每种算法都从同一份原始数据开始
        std::cout << std::left << std::setw(15) << method.name;
        try {
            method.run(a);
        } catch (const std::length_error& e) {
            std::cout << "[SKIP] " << e.what() << '\n';
            continue;
        }
        for (int x : a) std::cout << x << ' ';
        if (a != expected) {
            std::cout << "[FAIL]\n";
            return 1;
        }
        std::cout << "[OK]\n";
    }
    return 0;
}
