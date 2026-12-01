/**
 * Definition of Interval:
 * class Interval {
 * public:
 *     int start, end;
 *     Interval(int start, int end) {
 *         this->start = start;
 *         this->end = end;
 *     }
 * }
 */

class Solution {
public:
    int minMeetingRooms(vector<Interval>& intervals) {
        vector<int> start;
        vector<int> end;
        for (auto& it : intervals) {
            start.push_back(it.start);
            end.push_back(it.end);
        }
        sort(start.begin(), start.end());
        sort(end.begin(), end.end());

        int cnt = 0;
        int res = 0;
        int i = 0, j = 0;
        int n = intervals.size();
        while (i < n) {
            if (start[i] < end[j]) {
                cnt++;               // need a room
                res = max(res, cnt);
                i++;
            } else {
                cnt--;               // room freed
                j++;
            }
        }
        return res;
    }
};