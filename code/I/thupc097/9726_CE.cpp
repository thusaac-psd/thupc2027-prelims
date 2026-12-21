#include<bits/stdc++.h>
#define pb push_back
#define int i128
#define pii pair<int,int>
#define F first
#define S second
#define i128 __int128
#define ll long long
using namespace std;
pair<ll,ll>p1,p2,p3,q1,q2,q3;
pii operator-(pii a,pii b){
    return {a.F-b.F,a.S-b.S};
}
void solve(){
    cin>>p1.F>>p1.S>>p2.F>>p2.S>>p3.F>>p3.S;
    cin>>q1.F>>q1.S>>q2.F>>q2.S>>q3.F>>q3.S;
    pii a=p1-p2,b=p2-p3,c=p3-p1;
    pii d=q1-q2,e=q2-q3,f=q3-q1;
    vector<pii>r1,r2;
    r1.pb(a);r1.pb(b);r1.pb(c);
    r2.pb(d);r2.pb(e);r2.pb(f);
    sort(r1.begin(),r1.end());
    sort(r2.begin(),r2.end());
    if(r1!=r2){cout<<"No\n";return;}
    pii u=p2-p1,v=p3-p1,w=q1-p1;
    i128 val=u.F*v.S-u.S*v.F;
	i128 x=w.F*v.S-v.F*w.S;
	i128 y=u.F*w.S-u.S*w.F;
    if(x%val||y%val){cout<<"No\n";return;}
    cout<<((y/val%3+3)%3==(x/val%3+3)%3?"Yes":"No")<<"\n";
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int t=1;cin>>t;while(t--)solve();
}