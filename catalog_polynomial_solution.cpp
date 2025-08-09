#include <bits/stdc++.h>
#include "json.hpp" // Download from https://github.com/nlohmann/json

using namespace std;
using json = nlohmann::json;

long long decodeValue(const string &valueStr, int base) {
    return stoll(valueStr, nullptr, base);
}

vector<long double> gaussianSolve(vector<vector<long double>> A, vector<long double> B) {
    int n = A.size();
    for (int i = 0; i < n; i++) {
        // Pivot
        int pivot = i;
        for (int r = i + 1; r < n; r++) {
            if (fabsl(A[r][i]) > fabsl(A[pivot][i])) {
                pivot = r;
            }
        }
        if (pivot != i) {
            swap(A[i], A[pivot]);
            swap(B[i], B[pivot]);
        }
        // Normalize pivot row
        long double piv = A[i][i];
        for (int c = i; c < n; c++) A[i][c] /= piv;
        B[i] /= piv;
        // Eliminate below
        for (int r = i + 1; r < n; r++) {
            long double factor = A[r][i];
            for (int c = i; c < n; c++) A[r][c] -= factor * A[i][c];
            B[r] -= factor * B[i];
        }
    }
    // Back substitution
    vector<long double> x(n);
    for (int i = n - 1; i >= 0; i--) {
        long double val = B[i];
        for (int c = i + 1; c < n; c++) val -= A[i][c] * x[c];
        x[i] = val;
    }
    return x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Read JSON file
    ifstream fin("input.json");
    if (!fin) {
        cerr << "Error: input.json not found\n";
        return 1;
    }
    json data;
    fin >> data;

    int k = data["keys"]["k"];
    vector<pair<long long, long long>> points;

    // Extract and decode points
    for (auto &[key, val] : data.items()) {
        if (key == "keys") continue;
        long long x = stoll(key);
        int base = stoi(val["base"].get<string>());
        string valueStr = val["value"].get<string>();
        long long y = decodeValue(valueStr, base);
        points.push_back({x, y});
    }

    // Sort by x
    sort(points.begin(), points.end());

    // Take first k points
    vector<vector<long double>> A;
    vector<long double> B;
    for (int i = 0; i < k; i++) {
        long double x = points[i].first;
        long double y = points[i].second;
        A.push_back({x * x, x, 1.0});
        B.push_back(y);
    }

    // Solve for a, b, c
    vector<long double> sol = gaussianSolve(A, B);

    // Output c
    cout << fixed << setprecision(0) << sol[2] << "\n";

    return 0;
}
