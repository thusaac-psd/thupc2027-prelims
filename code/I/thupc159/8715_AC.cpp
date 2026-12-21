#include<bits/stdc++.h>
using namespace std;
#define int long long
int aqx=1,byx=1;
const int N=5;
struct nod{
    int x,y;
    nod operator-(const nod &a)const{
        return nod{x-a.x,y-a.y};
    }
}a[3],b[3];
nod f(nod a){
    return nod{a.x*b[2].y-b[2].x*a.y,b[1].x*a.y-a.x*b[1].y};
}
int g(nod a,nod b){
    return a.x*b.y-b.x*a.y;
}
void solve(){
    for(int i=0;i<3;i++)cin>>b[i].x>>b[i].y;
    for(int i=0;i<3;i++)cin>>a[i].x>>a[i].y;
    for(int i=0;i<3;i++)a[i]=a[i]-b[0];
    for(int i=1;i<3;i++)b[i]=b[i]-b[0];
    b[0].x=b[0].y=0;
    int s=g(b[1],b[2]);
    for(int i=0;i<3;i++)a[i]=f(a[i]);
    for(int i=0;i<3;i++){
        if(a[i].x%s||a[i].y%s){
            cout<<"No\n";
            return;
        }
    }
    for(int i=0;i<3;i++)a[i].x/=s,a[i].y/=s;
    // for(int i=0;i<3;i++)cout<<a[i].x<<' '<<a[i].y<<' ';
    // cout<<endl;
    int p[3]={0,1,2};
    bool flag=0;
    do{
        bool f1=0,f2=0;
        if(abs(a[p[1]].x-a[p[0]].x)==1&&abs(a[p[1]].y-a[p[0]].y)==0)f1=1;
        if(abs(a[p[2]].x-a[p[0]].x)==0&&abs(a[p[2]].y-a[p[0]].y)==1)f2=1;
        if(f1&&f2){
            flag=1;
            break;
        }
    }while(next_permutation(p,p+3));
    if(!flag){cout<<"No\n";return;}
    if((a[p[1]].x-a[p[0]].x)*(a[p[2]].y-a[p[0]].y)<0){cout<<"No\n";return;}
    if(a[p[1]].x-a[p[0]].x<0)a[p[0]].x--,a[p[0]].y--,swap(p[1],p[2]);
    if(((a[p[0]].x-a[p[0]].y)%3+3)%3!=p[0]){cout<<"No\n";return;}
    if((p[0]+1)%3!=p[1]){cout<<"No\n";return;}
    cout<<"Yes\n";
}
signed main(){
    ios::sync_with_stdio(0),cin.tie(0);
    // freopen("data.in","r",stdin);
    // freopen("data.out","w",stdout);
    for(cin>>aqx;byx<=aqx;byx++)solve();
    return 0;
}