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
inline void solve(){
    int n=read();
    string s=" "+reads();
    if(n==3){
        if(s[1]==s[2]&&s[2]==s[3])writec(s[1]),writes("\n\n");
        else writes("-1\n");
        return;
    }
    vector<int>v;
    if(s[1]==s[2]){
        if(s[1]=='1')for(int i=1;i<=n;i+=2)v.push_back(i);
        for(int i=n;i>=3;i--){
            if(s[i]!=s[1])v.push_back(i-1),v.push_back(i-2);
        }
        write(v.size()),endl;
        for(auto i:v)write(i),space;
        endl;
    }
    else if(s[n]==s[n-1]){
        if(s[n]=='1')for(int i=1;i<=n;i+=2)v.push_back(i);
        for(int i=1;i<n-1;i++){
            if(s[i]!=s[n])v.push_back(i+1),v.push_back(i+2);
        }
        write(v.size()),endl;
        for(auto i:v)write(i),space;
        endl;
    }else writes("-1\n");
}
signed main(){
    int _=1;
    _=read();
    for(int i=1;i<=_;i++)solve();
    return 0;
}