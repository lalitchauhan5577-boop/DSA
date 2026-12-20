
class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();

        long long ans = 0;

        vector<int> st;

        // Contribution as maximum
        for (int i = 0; i <= n; i++) {
            while (!st.empty() &&
                   (i == n || nums[st.back()] < nums[i])) {

                int mid = st.back();
                st.pop_back();

                int left = st.empty() ? -1 : st.back();
                int right = i;

                long long count =
                    1LL * (mid - left) * (right - mid);

                ans += count * nums[mid];
            }

            st.push_back(i);
        }

        st.clear();

        // Contribution as minimum
        for (int i = 0; i <= n; i++) {
            while (!st.empty() &&
                   (i == n || nums[st.back()] > nums[i])) {

                int mid = st.back();
                st.pop_back();

                int left = st.empty() ? -1 : st.back();
                int right = i;

                long long count =
                    1LL * (mid - left) * (right - mid);

                ans -= count * nums[mid];
            }

            st.push_back(i);
        }

        return ans;
    }
};
