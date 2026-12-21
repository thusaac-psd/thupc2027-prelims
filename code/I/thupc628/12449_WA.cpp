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
struct node{
    int x,y;
    bool operator==(const node &o)const{
        return x==o.x&&y==o.y;
    }
    node operator+(const node &o)const{
        return node{x+o.x,y+o.y};
    }
    node operator-(const node &o)const{
        return node{x-o.x,y-o.y};
    }
}a[7];
inline void solve(){
    for(int i=1;i<=6;i++)a[i]={read(),read()};
    if(a[1]-a[2]==a[4]-a[5])a[6]=a[2]+a[4]-a[6];
    else if(a[2]-a[3]==a[5]-a[6])a[4]=a[2]+a[6]-a[4];
    else if(a[1]-a[3]==a[4]-a[6])a[5]=a[1]+a[6]-a[5];
    if((a[1]-a[2]==a[4]-a[5])&&(a[1]-a[3]==a[4]-a[6])){
        a[0]=a[1]-a[4];
        writes("yes");
    }else{
        writes("no");
    }
}
signed main(){
    int _=1;
    _=read();
    for(int i=1;i<=_;i++)solve();
    return 0;
}