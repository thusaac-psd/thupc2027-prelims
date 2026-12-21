#include<bits/stdc++.h>
#define ll long long
#define gc getchar//_unlocked
#define endl writec('\n')
#define space writec(' ')
#define inf 0x3f3f3f3f
using namespace std;
namespace hxy{
    inline bool is_space(char c){return c==' '||c=='\n'||c=='\r'||c=='\v'||c=='\t'||c=='\f';}
    inline int read(){int s=0,w=1;char c=gc();while(c<'0'||c>'9'){if(c=='-')w*=-1;c=gc();}while(c>='0'&&c<='9'){s=(s<<3)+(s<<1)+c-48;c=gc();}return s*w;}
    inline ll readl(){ll s=0,w=1;char c=gc();while(c<'0'||c>'9'){if(c=='-')w*=-1;c=gc();}while(c>='0'&&c<='9'){s=(s<<3)+(s<<1)+c-48;c=gc();}return s*w;}
	inline char readc(){char c=gc();while(is_space(c))c=gc();return c;}
	inline string reads(){string s;char c=gc();while(is_space(c))c=gc();while(!is_space(c)&&c!=EOF)s.push_back(c),c=gc();return s;}
	inline string getline_reads(){string s;char c=gc();while(!is_space(c))c=gc();while((!is_space(c)||c==' ')&&c!=EOF)s.push_back(c),c=gc();return s;}
    inline void write(int x){if(x<0)x=-x,putchar('-');if(x>9)write(x/10);putchar(x%10+48);}
	inline void writel(ll x){if(x<0)x=-x,putchar('-');if(x>9)writel(x/10);putchar(x%10+48);}
	inline void writec(char x){putchar(x);}
	inline void writes(string s){for(char c:s)putchar(c);}
}
using namespace hxy;
#define pei pair<int,int>
#define fl cout.flush()
int const N=1e5+5;
pei p[N];
inline void solve(){
    int n=read();
    p[1]={1,2};
    if(n==2){
        writes("1\n2 2\n"),fl;
        char c=readc();
        writec(c+1),fl;
        return;
    }
    int i,now=2;
    for(i=2;now+2<n;i++){
        p[i]={now,now+2};
        now+=2;
    }
    p[i]={now,now+1};
    int m=i;
    for(i=1;i<=m;i++){
        write(p[i].first),space,write(p[i].second),endl;
    }
    fl;
    string s=" "+reads();
    int cnt=0,l,r;
    map<int,int>mp;
    for(i=1;i<=m;i++){
        if(s[i]=='1'){
            cout<<i<<' '<<p[i].first<<' '<<p[i].second<<'\n';
            if(s[i+1]=='1')write(p[i].second);
            else{
                if(i==m)write(p[i].second);
                else write(p[i].second-1);
            }
            endl;
            break;
        }
        if(i==m)write(n);
    }
}
signed main(){
    int _=1;
    // _=read();
    for(int i=1;i<=_;i++)solve();
    return 0;
}