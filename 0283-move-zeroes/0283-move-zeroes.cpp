class Solution {
public:
    void moveZeroes(vector<int>& nums) {
        int slow = 0;
        int fast = 1;
        while (fast < nums.size()) {
            if(nums[slow]==0 && nums[fast]==0){
                fast++;
            }

            else if(nums[slow]!=0 && nums[fast]==0){
                slow++;
            }

            else if(nums[slow]==0 && nums[fast]!=0){
                int temp=nums[slow];
                nums[slow]=nums[fast];
                nums[fast]=temp;
                slow++;
                fast++;
            }

            else{
                slow++;
                fast++;
            }
        }

    }
};