#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e5+10;
int a[N],b[N];
int s;
map<int,vector<int>>mp;
vector<vector<int>>op;//记录一次操作 
#ifdef __SIZEOF_INT128__
    typedef __int128 i128;
    typedef unsigned __int128 u128;
#else
    typedef long long i128;
    typedef unsigned long long u128;
#endif
namespace FastIO{
	const int Size=1<<21;
	char ibuf[Size],obuf[Size],*p1=ibuf,*p2=ibuf,*p3=obuf;
	#define getchar() (p1==p2&&(p2=(p1=ibuf)+fread(ibuf,1,Size,stdin),p1==p2)?EOF:*p1++)
	#define putchar(x) (p3-obuf<Size?(*p3++=(x)):(fwrite(obuf,1,p3-obuf,stdout),p3=obuf,*p3++=(x)))
	inline void flush(){if(p3>obuf) fwrite(obuf,1,p3-obuf,stdout),p3=obuf;}
	template<class T>
	T read(T&x){
		x=0;bool f=false;char ch=getchar();
		while(!isdigit(ch)) f|=!(ch^'-'),ch=getchar();
		while(isdigit(ch)) x=(x<<1)+(x<<3)+(ch&0xF),ch=getchar();
		x=(f?-x:x);return x;
	}template<class T>
	int reads(T*s){
		char ch=getchar();int len=0;
		while(ch==' '||ch=='\n'||ch=='\r') ch=getchar();
		while(ch!=' '&&ch!='\n'&&ch!=EOF&&ch!='\r') s[len++]=ch,ch=getchar();
		s[len]='\0';return len;
	}template<class T>
	T readd(T&x){
		x=0;bool f=false;char ch=getchar();
		while(!isdigit(ch)) f|=!(ch^'-'),ch=getchar();
		while(isdigit(ch)) x=x*10+(ch&0xF),ch=getchar();
		if(ch=='.'){ch=getchar();T d=1;while(isdigit(ch)) d*=0.1,x+=d*(ch&0xF),ch=getchar();}
		x=(f?-x:x);return x;
	}template<class T>
	void write(T x,char ch=' '){
		if(x<0) putchar('-'),x=-x;
		char tmp[41];int cnt=0;
		while(x>9) tmp[cnt++]=x%10+'0',x/=10;tmp[cnt++]=x+'0';
		while(cnt) putchar(tmp[--cnt]);putchar(ch);
	}template<class T>
	void writes(T x,int l=0,int r=-1){
		if(~r){for(int i=l;i<=r;i++) putchar(x[i]);}
		else{for(int i=l;x[i];i++) putchar(x[i]);}
	}template<class T>
	void writed(T x,int p=6,char ch=' '){
		if(x<0) putchar('-'),x=-x;
		T d=0.5;for(int i=0;i<p;i++) d*=0.1;x+=d;
		i128 g=(i128)(x);p?write(g,'.'):write(g,ch);
		if(p){T f=x-g;for(int i=0,d;i<p;i++) f*=10,d=(int)(f),putchar(d+'0'),f-=d;putchar(ch);}
	}
}
using namespace FastIO;
bool dfs(){
	if(mp.empty())return 0;
	if(mp.size()==1 && mp.begin()->first==s)return 1;
	auto it=mp.begin();
	int v=it->first;//他的值 
	vector<int>w=it->second;//个数 
	mp.erase(it);
	if(w.size()==1){
		mp[v]=w;
		return 0;
	}
	//2*a+3*b=w.size();
	int l=w.size();
	sort(w.begin(),w.end());
	for(int b=0;b<=l/3;b++){
		if((l-3*b)%2!=0)continue;
		int a=(l-(3*b))/2;
		if((b && s%(3*v)!=0) || (a && s%(2*v)!=0))continue;
		for(int i=0;i<a;i++){
			//w[2*i],w[2*i+1] 合并
			mp[2*v].push_back(w[2*i]);
			op.push_back({w[2*i],w[2*i+1]}); 
		}
		for(int i=0;i<b;i++){
			//w[2*a+3*i],w[2*a+3*i+1],w[2*a+3*i+2] 合并 
			mp[3*v].push_back(w[2*a+3*i]);
			op.push_back({w[2*a+3*i],w[2*a+3*i+1],w[2*a+3*i+2]}); 
		}
		if(dfs())return 1;
		for(int i=1;i<=a+b;i++)op.pop_back();
		for(int i=0;i<a;i++){
			mp[2*v].pop_back();
			if(mp[2*v].empty())mp.erase(2*v);//空了就直接删掉即可 
		}
		for(int i=0;i<b;i++){
			mp[3*v].pop_back();
			if(mp[3*v].empty())mp.erase(3*v);
		}
		
	} 
	mp[v]=w;
	return 0;
}
signed main(){
	int t;
	read(t);
	while(t--){
		mp.clear();
		op.clear();
		int n;
		read(n);
		s=0;
		for(int i=1;i<=n;i++){
			read(a[i]);
			s+=a[i];
			mp[a[i]].push_back(i);
		}
		sort(a+1,a+n+1);
		if(dfs()){
			writes("Yes\n");
			for(auto to:op){
				write(to.size());
				writes(" ");
				for(auto to2:to){
					write(to2);
					writes(" ");
				}
				writes("\n");
			}
		}
		else writes("No\n");
	}
	return 0;
}