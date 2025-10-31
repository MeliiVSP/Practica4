#include <bits/stdc++.h>
using namespace std;
using namespace std::chrono;

long long mergeAndCount(vector<int>& arr, int l, int m, int r) {
    vector<int> left(arr.begin() + l, arr.begin() + m + 1);
    vector<int> right(arr.begin() + m + 1, arr.begin() + r + 1);
    int i = 0, j = 0, k = l;
    long long invCount = 0;

    while (i < left.size() && j < right.size()) {
        if (left[i] <= right[j]) arr[k++] = left[i++];
        else {
            arr[k++] = right[j++];
            invCount += (left.size() - i);
        }
    }

    while (i < left.size()) arr[k++] = left[i++];
    while (j < right.size()) arr[k++] = right[j++];
    return invCount;
}

long long mergeSortCount(vector<int>& arr, int l, int r) {
    long long count = 0;
    if (l < r) {
        int m = (l + r) / 2;
        count += mergeSortCount(arr, l, m);
        count += mergeSortCount(arr, m + 1, r);
        count += mergeAndCount(arr, l, m, r);
    }
    return count;
}

int main() {
    srand(time(0));
    vector<int> sizes = {100, 1000, 10000};
    cout << fixed << setprecision(6);

    for (int n : sizes) {
        vector<int> arr(n);
        for (int& x : arr) x = rand() % 100000;

        auto start = high_resolution_clock::now();
        long long invCount = mergeSortCount(arr, 0, n - 1);
        auto end = high_resolution_clock::now();

        duration<double, milli> tiempo = end - start;

        cout << "n = " << n
             << " → Inversiones = " << invCount
             << " | Tiempo: " << tiempo.count() << " ms" << endl;
    }

    return 0;
}
