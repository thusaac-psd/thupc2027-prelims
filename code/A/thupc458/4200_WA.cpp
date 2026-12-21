#include<bits/stdc++.h>
#define i128 __int128_t
#define u64 unsigned long long
#define ll long long
#define pii pair<ll ,ll >

using namespace std;
constexpr ll N=200000+5,INF=1e18,mod=1e9+7,B=333;
constexpr int lgn=19;
#define int ll
namespace IO{
    char buf[1<<20],*p1=buf,*p2=buf;
    inline char gc(){return p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<20,stdin),p1==p2)?EOF:*p1++;}
    inline void read(int &x){
        x=0;char c=gc();
        while(c<'0'||c>'9')c=gc();
        while(c>='0'&&c<='9')x=x*10+(c-'0'),c=gc();
    }
    char obuf[1<<20];int p3=0;
    inline void flush(){fwrite(obuf,1,p3,stdout);p3=0;}
    inline void write(int x,bool tag){
        if(x<0){
            obuf[p3++]='-';
            x=-x;
        }
        int stk[25],top=0;
        if(x==0)stk[++top]=0;
        while(x)stk[++top]=x%10,x/=10;
        while(top)obuf[p3++]=stk[top--]+'0';
        if(tag)obuf[p3++]='\n';
        else obuf[p3++]=' ';
        if(p3>=(1<<19))flush();
    }
}

using IO::read;
using IO::write;
string str1,str2;
void sol(){
    cin>>str1>>str2;
    if(str1.size()%2!=str2.size()%2){
        cout<<0;
        return ;
    }
    int n=str1.size();
    int m=str2.size();
    str1=' '+str1;
    str2=" "+str2;
    unordered_map<int,int >ump1,ump2;
    for(int i=1;i<=n;++i){
        ump1[str1[i]]++;

    }
    for(int j=1;j<=m;++j){
        ump2[str2[j]]++;
    }
    for(auto &[ch,cnt]:ump1){
        if(cnt%2==1){
            if(ump2[ch]%2==0){
                cout<<0;
                return ;
            }
        }
    }
    cout<<1;
    

}

#undef int
signed main(){
    //freopen(".in","r",stdin);
    //freopen("large.03.in","r",stdin);
    //freopen(".out","w",stdout);
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);

    ll c;
    ll T=1;
    //cin>>c;
    cin>>T;
    while(T--){
        sol();
    }
    return 0;
}
