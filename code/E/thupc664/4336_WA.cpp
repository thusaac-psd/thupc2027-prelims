#include<bits/stdc++.h>
using namespace std;
vector<pair<int,int>> ans;
string s;
void solve(int l,int r){
    if (r-l+1<=2) return;
    int mid=(l+r)/2;
    int md1=(l+mid)/2,md2=(mid+1+r)/2;
    ans.push_back({md1+1,md2});
    solve(l,mid);
    solve(mid+1,r);
}
int query(int l,int r){
    if (l==r) return l;
    int mid=(l+r)/2;
    for (int i=0;i<ans.size();i++){
        auto t=ans[i];
        if (t.first==mid+1){
            if (s[i]=='0') return query(l,mid);
            else return query(mid+1,r);
        }
        else if (t.second==mid){
            if (s[i]=='0') return query(mid+1,r);
            else return query(l,mid);
        }
    }
}
int main(){
    int n;
    cin>>n;
    ans.push_back({1,(n+1)/2});
    solve(1,n);
    cout<<ans.size()<<endl;
    for (auto t:ans) cout<<t.first<<' '<<t.second<<endl;
    cin>>s;
    cout<<query(1,n)<<endl;
}
