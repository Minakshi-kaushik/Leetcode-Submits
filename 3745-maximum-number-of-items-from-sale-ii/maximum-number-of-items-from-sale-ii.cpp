
class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        // Step 1: Frequency of each factor
        vector<int> freq(n + 1, 0);

        int minPrice = INT_MAX;

        for (auto &item : items) {
            freq[item[0]]++;
            minPrice = min(minPrice, item[1]);
        }

        // Step 2: Count eligible free items for each factor
        vector<int> cnt(n + 1, 0);

        for (int i = 1; i <= n; i++) {
            for (int j = i; j <= n; j += i) {
                cnt[i] += freq[j];
            }
            cnt[i]--;
        }

        // Step 3: Create groups of price and bonus capacity
        vector<pair<int, int>> v;

        for (auto &item : items) {
            int factor = item[0];
            int price = item[1];

            v.push_back({price, cnt[factor]});
        }

        // Step 4: Sort by price
        sort(v.begin(), v.end());

        long long remaining = budget;
        long long ans = 0;

        // Step 5: Buy bonus copies first
        for (auto &[price, count] : v) {

            if (price >= 2LL * minPrice)
                break;

            long long take = min(
                (long long)count,
                remaining / price
            );

            ans += 2LL * take;
            remaining -= take * price;
        }

        // Step 6: Buy normal copies
        ans += remaining / minPrice;

        return (int)ans;
    }
};
