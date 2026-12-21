#include<bits/stdc++.h>
bool MemoryST;using namespace std;
typedef long long ll;
#define mk make_pair
#define open(x) freopen(#x".in","r",stdin),freopen(#x".out","w",stdout)
#define lowbit(x) ((x)&(-(x)))
#define lson l,mid,rt<<1
#define rson mid+1,r,rt<<1|1
#define BCNT __builtin_popcount
#define cost_time (1e3*clock()/CLOCKS_PER_SEC)<<"ms"
#define cost_space (abs(&MemoryST-&MemoryED)/1024.0/1024.0)<<"MB"
const int inf=0x3f3f3f3f;
const ll linf=1e18;
mt19937 rnd(random_device{}());
template<typename T>void chkmax(T&x,T y){x=max(x,y);}
template<typename T>void chkmin(T&x,T y){x=min(x,y);}
template<typename T>T abs(T x){return(x<0)?-x:x;}

bool MemoryED;int main(){
    ios::sync_with_stdio(0),cin.tie(0);
    int T;for(cin>>T;T--;){
        string s,t;cin>>s>>t;vector<int>f(26,0);
        for(char c:s)f[c-'a']^=1;
        for(char c:t)f[c-'a']^=1;
        bool vld=1;for(int i=0;i<26;i++)if(f[i]){vld=0;break;}
        putchar(vld+'0');
    }
    return 0;
}