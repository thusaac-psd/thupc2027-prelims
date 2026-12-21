#include<iostream>
#include<vector>
#include<utility>
#include<string>
#define endl '\n'
using namespace std;
using pii=pair<int,int>;
int n;
vector<pii> v;
string s;
int f[100005],a[100005];
int main(){
    cin>>n;
    for(int i=1;i+n/2<=n;i++) v.push_back({i,i+n/2-1});
    cout<<v.size()<<endl;
    for(pii u:v) cout<<u.first<<' '<<u.second<<endl;
    cout<<flush;
    cin>>s;
    for(int i=0;i<s.length();i++)
        if(s[i]=='1') f[v[i].first]--,f[1]++,f[n+1]--,f[v[i].second+1]++;
        else f[v[i].second+1]--,f[v[i].first]++;
    int ans=-1;
    for(int i=1;i<=n;i++) a[i]=a[i-1]+f[i],ans=(a[i]?ans:i);
    cout<<ans<<endl<<flush;
    return 0;
}