//引用代码：https://www.luogu.com.cn/paste/r5184wsy
#include<bits/stdc++.h>
#define il inline
#define ll long long
#define ull unsigned long long
#define inf 0x3f3f3f3f
#define int __int128 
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
int T=1;
P a1,a2,a3;
P b1,b2,b3;
P x[3],y[3]; 
P operator +(const P &a,const P &b){return {a[0]+b[0],a[1]+b[1]};}
P operator -(const P &a,const P &b){return {a[0]-b[0],a[1]-b[1]};}
P operator *(const P &a,const int b){return {a[0]*b,a[1]*b};}
bool operator ==(const P &a,const P &b){return a[0]==b[0]&&a[1]==b[1];}
bool check(){
	P t1=(P){a2[0]+a3[0]-a1[0]*2,a2[1]+a3[1]-a1[1]*2};
	P tmp=(P){a1[0]+a3[0]-a2[0],a1[1]+a3[1]-a2[1]};
	P t2=(P){tmp[0]+a3[0]-a1[0]*2,tmp[1]+a3[1]-a1[1]*2};
	P t3=a1-b1; 
	if((t2[1]*t3[0]-t2[0]*t3[1])%(t1[0]*t2[1]-t2[0]*t1[1]))	return 0;
	if((t1[0]*t3[1]-t1[1]*t3[0])%(t1[0]*t2[1]-t2[0]*t1[1]))	return 0;
	return 1; 
}
il void newmain(){
	fin>>a1[0]>>a1[1]>>a2[0]>>a2[1]>>a3[0]>>a3[1];
	fin>>b1[0]>>b1[1]>>b2[0]>>b2[1]>>b3[0]>>b3[1];
	x[0]=a1-a2,x[1]=a2-a3,x[2]=a3-a1;
	y[0]=b1-b2,y[1]=b2-b3,y[2]=b3-b1;
	bool flag=0;
	sort(y,y+3);
	do{
		bool fl=1;
		for(int i=0;i<3;i++){
			if(!(x[i]==y[i]||x[i]==((P){0,0}-y[i])))	fl=0;
		}
		if(fl)	flag=1;
	}while(next_permutation(y,y+3));
	if(!check())	flag=0;
	swap(a2,a1),swap(b2,b1);
	if(!check())	flag=0;
	swap(a3,a1),swap(b3,b1);
	if(!check())	flag=0;
	if(flag)	fout<<"Yes\n";
	else	fout<<"No\n";
}
bool ed;
il void main(){
	cerr<<(&beg-&ed)/1048576.0<<'\n';
	fin>>T;
	while(T--){newmain();}
}
}
signed main(){xzz::main();return 0;}

