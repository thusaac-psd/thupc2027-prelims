#include <iostream>
#define int __int128
#define M 998244353
using namespace std;
using i64 = long long;
const int N=200005;
i64 t;
int a[100],b[100];

bool check(int x,int y,int p,int q){
    if(a[x]-a[y]==a[p]-a[q]&&b[x]-b[y]==b[p]-b[q])return 1;
    else return 0;
}
void g(int x,int y,int z){
    a[x]=a[y]-a[z];
    b[x]=b[y]-b[z];
}
bool solve(int ax,int ay,int az){
    if(check(1,2,ax,ay)==0||check(1,3,ax,az)==0){
        return 0;
    }
    g(7,1,2);
    g(8,1,3);
    g(0,1,ax);
    int d=a[7]*b[8]-a[8]*b[7];
    int p=b[8]*a[0]-a[8]*b[0];
    int q=a[7]*b[0]-a[0]*b[7];
    int x=p/d;
    int y=q/d;
    if(x*d==p&&y*d==q){
        int s=0;
        if(x>0)s+=x;
        else s-=x*2;
        if(y>0)s+=y*2;
        else s-=y;
        s%=3;
        s+=3;
        s%=3;
        if((1+s)%3+3==ax)return 1;
        else return 0;
    }
    else return 0;
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>t;
    while(t--){
        for(int i=1;i<=6;i++){
            i64 tmp1, tmp2;
            cin>>tmp1>>tmp2;
            a[i] = tmp1;
            b[i] = tmp2;
        }
        if(solve(4,5,6)||solve(5,6,4)||solve(6,4,5)){
            cout<<"YES\n";
            continue;
        }        
        a[1]=a[2]+a[3]-a[1];
        b[1]=b[2]+b[3]-b[1];
        if(solve(4,5,6)||solve(5,6,4)||solve(6,4,5)){
            cout<<"YES\n";
            continue;
        }
        cout<<"NO\n";
    }
    
    
    return 0;
}