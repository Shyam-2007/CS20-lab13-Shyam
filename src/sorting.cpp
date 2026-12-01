#include "project/sorting.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

std::vector<int> SortingAlgorithms::mergeSort(const std::vector<int>& values) {
    std::vector<int> result(values);  // input is const, so sort a copy
    if (result.size() > 1) {
        mergeSortRecursive(result, 0, result.size());
    }
    return result;
}

void SortingAlgorithms::mergeSortRecursive(std::vector<int>& values, std::size_t left, std::size_t right) {
    // Base case: a range of 0 or 1 elements is already sorted.
    if (right - left < 2) {
        return;
    }

    // left + (right - left) / 2 avoids overflow that (left + right) / 2 could hit.
    std::size_t mid = left + (right - left) / 2;

    mergeSortRecursive(values, left, mid);
    mergeSortRecursive(values, mid, right); 
    merge(values, left, mid, right);         
}

void SortingAlgorithms::merge(std::vector<int>& values, std::size_t left, std::size_t mid, std::size_t right) {

    std::vector<int> merged;
    merged.reserve(right - left);

    std::size_t i = left;  // cursor into left half
    std::size_t j = mid;   

    while (i < mid && j < right) {
        if (values[i] <= values[j]) {
            merged.push_back(values[i++]);
        } else {
            merged.push_back(values[j++]);
        }
    }

    // At most one of these loops runs: copy whatever is left over.
    while (i < mid) {
        merged.push_back(values[i++]);
    }
    while (j < right) {
        merged.push_back(values[j++]);
    }

    // Write the merged result back into the original range.
    std::copy(merged.begin(), merged.end(), values.begin() + static_cast<std::ptrdiff_t>(left));
}



std::vector<int> SortingAlgorithms::quickSort(const std::vector<int>& values) {
    std::vector<int> result(values);  // input is const, so sort a copy
    if (result.size() > 1) {
        // Signature uses int indices; assumes size fits in an int, which is
        // fine for any vector a lab will throw at this.
        quickSortRecursive(result, 0, static_cast<int>(result.size()) - 1);
    }
    return result;
}

void SortingAlgorithms::quickSortRecursive(std::vector<int>& values, int low, int high) {

    while (low < high) {
        int split = partition(values, low, high);
        // After Hoare partition: [low, split] <= pivot <= [split + 1, high]

        if (split - low < high - split) {
            quickSortRecursive(values, low, split);  // smaller (left) side
            low = split + 1;                          // loop on right side
        } else {
            quickSortRecursive(values, split + 1, high);  // smaller (right) side
            high = split;                                  // loop on left side
        }
    }
}

int SortingAlgorithms::partition(std::vector<int>& values, int low, int high) {

    const int pivot = values[low + (high - low) / 2];

    int i = low - 1;
    int j = high + 1;

    while (true) {
        // Move i right until it finds an element that belongs on the right.
        do {
            ++i;
        } while (values[i] < pivot);

        // Move j left until it finds an element that belongs on the left.
        do {
            --j;
        } while (values[j] > pivot);

        // Scanners crossed: everything is on the correct side.
        if (i >= j) {
            return j;
        }

        // Both elements are on the wrong side: swap them.
        std::swap(values[i], values[j]);
    }
}


bool SortingAlgorithms::isSorted(const std::vector<int>& values) {
    for (std::size_t i = 1; i < values.size(); ++i) {
        if (values[i - 1] > values[i]) {
            return false;
        }
    }
    return true;
}