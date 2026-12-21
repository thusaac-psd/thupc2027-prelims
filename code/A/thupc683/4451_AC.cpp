#include<bits/stdc++.h>
using namespace std;
constexpr int SIZE = 1<<21;
char in[SIZE],out[SIZE],*p1=in,*p2=in,*p3=out;
#define getc() (p1==p2&&(p2=(p1=in)+fread(in,1,SIZE,stdin),p1==p2)?EOF:*p1++)
#define flush() (fwrite(out,1,p3-out,stdout),p3=out)
#define putc(ch) (p3==out+SIZE?(flush()):0,*p3++=ch)
#define endd(fl) (fl==1?putc(' '):(fl==-1?0:putc('\n')))
class Flush{public:~Flush(){flush();}}_;
void miss(bool &f,char &c){
	while(!isdigit(c)){
		if(c=='-') f=1;
		c = getc();
	}
}
template<typename Cho>
void choose(Cho &x,char &c){
	while(isdigit(c)){
		x = x*10+(c^48);
		c=getc();
	}
}
template<class T>
void read(T &x){
	x=0;char c=getc();bool f=0;
	miss(f,c);
	choose(x,c);
	x = (f)?-x:x;
}
template<typename T,typename ...Args>
void read(T &x,Args&... x1){
	read(x),read(x1...);
}
void readf(double &x){
	x=0;char c = getc();bool f=0;
	miss(f,c);
	choose(x,c);
	if(c=='.'){
		double w = 1,prefix=0;
		c = getc();
		while(isdigit(c)){
			w/=10;
			prefix += (c^48)*w;
			c=getc();
		}
		x+=prefix;
	}
	x = (f)?-x:x;
}
template<typename type>
void readf(type &x){
	readf(x);
}
template<typename type,typename ...Args>
void readf(type &x,Args&... x1){
	readf(x),readf(x1...);
}
void reads(string &s){
	s="";char c = getc();
	while(c<33 || c>126){
		c=getc();
	}
	while(c>=33 &&c<=126){
		s +=c;
		c=getc();
	}
}
template<typename type>
void write(short flag,type x){
	static short sta[30];short top=0;
	if(x<0) putc('-'),x=-x;
	while(x || top==0) sta[++top]=x%10,x/=10;
	while(top--) putc(char(sta[top+1]^48));
	endd(flag);
}
template<typename type,typename ...Args>
void write(short flag,type x,Args... x1){
	write(flag,x),write(flag,x1...);
}
inline double ffmod(double a,double b){
	return a-int(a/b)*b;
}
void writef(short flag,int prec,double x){
	short static sta[30],staf[30];short top1=0,top=0;
	if(x<0) putc('-'),x=-x;
	double temp=ffmod(x,1);prec++;
	while(x>1 || top==0) sta[++top] = ffmod(x,10),x/=10;
	while(prec--) temp*=10,staf[++top1] = ffmod(temp,10),temp-=staf[top1];
	if(staf[top1]>=5){
		int w = top1-1;
		while(staf[w]==9 && w>=1) staf[w] = 0,w--;
		if(w>0) staf[w]++;
		else{
			bool f=0;
			for(int i=1;i<=top;i++){
				if(sta[i] ==9) sta[i] = 0;
				else{
					f=1,sta[i]++;
					break;
				}
			}
			if(!f) sta[++top] = 1;
		}
	}
	while(top--) putc(char(sta[top+1]^48));
	if(top1>1) putc('.');
	for(int i=1;i<top1;i++) putc(char(staf[i]^48));
	endd(flag);
}
template<typename type>
void writef(short flag,int prec,type x){
	writef(flag,prec,x);
}
template<typename type,typename ...Args>
void writef(short flag,int prec,type x,Args... x1){
	writef(flag,prec,x),writef(flag,prec,x1...);
}
void writes(short flag,string s){
	for(auto x:s){
		putc(x);
	}
	endd(flag);
}
namespace my_space{
	using ll = long long;
#define ls(r) (r<<1)
#define rs(r) (r<<1|1)
#define sep "<==============================>"
	int constexpr N = 30;
	int cnt1[N],cnt2[N];
	int main(){
		ios::sync_with_stdio(0);
		cin.tie(0);
		cout.tie(0);
		int t;
		cin>>t;
		while(t--){
			string a,b;
			cin>>a>>b;
			for(int i = 0;i<26;i++) cnt1[i] = cnt2[i] = 0;
			int lena = a.size(),lenb = b.size();
			if((lena%2)!=(lenb%2)){
				putc('0');
				continue;
			}
			for(auto x:a){
				int c = x-'a';
				cnt1[c]++;
			}
			for(auto x:b){
				int c = x-'a';
				cnt2[c]++;
			}
			bool flag = 0;
			for(int i = 0;i<26;i++){
				if((cnt1[i]%2)!=(cnt2[i]%2)){
					putc('0'); 
					flag=1;
					break;
				}
			}
			if(!flag){
				putc('1');
			}
		}
		return 0;
	}
}
int main(){
	return my_space::main();
}