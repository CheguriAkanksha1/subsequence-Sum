#include <bits/stdc++.h>
using namespace std;

void generatesums(vector<int>& a,vector<long long>& sums){
    int n = a.size();
    int total = 1<<n;
    sums.reserve(total);
    for(int i=0;i<total;i++){
        long long sum = 0;
        for(int j=0;j<n;j++){
            if(i & (1<<j)) sum += a[j];
        }
        sums.push_back(sum);
    }
}

int main() {
    int t;
    cin>>t;
    while(t--){
        int n;
        long long a,b;
        cin>>n>>a>>b;

        vector<int> arr(n);
        for(int i=0;i<n;i++) cin>>arr[i];
        
        ///split array into halves
        vector<int> left(arr.begin(),arr.begin()+n/2);
        vector<int> right(arr.begin()+n/2,arr.end());

        //now generate sums of the two halves
        vector<long long> leftsums,rightsums;
        generatesums(left,leftsums);
        generatesums(right,rightsums);

        //sort rightsums 
        sort(rightsums.begin(),rightsums.end());
        long long count=0;

        for(long long sumleft : leftsums){
            long long low = a - sumleft;
            long long high = b - sumleft;

            auto lower = lower_bound(rightsums.begin(),rightsums.end(),low);
            auto upper = upper_bound(rightsums.begin(),rightsums.end(),high);

            count += (upper-lower);
        }
        cout<<count<<endl;

    }
    return 0;
}
