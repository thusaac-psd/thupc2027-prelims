#include<bits/stdc++.h>
#define int long long
#define all(v) v.begin(),v.end()
#define rall(v) v.rbegin(),v.rend()
bool st;
using namespace std;
/*Ctrl+Alt+G F*/
namespace AC{
namespace Fread{const int SIZE=1<<16;char buf[SIZE],*S,*T;inline char getchar(){if(S==T){T=(S=buf)+fread(buf,1,SIZE,stdin);if(S==T)return'\n';}return *S++;}}namespace Fwrite{const int SIZE=1<<16;char buf[SIZE],*S=buf,*T=buf+SIZE;inline void flush(){fwrite(buf,1,S-buf,stdout);S=buf;}inline void putchar(char c){*S++=c;if(S==T)flush();}struct NTR{~NTR(){flush();}}ztr;}
#define getchar Fread::getchar
#define putchar Fwrite::putchar
#define Setprecision 15
#define between ' '
template<typename T>struct is_char{static constexpr bool value=(std::is_same<T,char>::value||std::is_same<T,signed char>::value||std::is_same<T,unsigned char>::value);};template<typename T>struct is_integral_ex{static constexpr bool value=(std::is_integral<T>::value||std::is_same<T,__int128>::value)&&!is_char<T>::value;};template<typename T>struct is_floating_point_ex{static constexpr bool value=std::is_floating_point<T>::value||std::is_same<T,__float128>::value;};namespace Fastio{struct Reader{template<typename T>typename std::enable_if_t<std::is_class<T>::value,Reader&>operator>>(T&x){for(auto &y:x)*this>>y;return *this;}template<typename T>typename std::enable_if_t<is_integral_ex<T>::value,Reader&>operator>>(T&x){char c=getchar();short f=1;while(c<'0'||c>'9'){if(c=='-')f*=-1;c=getchar();}x=0;while(c>='0'&&c<='9'){x=(x<<1)+(x<<3)+(c^48);c=getchar();}x*=f;return *this;}template<typename T>typename std::enable_if_t<is_floating_point_ex<T>::value,Reader&>operator>>(T&x){char c=getchar();short f=1,s=0;x=0;T t=0;while((c<'0'||c>'9')&&c!='.'){if(c=='-')f*=-1;c=getchar();}while(c>='0'&&c<='9'&&c!='.')x=x*10+(c^48),c=getchar();if(c=='.')c=getchar();else return x*=f,*this;while(c>='0'&&c<='9')t=t*10+(c^48),s++,c=getchar();while(s--)t/=10.0;x=(x+t)*f;return*this;}template<typename T>typename std::enable_if_t<is_char<T>::value,Reader&>operator>>(T&c){c=getchar();while(c=='\n'||c==' '||c=='\r')c=getchar();return *this;}Reader&operator>>(char*str){int len=0;char c=getchar();while(c=='\n'||c==' '||c=='\r')c=getchar();while(c!='\n'&&c!=' '&&c!='\r')str[len++]=c,c=getchar();str[len]='\0';return*this;}Reader&operator>>(std::string&str){str.clear();char c=getchar();while(c=='\n'||c==' '||c=='\r')c=getchar();while(c!='\n'&&c!=' '&&c!='\r')str.push_back(c),c=getchar();return*this;}Reader(){}}cin;const char endl='\n';struct Writer{typedef __int128 mxdouble;template<typename T>typename std::enable_if_t<std::is_class<T>::value,Writer&>operator<<(T x){for(auto &y:x)*this<<y<<between;*this<<'\n';return *this;}template<typename T>typename std::enable_if_t<is_integral_ex<T>::value,Writer&>operator<<(T x){if(x==0)return putchar('0'),*this;if(x<0)putchar('-'),x=-x;static int sta[45];int top=0;while(x)sta[++top]=x%10,x/=10;while(top)putchar(sta[top]+'0'),--top;return*this;}template<typename T>typename std::enable_if_t<is_floating_point_ex<T>::value,Writer&>operator<<(T x){if(x<0)putchar('-'),x=-x;x+=pow(10,-Setprecision)/2;mxdouble _=x;x-=(T)_;static int sta[45];int top=0;while(_)sta[++top]=_%10,_/=10;if(!top)putchar('0');while(top)putchar(sta[top]+'0'),--top;putchar('.');for(int i=0;i<Setprecision;i++)x*=10;_=x;while(_)sta[++top]=_%10,_/=10;for(int i=0;i<Setprecision-top;i++)putchar('0');while(top)putchar(sta[top]+'0'),--top;return*this;}template<typename T>typename std::enable_if_t<is_char<T>::value,Writer&>operator<<(T c){putchar(c);return*this;}Writer&operator<<(char*str){int cur=0;while(str[cur])putchar(str[cur++]);return *this;}Writer&operator<<(const char*str){int cur=0;while(str[cur])putchar(str[cur++]);return*this;}Writer&operator<<(std::string str){int st=0,ed=str.size();while(st<ed)putchar(str[st++]);return*this;}Writer(){}void flush(){Fwrite::flush();}}cout;}
#undef Setprecision
using Fastio::cin;
using Fastio::cout;
using Fastio::endl;
using istream=Fastio::Reader;
using ostream=Fastio::Writer;
void solve(){
	int n;
	cin>>n;
	vector<int>a(n);
	cin>>a;
	int s=0;
	for(auto i:a)s+=i;
	int c[64][64],p[64][64],t[64][64];
	for(int i=0;i<64;i++)for(int j=0;j<64;j++)c[i][j]=p[i][j]=t[i][j]=0;
	vector<int>id[64][64];
	for(int i=0;i<n;i++){
		int v=a[i];
		if(s%v){
			cout<<"No\n";
			return;
		}
		v=s/v;
		int x=0,y=0;
		while(v%2==0)v/=2,x++;
		while(v%3==0)v/=3,y++;
		if(v!=1){
			cout<<"No\n";
			return;
		}
		c[x][y]++;
		id[x][y].push_back(i+1);
	}
	for(int x=63;x>=1;x--){
		int z=0;
		for(int y=0;y<=63;y++){
			t[x][y]=z;
			int r=c[x][y]-3*z;
			if(r<0)z=-r;
			else z=r&1;
			if(z>n){
				cout<<"No\n";
				return;
			}
			p[x][y]=r+z>>1;
			c[x-1][y]+=r+z>>1;
		}
		if(z){
			cout<<"No\n";
			return;
		}
	}
	for(int y=63;y>=1;y--){
		if(c[0][y]%3){
			cout<<"No\n";
			return;
		}
		t[0][y]=c[0][y]/3;
		c[0][y-1]+=c[0][y]/3;
	}
	if(c[0][0]!=1){
		cout<<"No\n";
		return;
	}
	cout<<"Yes\n";
	vector<array<int,4>>ans;
	auto pop=[&](int x,int y){
		int v=id[x][y].back();
		id[x][y].pop_back();
		return v;
	};
	for(int x=63;x>=1;x--)for(int y=63;y>=0;y--){
		for(int k=0;k<t[x][y];k++){
			array<int,3>v={pop(x,y),pop(x,y),pop(x,y)};
			sort(all(v));
			ans.push_back({3,v[0],v[1],v[2]});
			if(y)id[x][y-1].push_back(v[0]);
		}
		for(int k=0;k<p[x][y];k++){
			array<int,2>v={pop(x,y),pop(x,y)};
			sort(all(v));
			ans.push_back({2,v[0],v[1],0});
			if(x)id[x-1][y].push_back(v[0]);
		}
	}
	for(int x=0,y=63;y>=1;y--)for(int k=0;k<t[x][y];k++){
		array<int,3>v={pop(x,y),pop(x,y),pop(x,y)};
		sort(all(v));
		ans.push_back({3,v[0],v[1],v[2]});
		if(y)id[x][y-1].push_back(v[0]);
	}
	cout<<ans.size()<<endl;
	for(auto[op,i,j,k]:ans){
		cout<<op<<' '<<i<<' '<<j<<' ';
		if(op==3)cout<<k<<' ';
		cout<<endl;
	}
}
}
bool ed;
signed main(){
#ifdef debug
	cerr<<"----------------------------------- START -----------------------------------\n";
#endif
	int t=1;
	cin>>t;
	while(t--)AC::solve();
#ifdef debug
	cerr<<"\n--------------------------------- INPUT END ---------------------------------\n";
	AC::cout.flush();
	cerr<<"\n------------------------------------ END ------------------------------------\n";
	cerr<<setprecision(3)<<fixed<<"Total Memory : "<<left<<setw(10)<<(&ed-&st)/1048576.0<<" \tMB\n"<<"               "<<left<<setw(10)<<(&ed-&st)/1024.0<<" \tKB\n"<<"               "<<left<<setw(10)<<(&ed-&st)<<" \tByte\n";
#endif
}