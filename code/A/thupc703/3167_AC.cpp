#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
void solve(){
    vector<int> a(30);
    string b,c;
    cin>>b>>c;
    b = b + c;
    // cout<<b<<"\n";
    for(auto&u:b)a[u-'a']^=1;
    if((*max_element(a.begin(),a.end())) == 0){
        cout<<"1";
    }else{
        cout<<"0";
    }
}
int main(){
    cin.tie(0)->sync_with_stdio(0);
    int t;cin>>t;while(t--)
    solve();
    cout<<'\n';
}