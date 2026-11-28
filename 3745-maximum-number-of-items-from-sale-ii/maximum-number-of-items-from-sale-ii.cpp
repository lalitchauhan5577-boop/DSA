
class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        vector<int> freq(n + 1, 0);

        int minPrice = INT_MAX;

        for (auto &it : items) {
            freq[it[0]]++;
            minPrice = min(minPrice, it[1]);
        }

        // Count items having factors divisible by each factor
        vector<int> cnt(n + 1, 0);

        for (int i = 1; i <= n; i++) {
            for (int j = i; j <= n; j += i) {
                cnt[i] += freq[j];
            }
        }

        // Store profitable purchases: {price, free item count}
        vector<pair<int, int>> offers;

        for (auto &it : items) {
            int factor = it[0];
            int price = it[1];

            int gain = cnt[factor] - 1;

            if (gain > 0 && 1LL * price <= 2LL * minPrice) {
                offers.push_back({price, gain});
            }
        }

        // Cheapest offers first
        sort(offers.begin(), offers.end());

        long long ans = 0;
        long long remaining = budget;

        // First buy items that provide free items
        for (auto &[price, gain] : offers) {
            long long take = min(
                (long long)gain,
                remaining / price
            );

            ans += 2 * take;
            remaining -= take * price;
        }

        // Spend remaining budget on cheapest items
        ans += remaining / minPrice;

        return (int)ans;
    }
};
