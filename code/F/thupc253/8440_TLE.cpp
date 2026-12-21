//奇跡を信じて，願いを叶えて
#include<bits/stdc++.h>
using namespace std;
#define int long long
#define double long double
#define uint unsigned long long
#define Air
namespace io {
	class In {
		public:
			template<typename T>
			inline In &operator>>(T &x) {
				x=0; bool f=0; char c=getchar();
				while(c<'0'||c>'9') f|=(c=='-'),c=getchar();
				while(c>='0'&&c<='9') x=x*10+c-'0',c=getchar();
				if(c=='.') {
					c=getchar(); double dot=0.1;
					while(c>='0'&&c<='9') x+=(c-'0')*dot,dot*=0.1,c=getchar();
				} return (f?x=-x:x),*this;
			}
			inline In &operator>>(char &x) {while(isspace(x=getchar())); return *this;}
			inline In &operator>>(char *x) {
				char c=getchar(); while(isspace(c)) c=getchar(); while(!isspace(c)&&~c) *(x++)=c,c=getchar();
				return *x=0,*this;
			}
			inline In &operator>>(string &x) {
				char c=getchar(); x.clear();
				while(isspace(c)) c=getchar(); while(!isspace(c)&&~c) x.push_back(c),c=getchar();
				return *this;
			}
			inline In &operator>>(In &in) { return in;}
	};
	class Out {
		private:
			char buf[35]; short dot=6,top=0;
		public:
			template<typename T>
			inline Out &operator<<(T x) {
				if(x<0) putchar('-'),x=-x;
				do { buf[++top]=x%10,x/=10;} while(x);
				while(top) putchar(buf[top--]|'0'); return *this;
			}
			inline Out &operator<<(char c) {return putchar(c),*this;}
			inline Out &operator<<(string x) {for(auto c:x) putchar(c); return *this;}
			inline Out &operator<<(char *x) {while(*x) putchar(*(x++)); return *this;}
			inline Out &operator<<(const char *x) {while(*x) putchar(*(x++)); return *this;}
			inline Out &operator<<(double x) {snprintf(buf,sizeof(buf),"%.*lf",dot,x); return (*this)<<buf;}
			inline Out &operator<<(Out &out) {return out;}
			inline Out &setdot(const int n) {return dot=n,*this;}
	};
	In fin;
	Out fout;
	inline Out &setdot(const int n,Out& out=fout) {return fout.setdot(n),out;}
	inline In &getline(char *x,In& in=fin) {
		char c=getchar();
		while(!(c==' '||!isspace(c))) c=getchar(); while(c==' '||!isspace(c)) (*x++)=c,c=getchar();
		return *x=0,in;
	}
	inline In &getline(string &x,In& in=fin) {
		char c=getchar(); x.clear();
		while(!(c==' '||!isspace(c))) c=getchar(); while(c==' '||!isspace(c)) x.push_back(c),c=getchar();
		return in;
	}
}
using namespace io;
inline int read(){
	int x; fin >> x; return x;
}
int n;
const int N = 2e5 + 10;
vector<int> pos[100][100];
struct Node{
	int op;
	int a, b, c;
};
vector<Node> res;
int a[N];
void work(){
	n = read();
	res.clear();
	int npos = 0;
	int sum = 0;
	for(int i = 0; i <= 60; i++){
		for(int j = 0; j <= 60; j++){
			pos[i][j].clear();
		}
	}
	for(int i = 1; i <= n; i++){
		a[i] = read();
		int val = a[i];
		sum += val;
		int cnt2 = 0, cnt3 = 0;
		while(val % 2 == 0){
			val /= 2;
			cnt2 ++;
		}
		while(val % 3 == 0){
			val /= 3;
			cnt3 ++;
		}
		if(val){
			pos[cnt2][cnt3].push_back(i);
		}
		if(i == 1){
			npos = val;
		}
		if(val != npos){
			fout << "No\n";
			return ;
		}
	}
	int c2 = 0, c3 = 0;
	while(sum % 2 == 0){
		c2 ++;
		sum /= 2;
	}
	while(sum % 3 == 0){
		c3 ++;
		sum /= 3;
	}
	if(sum != npos){
		fout << "No\n";
		return ;
	}
	

	for(int j = 0; j <= c3; j++){
		if(j != c3){
			for(int i = c2; i >= 0; i--){
				if(pos[i][j].size() % 3){
					int com =  3 - pos[i][j].size() % 3;
					bool flg = 0;
					for(int k = i - 1; k >= 0; k--){
						com *= 2;
						// cerr << com << '\n';
						if(com > n){
							fout << "No\n";
							return ;
						}
						if(pos[k][j].size() >= com){
							//work
							flg = 1;
							while(com){
								com -= 2;
								int t1 = pos[k][j].back();
								pos[k][j].pop_back();
								int t2 = pos[k][j].back();
								pos[k][j].pop_back();
								pos[k + 1][j].push_back(min(t2, t1));
								res.push_back({2, t2, t1});
							}
							for(int t = k + 1; t <= i - 1; t++){
								if(pos[t][j].size() % 2){
									fout << "No\n";
									return ;
								}
								while(pos[t][j].size()){
									int t1 = pos[t][j].back();
									pos[t][j].pop_back();
									int t2 = pos[t][j].back();
									pos[t][j].pop_back();
									pos[t + 1][j].push_back(min(t2, t1));
									res.push_back({2, t2, t1});
								}
							}
							break;
						}
						else{
							com -= pos[k][j].size();
						}
					}
					if(!flg){
						fout << "No\n";
						return ;
					}
				}
			}
		}

		if(j != c3){
			for(int t = c2; t >= 0; t--){
				if(pos[t][j].size() % 3){
					fout << "No\n";
					return ;
				}
				while(pos[t][j].size()){
					int t1 = pos[t][j].back();
					pos[t][j].pop_back();
					int t2 = pos[t][j].back();
					pos[t][j].pop_back();
					int t3 = pos[t][j].back();
					pos[t][j].pop_back();	
					pos[t][j + 1].push_back(min(t3, min(t2, t1)));
					res.push_back({3, t3, t2, t1});
				}
			}
		}
		else{
			for(int t = 0; t < c2; t++){
				if(pos[t][j].size() % 2){
					fout << "No\n";
					return ;
				}
				while(pos[t][j].size()){
					int t1 = pos[t][j].back();
					pos[t][j].pop_back();
					int t2 = pos[t][j].back();
					pos[t][j].pop_back();
					pos[t + 1][j].push_back(min(t2, t1));
					res.push_back({2, t2, t1});
				}
			}
		}
	}
	fout << "Yes\n";
	fout << res.size() << '\n';
	for(auto y : res){
		if(y.a > y.b) swap(y.a, y.b);
		if(y.op == 3) if(y.b > y.c) swap(y.b, y.c);
		if(y.a > y.b) swap(y.a, y.b);
		if(y.op == 3) if(y.b > y.c) swap(y.b, y.c);
		if(y.a > y.b) swap(y.a, y.b);
		if(y.op == 3) if(y.b > y.c) swap(y.b, y.c);
		if(y.op == 2){
			fout << 2 << ' ' << y.a << ' ' << y.b << '\n';
		}
		else{
			fout << 3 << ' ' << y.a << ' ' << y.b << ' ' << y.c << '\n';
		}
	}
}
signed main() {
#ifndef Air
	freopen(".in","r",stdin);
	freopen(".out","w",stdout);
#endif
	ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
	int TCS = read();
	while(TCS --){
		work();
	}
	return 0;
}