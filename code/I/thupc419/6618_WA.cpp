#include<bits/stdc++.h>
using namespace std;
#define int long long
int sx[10],sy[10];
int ex[10],ey[10];

int a[10][10];
int k1[10],k2[10];
void re(int id) {for(int i=1;i<=3;i++) a[id][i]=-a[id][i];}
bool calc(int id,int t1,int t2) {
    // cerr<<id<<" "<<t1<<" "<<t2<<endl;
    k1[id]=t1,k2[id]=t2;
    t1%=3;t1+=3;t1%=3;
    t2%=3;t2+=3;t2%=3;
    return t1==t2;
    id--;t1++;if(t1<0) t1+=3;t1%=3;
    if(id==1) return t1==t2;
    id--;t1++;if(t1<0) t1+=3;t1%=3;
    if(id==1) return t1==t2;
    exit(1);
}
bool check(int id) {
    int t1=0,t2=0;
    a[1][1]=sx[2]-sx[1];
    a[1][2]=sx[3]-sx[1];
    a[2][1]=sy[2]-sy[1];
    a[2][2]=sy[3]-sy[1];
    a[1][3]=ex[id]-sx[id];
    a[2][3]=ey[id]-sy[id];

    int fg=0;
    if(!a[1][1]) {for(int j=1;j<=3;j++) swap(a[1][j],a[2][j]);fg=1;}

    if(a[2][1]) {
        int lcm=a[1][1]/__gcd(a[1][1],a[2][1])*a[2][1];
        for(int i=2;i<=3;i++) a[1][i]*=(lcm/a[1][1]);a[1][1]=lcm;
        int t=a[2][1];
        for(int i=1;i<=3;i++) a[2][i]*=(lcm/t);

        for(int i=1;i<=3;i++) a[2][i]-=a[1][i];
    }
    
    if(a[2][2]<0) re(2);
    if(a[2][3]%a[2][2]) return false;
    a[2][3]/=a[2][2];
    a[2][2]/=a[2][2];
    t2=a[2][3];
    a[1][3]-=t2*a[1][2];
    a[1][2]=0;
    if(a[1][1]<0) re(1);
    if(a[1][3]%a[1][1]) return false;
    a[1][3]/=a[1][1];
    t1=a[1][3];
    if(fg) return calc(id,t2,t1);
    else return calc(id,t1,t2);
}
vector<pair<int,int> > v1,v2;
bool solve() {
    v1.clear();v2.clear();
    for(int i=1;i<=3;i++) v1.push_back({sx[i],sy[i]});
    for(int i=1;i<=3;i++) v2.push_back({ex[i],ey[i]});
    sort(v1.begin(),v1.end());
    sort(v2.begin(),v2.end());
    int fg=0;
    // cerr<<"------\n";
    // for(auto cur:v1) cerr<<cur.first<<" "<<cur.second<<endl;
    // for(auto cur:v2) cerr<<cur.first<<" "<<cur.second<<endl;
    for(int i=0;i<3;i++) if(v2[i].first-v1[i].first!=v2[1].first-v1[1].first||
        v2[i].second-v1[i].second!=v2[1].second-v1[1].second) fg=1;
    if(!fg) return true;
    return false;
}
signed main() {
    // freopen("I.in","r",stdin);
    int T;cin>>T;
    while(T--) {
        // cerr<<"-----------------------\n";
        for(int i=1;i<=3;i++) cin>>sx[i]>>sy[i];
        for(int i=1;i<=3;i++) cin>>ex[i]>>ey[i];
        a[1][1]=sx[2]-sx[1];
        a[1][2]=sx[3]-sx[1];
        a[2][1]=sy[2]-sy[1];
        a[2][2]=sy[3]-sy[1];

        int fg=0;
        for(int id=1;id<=3;id++) {
            if(!check(id)) {fg=1;puts("No");break;}
        }
        if(fg) continue;

        if(solve()) {puts("Yes");continue;}

        sx[1]=sx[2]+sx[3]-sx[1];sy[1]=sy[2]+sy[3]-sy[1];
        if(solve()) {puts("Yes");continue;}
        sx[1]=sx[2]+sx[3]-sx[1];sy[1]=sy[2]+sy[3]-sy[1];
        
        sx[2]=sx[1]+sx[3]-sx[2];sy[2]=sy[1]+sy[3]-sy[2];
        if(solve()) {puts("Yes");continue;}
        sx[2]=sx[1]+sx[3]-sx[2];sy[2]=sy[1]+sy[3]-sy[2];

        
        sx[3]=sx[1]+sx[2]-sx[3];sy[3]=sy[1]+sy[2]-sy[3];
        if(solve()) {puts("Yes");continue;}
        sx[3]=sx[1]+sx[2]-sx[3];sy[3]=sy[1]+sy[2]-sy[3];

        puts("No");
    }
    return 0;
}