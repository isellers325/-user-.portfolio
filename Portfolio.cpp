#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

// Function to compute minimal mismatch for one row using DP
int rowMismatch(const vector<int>& rowX, const vector<int>& rowY) {
    int n = rowX.size();
    int m = rowY.size();

    // Distance matrix D of size (n+1) x (m+1)
    vector<vector<int>> D(n + 1, vector<int>(m + 1, 0));

    // Initialize base cases
    for (int j = 0; j <= n; j++) D[j][0] = j;
    for (int k = 0; k <= m; k++) D[0][k] = k;

    // Fill matrix using recurrence relation
    for (int j = 1; j <= n; j++) {
        for (int k = 1; k <= m; k++) {
            int cost = (rowX[j - 1] == rowY[k - 1]) ? 0 : 1;
            D[j][k] = min({
                D[j - 1][k - 1] + cost, // substitution/match
                D[j - 1][k] + 1,        // deletion
                D[j][k - 1] + 1         // insertion
                });
        }
    }

    return D[n][m]; // minimal mismatch for this row
}

// Compare two images row by row
string compareImages(const vector<vector<int>>& X,
    const vector<vector<int>>& Y,
    int thresh) {
    if (X.size() != Y.size()) {
        return "Error: Images must have the same number of rows.";
    }

    int totalDifference = 0;
    for (size_t i = 0; i < X.size(); i++) {
        totalDifference += rowMismatch(X[i], Y[i]);
    }

    if (totalDifference > thresh) {
        return "The images are different";
    }
    else {
        return "The images are similar";
    }
}

int main() {
    // Example usage:
    // Two images with 2 rows each
    vector<vector<int>> X = {
        {0,0,1,1,0},   // row 1 of image X
        {1,1,0,0,1}    // row 2 of image X
    };

    vector<vector<int>> Y = {
        {0,0,1,1,0},   // row 1 of image Y
        {0,1,0,0,1}    // row 2 of image Y
    };

    int thresh = 2; // threshold for similarity

    cout << compareImages(X, Y, thresh) << endl;

    return 0;
}