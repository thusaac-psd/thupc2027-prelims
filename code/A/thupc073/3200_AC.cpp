//引用代码：https://www.luogu.com.cn/paste/r5184wsy
#include<bits/stdc++.h>
#define il inline
#define ll long long
#define ull unsigned long long
#define inf 0x3f3f3f3f
#define P array<int,2>
#define P3 array<int,3>
#define P4 array<int,4>
#define P5 array<int,5>
#define N 200005
#define mod 998244353
using namespace std;
namespace xzz{
bool beg;
struct IO{
	static const int siz=(1<<21);
	char buf[siz],*p1,*p2;
	int stk[105],top;
	~IO(){clear();}
	il void clear(){fwrite(buf,1,top,stdout),top=0;}
	il char gc(){return (p1==p2&&(p2=(p1=buf)+fread(buf,1,siz,stdin),p1==p2))?EOF:*p1++;}
	il void pc(const char c){(top==siz&&(clear(),0)),buf[top++]=c;}
	template<typename T>
	il IO &operator >>(T &x){
		char c=gc();int fl=1;x=0;
		while(!isdigit(c)){
			if(c=='-')	fl=-1;
			c=gc();
		}
		while(isdigit(c))	x=(x<<1)+(x<<3)+(c^'0'),c=gc();
		x*=fl;
		return *this;
	}
	template<typename T>
	il IO &operator <<(T x){
		if(x==0)	pc('0');
		if(x<0)	pc('-'),x=-x;
		int pos=0;
		while(x)	stk[pos++]=x%10,x/=10;
		for(int i=pos-1;i>=0;i--)	pc(stk[i]+'0');
		return *this;
	}
	il IO &operator >>(char &x){
		x=gc();
		while(isspace(x))	x=gc();
		return *this;
	}
	il IO &operator <<(char x){pc(x);return *this;}
	il IO &operator >>(string &s){
		s="";
		char c=gc();
		while( isspace(c))	c=gc();
		while(!isspace(c))	s.push_back(c),c=gc();
		return *this;
	}
	il IO &operator <<(string s){
		for(auto c:s)	pc(c);
		return *this;
	}
	il IO &operator <<(const char* c){
		int len=strlen(c);
		for(int i=0;i<len;i++)	pc(c[i]);
		return *this;
	}
}fin,fout;
il int add(int x,int y){return (x+y>=mod?x+y-mod:x+y);}
il int del(int x,int y){return (x-y<0?x-y+mod:x-y);}
il void pls(int &x,int y){x=add(x,y);}
il void sub(int &x,int y){x=del(x,y);}
il void DB(int x){cout<<fixed<<setprecision(x);}
il void IOS(){ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);}
int T=1,t[26];
string a,b; 
il void newmain(){
	for(int i=0;i<26;i++)	t[i]=0; 
	fin>>a>>b;
	for(auto c:a)	t[c-'a']++;
	for(auto c:b)	t[c-'a']--;
	for(int i=0;i<26;i++){
		if(t[i]&1){fout<<0;return;} 
	}
	fout<<1;
}
bool ed;
il void main(){
	cerr<<(&beg-&ed)/1048576.0<<'\n';
	fin>>T; 
	while(T--){newmain();}
}
}
signed main(){xzz::main();return 0;}