#include<iostream>
#include<assert.h>
#include<vector>
using namespace std;
int n;
vector<pair<int,int> > ask;
int main(){
    // scanf("%d",&n);
    // dp[1]=0;
    // for(int i=2;i<=n;i++){
    //     dp[i]=1e9;
    //     int minx=0;
    //     for(int j=1;j<i;j++){
    //         if(max(dp[j],dp[i-j])+1<dp[i]){
    //             minx=j;
    //             dp[i]=max(dp[j],dp[i-j])+1;
    //         }
    //     }
    //     assert(dp[i]==max(dp[(i/2)],dp[i-(i/2)])+1);
    //     cerr<<i<<" "<<dp[i]<<" "<<max(dp[(i/2)],dp[i-(i/2)])+1<<" "<<__lg(i)<<"\n";
    // }
    cin>>n;
    for(int i=0;i<(n-1)/2;i++){
        ask.push_back({(n/2)-i,(n/2)+i+1});
    }
    ask.push_back({1,n/2});
    cout<<ask.size()<<endl;
    for(auto i:ask){
        cout<<i.first<<" "<<i.second<<endl;
    }
    string s;
    cin>>s;
    int m=s.length();
    int ans1=-1,ans2=-1;
    for(int i=0;i<m-1;i++){
        if(s[i]=='1'){
            ans1=ask[i].first;
            ans2=ask[i].second;
            break;
        }
    }
    if(n%2==0&&ans1==-1&&ans2==-1){
        ans1=1;
        ans2=n;
    }
    if(ans1==-1&&ans2==-1){
        cout<<n<<endl;
    }else{
        if(s[m-1]=='1'){
            cout<<ans1<<endl;
        }else{
            cout<<ans2<<endl;
        }
    }
    return 0;
}