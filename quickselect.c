#include <bits/stdc++.h>
using namespace std;
using namespace std::chrono;

int quickSelect(vector<int>& arr, int k) {
    int l = 0, r = arr.size() - 1;
    while (l <= r) {
        int pivot = arr[r];
        int i = l;
        for (int j = l; j < r; j++)
            if (arr[j] <= pivot) swap(arr[i++], arr[j]);
        swap(arr[i], arr[r]);

        if (i == k - 1) return arr[i];
        else if (i > k - 1) r = i - 1;
        else l = i + 1;
    }
    return -1;
}

int main() {
    srand(time(0));
    vector<int> sizes = {100, 1000, 10000};

    cout << fixed << setprecision(6); // formato de salida con 6 decimales

    for (int n : sizes) {
        vector<int> arr(n);
        for (int& x : arr) x = rand() % 100000;
        int k = n / 2;

        auto start = high_resolution_clock::now();
        int result = quickSelect(arr, k);
        auto end = high_resolution_clock::now();

        duration<double, milli> tiempo = end - start;

        cout << "n = " << n
             << " → " << k << "º menor = " << result
             << " | Tiempo: " << tiempo.count() << " ms" << endl;
    }
}
