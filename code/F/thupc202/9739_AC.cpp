#include<bits/stdc++.h>
#define psb push_back
#define ay3 array<int,3>
using namespace std;
typedef long long LL;
inline LL read(){
	char ch=getchar();
	while(!isdigit(ch) && ch!='-') ch=getchar();
	LL x=0,ff=1; if(ch=='-') ff=-1,ch=getchar();
	while(isdigit(ch)) x=(x<<3) + (x<<1) + (ch^48),ch=getchar();
	return x*ff;
}
const int N=2e5+5,B2=60,B3=40;
int n,g[45][62]; LL a[N],sa; vector<int> vt[45][62];
vector<ay3> Q;
int opt3(int x,int y,int z){
    if(x>y) swap(x,y);
    if(x>z) swap(x,z);
    if(y>z) swap(y,z);
    Q.psb({x,y,z}); return x;
}
int opt2(int x,int y){
    if(x>y) swap(x,y);
    Q.psb({x,y,0}); return x;
}
bool dfs(int q3,int q2,LL nx){
    if(q2>B2 || nx>n) return 0;
    if(g[q3][q2]>=nx) return 1;
    bool rs=dfs(q3,q2+1,(nx-g[q3][q2])*2);
    if(!rs) return 0;
    while(g[q3][q2]<nx){
        int z=opt2( vt[q3][q2+1][g[q3][q2+1]-1], vt[q3][q2+1][g[q3][q2+1]-2]);
        g[q3][q2]++; vt[q3][q2].psb(z);
        g[q3][q2+1]-=2; vt[q3][q2+1].pop_back(); vt[q3][q2+1].pop_back();
    }
    return 1;
}
void vmain(){
    n=read(); sa=0; Q.clear();
    for(int i=1;i<=n;i++) {
        a[i]=read();
        sa+=a[i];
    }
    for(int i=0;i<=B3;i++)
        for(int j=0;j<=B2;j++) vt[i][j].clear(),g[i][j]=0;
    for(int i=1;i<=n;i++){
        a[i]=sa/a[i];
        int p2=0,p3=0;
        while(a[i]%2==0) p2++,a[i]/=2;
        while(a[i]%3==0) p3++,a[i]/=3;
        // cout<<a[i]<<" "<<p2<<" "<<p3<<"Sd\n";
        if(a[i]>1) {puts("No"); return ;}
        vt[p3][p2].psb(i); g[p3][p2]++;
    }
    for(int q3=B3;q3>=1;q3--){
        for(int q2=0;q2<=B2;q2++){
            while(g[q3][q2]>=3) {
                int z=opt3( vt[q3][q2][g[q3][q2]-1], vt[q3][q2][g[q3][q2]-2], vt[q3][q2][g[q3][q2]-3]);
                g[q3-1][q2]++; vt[q3-1][q2].psb(z);
                g[q3][q2]-=3; vt[q3][q2].pop_back(); vt[q3][q2].pop_back(); vt[q3][q2].pop_back();
            }
            if(g[q3][q2]>0) {
                if(!dfs(q3,q2,3)) {puts("No"); return ;}
            }
            while(g[q3][q2]>=3) {
                int z=opt3( vt[q3][q2][g[q3][q2]-1], vt[q3][q2][g[q3][q2]-2], vt[q3][q2][g[q3][q2]-3]);
                g[q3-1][q2]++; vt[q3-1][q2].psb(z);
                g[q3][q2]-=3; vt[q3][q2].pop_back(); vt[q3][q2].pop_back(); vt[q3][q2].pop_back();
            }
        }
    }
    for(int q2=B2,q3=0;q2>=1;q2--){
        while(g[q3][q2]>=2) {
            int z=opt2( vt[q3][q2][g[q3][q2]-1], vt[q3][q2][g[q3][q2]-2]);
            g[q3][q2-1]++; vt[q3][q2-1].psb(z);
            g[q3][q2]-=2; vt[q3][q2].pop_back(); vt[q3][q2].pop_back();
        }
        if(g[q3][q2]) {puts("No"); return ;}
    }
    puts("YES");
    printf("%d\n",(int)Q.size());
    for(auto [x,y,z]:Q){
        if(z) printf("3 %d %d %d\n",x,y,z);
        else printf("2 %d %d\n",x,y);
    }
}
int main(){
    int T=read(); while(T--) vmain();
	return 0;
}
/*
g++ d.cpp -o d -Wl,--stack=999999999 -Wall -O2 -std=c++17
.\d.exe <1.in > 1.out
*/
