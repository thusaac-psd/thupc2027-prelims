#pragma GCC optimize("Ofast")
#pragma GCC optimize("unroll-loops")
#pragma GCC optimize("inline")
#pragma GCC optimize("-ffast-math")
#pragma GCC optimize("-falign-loops")
#pragma GCC optimize("-funroll-loops")
#pragma GCC optimize("-fstrict-aliasing")
#include<bits/stdc++.h>
using namespace std;
#define File(x) (freopen(x".in","r",stdin),freopen(x".out","w",stdout))
#define int long long
#define ft first
#define sd second
const int N=1e6+10,inf=1e14,mod=1e9+7,inv2=(mod+1)/2;
inline int read(){int x=0,f=1;char ch=getchar();while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}while(ch>='0'&&ch<='9'){x=x*10+ch-'0',ch=getchar();}return x*f;}
void write(int x){if(x<0)putchar('-'),x=-x;if(x>9)write(x/10);putchar(x%10+'0');}
int qpow(int a,int b=mod-2){a=(a%mod+mod)%mod;int res=1;while(b){if(b&1)res=res*a%mod;a=a*a%mod;b>>=1;}return res;}
string s;
int cnt[N];
void work(){
    cin>>s;
    for(auto i:s)
        cnt[i-'a']++;
    cin>>s;
    for(auto i:s)
        cnt[i-'a']--;
    for(int i=0;i<26;i++)
        if(cnt[i]%2!=0)return cout<<"0",void();
    cout<<"1";
}
void clear(){
    for(int i=0;i<26;i++)
        cnt[i]=0;
}
signed main(){
    int _=read();
    while(_--)work(),clear();
    return 0;
}
