
class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();

        vector<int> diff(n + 1, 0);

        // Mark coverage of existing bulbs
        for (int i = 0; i < n; i++) {
            int v = lights[i];

            if (v > 0) {
                int l = max(0, i - v);
                int r = min(n - 1, i + v);

                diff[l]++;
                diff[r + 1]--;
            }
        }

        // Find uncovered positions
        int ans = 0;
        int cover = 0;

        for (int i = 0; i < n; i++) {
            cover += diff[i];

            if (cover == 0) {
                ans++;

                // New bulb covers i, i+1 and i+2
                diff[i + 1]++;
                diff[min(n, i + 3)]--;
            }
        }

        return ans;
    }
};
