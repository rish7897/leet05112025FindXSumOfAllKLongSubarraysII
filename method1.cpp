#include<iostream>
#include<set>
using namespace std;

vector<long long> findXSum(vector<int>& nums, int k, int x) {
    set<pair<long long,int>, greater<pair<long long,int>> > top;
    set<pair<long long,int>, greater<pair<long long,int>> > bottom;
    unordered_map<long long,int> numsFreq;
    vector<long long> ans;
    long long sum = 0;
    for(int i = 0; i < nums.size(); i++){
        long long freq = numsFreq[nums[i]];
        if(freq > 0){
            if(top.count({freq, nums[i]}) > 0){
                top.erase({freq, nums[i]});
                sum -= freq * nums[i];
            }else{
                bottom.erase({freq, nums[i]});
            }
        }
        freq++;
        numsFreq[nums[i]] = freq;
        top.insert({freq, nums[i]});
        sum += freq * nums[i];
        if(top.size() > x){
            auto it = prev(end(top));
            sum -= it->first * it->second;
            bottom.insert({it->first, it->second});
            top.erase({it->first, it->second});
        }
        if(i >= k){
            long long freq = numsFreq[nums[i - k]];
            if(top.count({freq, nums[i - k]}) > 0){
                top.erase({freq, nums[i - k]});
                sum -= freq * nums[i - k];
            }else{
                bottom.erase({freq, nums[i - k]});
            }
            freq--;
            numsFreq[nums[i - k]] = freq;
            if(freq > 0){
                bottom.insert({freq, nums[i - k]});
            }
            if(top.size() < x){
                auto it = bottom.begin();
                if(it != end(bottom)){
                    top.insert({it->first, it->second});
                    sum += it->first * it->second;
                    bottom.erase({it->first, it->second});
                }
            }
            
        }
        if( i >= k - 1){
            ans.push_back(sum);
        }
    }
    return ans;
}