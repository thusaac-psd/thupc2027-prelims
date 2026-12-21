#include<bits/stdc++.h>
using namespace std;
int n,m;
int ok[100010];
vector<pair<int,int>>e;
char c;
signed main(){
    cin>>n;
    cout<<(n+1)/2<<endl;
    int u=n+(n&1);
    for(int i=2;i<=u/2;i++){
        cout<<i<<" "<<u-i+1<<endl;
        e.push_back({i,u-i+1});
    }
    cout<<1<<" "<<u/2<<endl;
    e.push_back({1,u/2});
    for(auto x:e){
        cin>>c;
        int l=x.first,r=x.second;
        if(c=='0'){
            ok[l]++;
            ok[r+1]--;
        }else{
            ok[1]++;
            ok[n+1]--;
            ok[l]--;
            ok[r+1]++;
        }
    }
    for(int i=1;i<=n;i++){
        ok[i]+=ok[i-1];
        if(ok[i]<=0){
            cout<<i<<endl;
            return 0;
        }
    }
	return 0;
}