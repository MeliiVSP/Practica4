#include <bits/stdc++.h>
using namespace std;

struct Punto { double x, y; };

double distancia(Punto a, Punto b) {
    return sqrt((a.x - b.x)(a.x - b.x) + (a.y - b.y)(a.y - b.y));
}

double minimoDist(vector<Punto>& p, int l, int r) {
    if (r - l <= 3) {
        double d = 1e9;
        for (int i = l; i < r; i++)
            for (int j = i + 1; j <= r; j++)
                d = min(d, distancia(p[i], p[j]));
        return d;
    }
    int m = (l + r) / 2;
    double d = min(minimoDist(p, l, m), minimoDist(p, m + 1, r));

    vector<Punto> franja;
    double midx = p[m].x;
    for (int i = l; i <= r; i++)
        if (fabs(p[i].x - midx) < d) franja.push_back(p[i]);

    sort(franja.begin(), franja.end(), [](Punto a, Punto b){ return a.y < b.y; });
    for (int i = 0; i < franja.size(); i++)
        for (int j = i + 1; j < franja.size() && (franja[j].y - franja[i].y) < d; j++)
            d = min(d, distancia(franja[i], franja[j]));

    return d;
}

int main() {
    srand(time(0));
    vector<int> sizes = {10, 100, 1000, 10000};
    for (int n : sizes) {
        vector<Punto> p(n);
        for (auto& pt : p) { pt.x = rand() % 10000; pt.y = rand() % 10000; }
        sort(p.begin(), p.end(), [](Punto a, Punto b){ return a.x < b.x; });
        cout << "n=" << n << " → distancia mínima = " << minimoDist(p, 0, n - 1) << endl;
    }
}
