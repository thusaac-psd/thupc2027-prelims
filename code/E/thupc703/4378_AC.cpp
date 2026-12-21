#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
using pii = pair<int,int>;
void solve(){
    int n;
    cin>>n;
    int ans = (n + 1) / 2;
    int len = ans;
    vector<pii> a;
    for(int i=1;i<=ans;++i){
        a.push_back({i,i + len-1});
    }
    cout<<a.size()<<'\n';
    for(auto [u,v]:a)cout<<u<<" "<<v<<"\n";
    cout.flush();
    string s;
    cin>>s;
    vector<int> c(n + 4);
    for(int i=0;i<s.size();++i){
        auto [l,r] = a[i];
        if(s[i] == '1'){
            c[l]++,c[r+1]--;
        }else{
            c[0]++,c[l]--;
            c[r+1]++,c.back()--;
        }
    }
    for(int i=1;i<=n;++i){
        c[i] += c[i-1];
        if(c[i] == ans){
            cout<<i<<endl;
        }
    }
    // [1,]
    
}
int main(){
    cin.tie(0)->sync_with_stdio(0);
    // int t;cin>>t;while(t--)
    solve();
    // cout<<'\n';
}