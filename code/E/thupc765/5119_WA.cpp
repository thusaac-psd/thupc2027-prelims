#include <iostream>
#include <string.h>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <algorithm>
#include <math.h>
using namespace std;
int n,m,ret;
string s;
vector<pair<int,int>> e;
void getm(int l,int r)
{
    if(r-l<=1) return;
    m++;
    int mid=(l+r)>>1;
    int lmid=((l+mid)>>1)+1;
    int rmid=(mid+r)>>1;
    e.emplace_back(lmid,rmid);
    getm(l,mid);
    getm(mid+1,r);
}
signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>n;
    m=1;
    e.emplace_back(1,(n+1)>>1);
    getm(1,n);
    cout<<m<<endl;
    for(auto i:e) cout<<i.first<<" "<<i.second<<'\n';
    cout.flush();
    cin>>s;
    int ll=1,rr=n;
    for(int i=0;i<m;i++)
    {
        auto it=e[i];
        if(ll>it.second||rr<it.first) continue;
        if(it.first>=ll)
        {
            if(s[i]=='0') rr=it.first-1;
            else ll=it.first;
        }
        else
        {
            if(s[i]=='0') ll=it.second+1;
            else rr=it.second;
        }
    }
    cout<<ll<<endl;
    return 0;
}