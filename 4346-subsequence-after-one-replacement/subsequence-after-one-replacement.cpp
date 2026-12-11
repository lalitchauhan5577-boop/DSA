
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size();
        int m = t.size();

        if (n > m) return false;

        // prefix[i] = earliest position in t
        // after matching s[0...i-1]
        vector<int> prefix(n + 1, -1);

        int j = 0;

        for (int i = 0; i < n; i++) {
            while (j < m && t[j] != s[i]) {
                j++;
            }

            if (j == m) break;

            prefix[i + 1] = j;
            j++;
        }

        // suffix[i] = latest position in t
        // matching s[i...n-1]
        vector<int> suffix(n + 1, m);

        j = m - 1;

        for (int i = n - 1; i >= 0; i--) {
            while (j >= 0 && t[j] != s[i]) {
                j--;
            }

            if (j < 0) break;

            suffix[i] = j;
            j--;
        }

        // Try replacing each character
        for (int i = 0; i < n; i++) {
            if (prefix[i] == -1 && i > 0)
                break;

            if (suffix[i + 1] == m && i < n - 1)
                continue;

            int left = (i == 0) ? -1 : prefix[i];
            int right = (i == n - 1) ? m : suffix[i + 1];

            if (right - left >= 2)
                return true;
        }

        // Check if already a subsequence
        return prefix[n] != -1;
    }
};
