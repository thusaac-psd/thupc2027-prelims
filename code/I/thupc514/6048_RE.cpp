#include<bits/stdc++.h>
#define fo(i,a,b) for(int i=(a);i<=(b);i++)
#define rep(i,a,b) for(int i=(a);i>=(b);i--)
using namespace std;
typedef __int128 ll;
#define maxn 200010
#define maxm 400010

struct P{
    ll x,y;
};
int m;
P a[4],b[4];
int n=3;
bool chk(int i,int j,int k){
    P a1,a2;
    a1.x=a[j].x+a[k].x;
    a1.y=a[j].y+a[k].y;
    a2.x=a[j].x-a[k].x;
    a2.y=a[j].y-a[k].y;
    ll C1=a1.x,C2=a1.y;
    ll deltax=a[i].x-a[j].x,deltay=a[i].y-a[j].y;
    ll C3=C1+3*deltax,C4=C2+3*deltay;
    ll x0=b[i].x-a[i].x;
    ll y0=b[i].y-a[i].y;
    if(C1*C4-C3*C2==0&&x0*C4-y0*C2==0);
    else if (C1*C4-C3*C2==0)return 0;
    else if((x0*C4-y0*C2)%(C1*C4-C3*C2)!=0)return 0;
    if((x0*C3-y0*C1==0)&&(C2*C3-C1*C4==0));
    else if(C2*C3-C1*C4==0)return 0;
    else if((x0*C3-y0*C1)%(C2*C3-C1*C4)!=0)return 0;
    return 1;
}
ll calcdis(P a,P b){
    return (b.x-a.x)*(b.x-a.x)+(b.y-a.y)*(b.y-a.y);
}
int main(){
#ifndef ONLINE_JUDGE
    freopen(".in","r",stdin);
#endif

    int testcase;
    cin>>testcase;
    while(testcase--){
        fo(i,1,3){
            int x,y;
            cin>>x>>y;
            a[i].x=x;a[i].y=y;
        }
        fo(i,1,3){
            int x,y;
            cin>>x>>y;
            b[i].x=x;b[i].y=y;
        }
        if(!chk(1,2,3)){
            cout<<"No\n";
            assert(chk(1,3,2)==0);
            continue;
        }
        if(!chk(2,1,3)){
            cout<<"No\n";
            assert(chk(2,3,1)==0);
            continue;
        }
        if(!chk(3,1,2)){
            cout<<"No\n";
            assert(chk(3,2,1)==0);
            continue;
        }
        vector<ll> dis1,dis2;
        // fo(i,1,3){
        dis1.push_back(calcdis(a[1],a[2]));dis1.push_back(calcdis(a[3],a[2]));dis1.push_back(calcdis(a[1],a[3]));
        dis2.push_back(calcdis(b[1],b[2]));dis2.push_back(calcdis(b[3],b[2]));dis2.push_back(calcdis(b[1],b[3]));
        sort(dis1.begin(),dis1.end());
        sort(dis2.begin(),dis2.end());
        bool flag=0;
        fo(i,0,2){
            if(dis1[i]!=dis2[i]){
                flag=1;
                cout<<"No\n";
                break;
            }
        }
        if(flag)continue;
        cout<<"Yes\n";
        // }
    }
}
