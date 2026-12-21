

class Solution {
public:
    int n, m;
    string s1, s2;

    unordered_set<string> vis;

    bool dfs(int i, int j, int diff) {
        if (i == n && j == m)
            return diff == 0;

        string key = to_string(i) + "," +
                     to_string(j) + "," +
                     to_string(diff);

        if (vis.count(key))
            return false;

        vis.insert(key);

        // Parse numbers from s1
        if (i < n && isdigit(s1[i])) {
            int num = 0;

            for (int k = i; k < n && k < i + 3 &&
                 isdigit(s1[k]); k++) {

                num = num * 10 + (s1[k] - '0');

                if (dfs(k + 1, j, diff + num))
                    return true;
            }
        }

        // Parse numbers from s2
        if (j < m && isdigit(s2[j])) {
            int num = 0;

            for (int k = j; k < m && k < j + 3 &&
                 isdigit(s2[k]); k++) {

                num = num * 10 + (s2[k] - '0');

                if (dfs(i, k + 1, diff - num))
                    return true;
            }
        }

        // Match or consume characters
        if (diff == 0) {
            if (i < n && j < m &&
                !isdigit(s1[i]) &&
                !isdigit(s2[j]) &&
                s1[i] == s2[j]) {

                if (dfs(i + 1, j + 1, 0))
                    return true;
            }
        }
        else if (diff > 0) {
            if (j < m && !isdigit(s2[j])) {
                if (dfs(i, j + 1, diff - 1))
                    return true;
            }
        }
        else {
            if (i < n && !isdigit(s1[i])) {
                if (dfs(i + 1, j, diff + 1))
                    return true;
            }
        }

        return false;
    }

    bool possiblyEquals(string str1, string str2) {
        s1 = str1;
        s2 = str2;

        n = s1.size();
        m = s2.size();

        vis.clear();

        return dfs(0, 0, 0);
    }
};
