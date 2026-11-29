
class Solution {
public:
    int eraseOverlapIntervals(vector<vector<int>>& intervals) {

        int n = intervals.size();

        // Sort by ending time
        sort(intervals.begin(), intervals.end(),
             [](vector<int>& a, vector<int>& b) {
                 return a[1] < b[1];
             });

        int count = 1;
        int prevEnd = intervals[0][1];

        for (int i = 1; i < n; i++) {

            // Non-overlapping interval
            if (intervals[i][0] >= prevEnd) {

                count++;
                prevEnd = intervals[i][1];
            }

            // Otherwise, skip the current interval
        }

        return n - count;
    }
};
