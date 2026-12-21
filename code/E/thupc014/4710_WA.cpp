#include <bits/stdc++.h>
using namespace std;
void Ios(){ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);}
#define REP(i,a,b) for(int (i)=(a);(i)<=(b);(i)++)
#define DEP(i,a,b) for(int (i)=(a);(i)>=(b);(i)--)
#define fir first
#define sec second
#define pb push_back
#define pii pair<int,int>
#define all(x) x.begin(),x.end()
#define ll long long
#define int long long
#define umap unordered_map
const int maxn=5e5+10;
signed main()
{
    int n;
    cin>>n;
    if(n==2)
    {
        cout<<"2\n1 1\n2 2\n";fflush(stdout);
        string s;
        cin>>s;
        cout<<(s[0]=='1'?1:2)<<"\n";
        fflush(stdout);
        return 0;
    }
    vector<pii> qry;
    REP(x,1,n)
    {
        int l=x+1,r=n-x;
        if(l<=r) qry.pb({l,r});
    }
    int L=qry.back().fir;
    qry.pb({1,L});
    cout<<qry.size()<<"\n";
    for(auto it:qry) cout<<it.fir<<" "<<it.sec<<"\n";
    fflush(stdout);
    string s;
    cin>>s;
    int hxA=-1,hxB=-1,ans;
    for(int i=0;i<s.size()-1;i++)
    {
        if(s[i]=='0')
        {
            hxA=i+1,hxB=n-i;
            break;
        }
    }
    if(hxA==-1) hxA=qry[(int)qry.size()-2].fir,hxB=qry[(int)qry.size()-2].sec;
    if(s[s.size()-1]=='1') ans=hxA;
    else ans=hxB;
    cout<<ans<<"\n";
    fflush(stdout);
}
//[2,n-1]:1/n
//[3,n-2]:2/n-1
//[4,n-3]:3/n-2