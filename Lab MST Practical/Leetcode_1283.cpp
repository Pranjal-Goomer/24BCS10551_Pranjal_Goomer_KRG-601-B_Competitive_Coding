// class Solution {
// public:
// bool check(int mid,vector<int> &nums, int threshold ) {
//         int sum = 0;
//         for(int i = 0; i < nums.size(); i++) {
//             sum += nums[i]/mid;
//             if(nums[i]%mid !=0) {
//                 sum += 1;
//             }
//         }
//         if(sum <= threshold) {
//             return true;
//         }
//         return false;
//     }
//     int smallestDivisor(vector<int>& nums, int threshold) {
//         int n = nums.size();
//         int low = 1;
//         int high = *max_element(nums.begin(),nums.end());
//         int ans;
//         while(low <= high) {
//             int mid = low + (high-low)/2;
//             if(check(mid,nums,threshold)) {
//                 ans = mid;
//                 high = mid-1;
//             } else {
//                 low = mid+1;
//             }
//         }
//         return ans;
//     }
// };