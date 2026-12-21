//饺子皮是圆皮
#include<bits/stdc++.h>
using namespace std;
namespace fast_IO{
    #define FASTIO
    #define IOSIZE 1000000
    char ibuf[IOSIZE],obuf[IOSIZE];char*p1=ibuf,*p2=ibuf,*p3=obuf;
    // #ifdef ONLINE_JUDGE
    #define getchar()((p1==p2)and(p2=(p1=ibuf)+fread(ibuf,1,IOSIZE,stdin),p1==p2)?(EOF):(*p1++))
    #define putchar(x)((p3==obuf+IOSIZE)&&(fwrite(obuf,p3-obuf,1,stdout),p3=obuf),*p3++=x)
    // #endif
    #define isdigit(ch)(ch>47&&ch<58)
    #define isspace(ch)(ch<33)
    template<typename T>inline T read(){T s=0;int w=1;char ch;while(ch=getchar(),!isdigit(ch)and(ch!=EOF))if(ch=='-')w=-1;if(ch==EOF)return false;while(isdigit(ch))s=s*10+ch-48,ch=getchar();return s*w;}template<typename T>inline bool read(T&s){s=0;int w=1;char ch;while(ch=getchar(),!isdigit(ch)and(ch!=EOF))if(ch=='-')w=-1;if(ch==EOF)return false;while(isdigit(ch))s=s*10+ch-48,ch=getchar();return s*=w,true;}inline bool read(char&s){while(s=getchar(),isspace(s));return true;}inline bool read(char*s){char ch;while(ch=getchar(),isspace(ch));if(ch==EOF)return false;while(!isspace(ch))*s++=ch,ch=getchar();*s='\000';return true;}template<typename T>inline void print(T x){if(x<0)putchar('-'),x=-x;if(x>9)print(x/10);putchar(x%10+48);}inline void print(char x){putchar(x);}inline void print(char*x){while(*x)putchar(*x++);}inline void print(const char*x){for(int i=0;x[i];i++)putchar(x[i]);}
    #ifdef _GLIBCXX_STRING
    inline bool read(std::string&s){s="";char ch;while(ch=getchar(),isspace(ch));if(ch==EOF)return false;while(!isspace(ch))s+=ch,ch=getchar();return true;}inline void print(std::string x){for(int i=0,n=x.size();i<n;i++)putchar(x[i]);}
    #endif
    template<typename T,typename...T1>inline int read(T&a,T1&...other){return read(a)+read(other...);}template<typename T,typename...T1>inline void print(T a,T1...other){print(a);print(other...);}struct Fast_IO{~Fast_IO(){fwrite(obuf,p3-obuf,1,stdout);}}io;template<typename T>Fast_IO&operator>>(Fast_IO&io,T&b){return read(b),io;}template<typename T>Fast_IO&operator<<(Fast_IO&io,T b){return print(b),io;}
}
#define cin fast_IO::io
#define cout fast_IO::io
#define endl '\n'
//
const int maxn=4e6+10;
int T,n,Log;
int a[maxn],pos[maxn];
int rev[maxn];
int sum[maxn];
int cnt[maxn][23];
vector<int>vt[maxn];
void clear(){
	for(int i=0;i<n;i++)vt[i].clear();
}
int main(){
	// freopen("flip.in","r",stdin);
	// freopen("flip.out","w",stdout);
	cin>>T;
	while(T--){
		clear();
		cin>>n;
		for(int i=1;i<=n;i++)cin>>a[i],pos[a[i]]=i;
		for(int i=1;i<=n;i++)sum[i]=sum[i-1]+(a[i]==i);
		Log=__lg(n);
		for(int i=1;i<=n;i++){
			if(pos[i]<=i)vt[i-pos[i]].push_back(pos[i]);
			else vt[pos[i]-i].push_back(i);
		}
		for(int i=1;i<=n;i++)for(int k=0;i+(1<<k)-1<=n;k++)cnt[i][k]=0;
		rev[0]=0;
		for(int k=0;k<=Log;k++){
			if(k){
				for(int i=0;i<(1<<k-1);i++)rev[i]<<=1;
				for(int i=(1<<k-1);i<(1<<k);i++)rev[i]=rev[i-(1<<k-1)]|1;
			}
			for(int i=0;i<(1<<k);i++){
				if(rev[i]>=i){
					int d=rev[i]-i;
					for(int x:vt[d])if(x-i>=1)cnt[x-i][k]++;
				}
			}
		}
		int ans=sum[n];
		for(int i=1;i<=n;i++){
			for(int k=0;i+(1<<k)-1<=n;k++){
				ans=max(ans,sum[i-1]+cnt[i][k]+sum[n]-sum[i+(1<<k)-1]);
			}
		}
		cout<<ans<<'\n';
	}
	
	return 0;
}