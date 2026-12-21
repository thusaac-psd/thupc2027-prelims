#include<bits/stdc++.h>
using namespace std;

const int N=1e5+5;
int n;
string s;
int sum[N];

vector<array<int,3> > ans;
void query(int l,int r) {
    int mid=(l+r)>>1;
    if(l==r) return;
    ans.push_back({l,mid,r});
    query(l,mid);
    query(mid+1,r);
}

signed main() {
    cin>>n;
    query(1,n);
    cout<<ans.size()<<endl;
    for(auto [l,r,w]:ans) cout<<l<<" "<<r<<endl;
    cin>>s;
    for(int i=0;i<s.length();i++) {
        auto [l,mid,r]=ans[i];
        if(s[i]=='1') {
            sum[l]++;
            sum[mid+1]--;
        } else {
            sum[mid+1]++;
            sum[r+1]--;
        }
    }
    for(int i=1;i<=n;i++) sum[i]+=sum[i-1];
    int mx=0;
    for(int i=1;i<=n;i++) 
        if(sum[i]>sum[mx]) mx=i;
    cout<<mx<<endl;

    return 0;
}