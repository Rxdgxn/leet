#include "../include.h"

class Solution {
public:
    vector<int> baseUnitConversions(vector<vector<int>>& conversions) {
        const int n = conversions.size() + 1;
        const int MOD = 1e9 + 7;

        vector<int> unitsFromBase(n, -1);
        queue<int> q;
        vector<vector<pair<int, int>>> tree(n);

        for (auto& conv : conversions) {
            tree[conv[0]].push_back({conv[1], conv[2]});
        }

        unitsFromBase[0] = 1;
        q.push(0);

        while (!q.empty()) {
            int c = q.front();
            q.pop();

            for (auto [unit, factor] : tree[c]) {
                unitsFromBase[unit] = ((long long)(unitsFromBase[c]) * factor) % MOD;
                q.push(unit);
            }
        }

        return unitsFromBase;
    }
};