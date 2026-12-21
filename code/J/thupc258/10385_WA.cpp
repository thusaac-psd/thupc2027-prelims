#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int mod=998244353;
const int N=100005;
#undef _GLIBCXX_DEBUG
template <typename A, typename B>string to_string(pair<A, B> p);
template <typename A, typename B, typename C>string to_string(tuple<A, B, C> p);
template <typename A, typename B, typename C, typename D>string to_string(tuple<A, B, C, D> p);
string to_string(const string& s) {  return '"' + s + '"';}
string to_string(const char* s) {  return to_string((string) s);}
string to_string(bool b) {  return (b ? "true" : "false");}
string to_string(vector<bool> v) {  bool first = true;  string res = "{";  for (int i = 0; i < static_cast<int>(v.size()); i++) {  if (!first) {  res += ", ";  }  first = false;  res += to_string(v[i]);  }  res += "}";  return res;}
template <size_t N> string to_string(bitset<N> v) {  string res = ""; for (size_t i = 0; i < N; i++) { res += static_cast<char>('0' + v[i]); } return res; }
template <typename A> string to_string(A v) {bool first = true; string res = "{"; for (const auto &x : v) { if (!first) { res += ", "; } first = false; res += to_string(x); } res += "}"; return res;}
template <typename A, typename B> string to_string(pair<A, B> p) { return "(" + to_string(p.first) + ", " + to_string(p.second) + ")"; }
template <typename A, typename B, typename C>string to_string(tuple<A, B, C> p) { return "(" + to_string(get<0>(p)) + ", " + to_string(get<1>(p)) + ", " + to_string(get<2>(p)) + ")"; }
template <typename A, typename B, typename C, typename D>string to_string(tuple<A, B, C, D> p) { return "(" + to_string(get<0>(p)) + ", " + to_string(get<1>(p)) + ", " + to_string(get<2>(p)) + ", " + to_string(get<3>(p)) + ")"; }
void debug_out() { cerr << endl; }
template <typename Head, typename... Tail>void debug_out(Head H, Tail... T) { cerr << " " << to_string(H); debug_out(T...); }
//#define debug(...) cerr << "[" << #__VA_ARGS__ << "]:", debug_out(__VA_ARGS__)

namespace Rewrite{
	string s;
	int n,a[200005],b[200005];
		vector<int>vt,op;
		int lst[2];
	void modi(int x,int ndout=1){
//		debug(x);
		for(int i=x-1;i>=1&&i>=x-10;i--){
			if(b[i]==b[x]){
				b[i]^=1;
				break;
			}
		}
		int fl=0;
		for(int i=x+1;i<=n&&i<=10+x;i++){
			if(b[i]==b[x]){
				b[i]^=1;fl=1;
				break;
			}
		}
		if(!fl){
			lst[b[x]^1]=vt.size();
		}
		b[x]^=1;vt.push_back(x);
//		if(ndout)
//		debug(x);
//		for(int i=1;i<=n;i++)cerr<<b[i];cerr<<endl;
	}
	int dfs(int x){
		int pd=0;
		for(int i=1;i<=n;i++){
			if(b[i]!=a[i]){
				pd=1;
			}
		}
		if(!pd){
//			debug(op);
			return 1;
		}int res=0;
		if(x==0)return 0;
		int c[150]={0};
		for(int i=1;i<=n;i++)c[i]=b[i];
		for(int i=1;i<=n;i++){
			modi(i,0);op.push_back(i);
			res|=dfs(x-1);	
			op.pop_back();
			for(int i=1;i<=n;i++)b[i]=c[i];
			if(res==1)return res;
		}
		return res;
	}
	bool brute(){
		for(int i=0;i<=n+10;i++)b[i]=0;
		return dfs(n-1);
	}/*
	void bgot(){
		debug(vt.size(),n);
//				if(b[n]!=a[n]){
		for(int i=1;i<=n;i++)cout<<a[i]<<" ";cout<<endl;
		for(int i=1;i<=n;i++)cout<<b[i]<<" ";cout<<endl;
//				}
//				else{
//		for(int i=1;i<=n;i++)cout<<a[i]<<" ";cout<<endl;
//		for(int i=1;i<=n;i++)cout<<b[i]<<" ";cout<<endl;
//				}
			debug(s);assert(0);
	}*/
	bool takeatry(int cdc,int ede){
		for(int i=0;i<=n+10;i++)b[i]=0;
		lst[0]=-1;
		lst[1]=-1;
		vt.clear();
		int cc=0,dd=0;
		if(a[1]==0){
			for(int i=1;i<=n;i++){
				dd++;
				if(a[i+1]==1)break;
			}
			if(dd>=2&&ede){
				if(dd&1){
					modi(2);
					for(int i=4;i<=dd;i+=2){
						modi(i);
					}
				}else{
					for(int i=1;i<=dd;i+=2){
						modi(i);
					}
				} 
				for(int i=1;i<=dd;i++){
					a[i]=1;
				}
			}
		}
		for(int i=1;i<=n;i++){
			cc++;
			if(a[i]==0)break;
		}
			
			if(cdc==0){
				for(int j=1;j<=n;j++){
					if(a[j]==0)break;
					if(j%2==1)
					modi(j);
				}
			}
			else{
				if(a[1]!=0)
				modi(2);
				if(a[1]!=0&&a[2]!=0&&a[3]!=0)
				for(int j=4;j<=n;j++){
					if(a[j]==0)break;
					if(j%2==0)
					modi(j);
				}
			}
//		debug(cc);
		for(int i=cc;i<=n;i++){
//			debug(i);
//			debug(a[i],b[i]);
			if(b[i]!=a[i]){
					if(i>=n){
						if(i>3&&a[i]==1&&a[i-1]==0&&cc>=i-2){
							modi(i-1);
							modi(i-2);modi(i-3);
//		for(int i=1;i<=n;i++)cout<<b[i]<<" ";cout<<endl;
							break;
						}
//						cout<<-1<<endl;
//						if(brute()==1){
//							bgot();
//							return;
//						}
//		for(int i=1;i<=n;i++)cout<<b[i]<<" ";cout<<endl;
//					debug(lst[0],lst[1]);
						if(lst[b[n]]!=-1){
							break;
						}
						
						return 0;
					}
				if(b[i]==1){
					if(i>=n-1){
						if(b[i+1]==1){
							modi(i+1);
							continue;
						}
						if(b[i+1]==0&&b[i-1]==0){
							modi(i+1);
							modi(i);
							continue;
						}
//						cout<<-1<<endl;
//						if(brute()==1){
//							bgot();
//							return;
//						}
						return 0;
					}
					int x=0;
					for(int c=1;c<=5;c++){
						if(b[i+c]==1){
							x=i+c;break;
						}
					}
					if(x){
						modi(x);
					}
					else{
						modi(i+2);
						modi(i+1);
					}
				}
				else{
					int x=0;
					for(int c=1;c<=5;c++){
						if(b[i+c]==0){
							x=i+c;
							break;
						}
					}
					if(x==0){
						if(i>=2){
							if(b[i-1]==1&&b[i+1]==1){
								modi(i+1);
								modi(i);
								continue;
							}
						}
						return 0;
					}
					modi(x);
				}
			}
//			if(b[i]==0)flag=0;
		}
		if(a[1]==0){
			if(cdc==0){
				if(cc%2==1){
					for(int j=1;j<cc;j++){
						if(j%2==1)
						modi(j);
					}
				}else return 0;
			}
			else{
				if(cc%2==0&&cc>2){
					if(cc>=1)
					modi(2);
					if(a[1]!=0&&a[2]!=0&&a[3]!=0)
					for(int j=4;j<cc;j++){
						if(a[j]==0)break;
						if(j%2==0)
						modi(j);
					}
				}else return 0;
			}
		}
		if(dd>=2&&ede){
			if(dd&1){
				modi(2);
				for(int i=4;i<=dd;i+=2){
					modi(i);
				}
			}else{
				for(int i=1;i<=dd;i+=2){
					modi(i);
				}
			} 
			for(int i=1;i<=dd;i++){
				a[i]=0;
			}
		}
		if(vt.size()>=n)return 0;
		for(int i=1;i<=n;i++)if(a[i]!=b[i])return 0;
		return 1;
	}
	void Sizuru_Nakatsu(){
		/*fill your code here*/
		n=rand()%6+3;
		s="                           ";
		cin>>n>>s;
		s=" "+s;
		vt.clear();
//		for(int i=1;i<=n;i++){
//			s[i]=rand()%2+'0';
//		}
		for(int i=1;i<=n;i++)
			a[i]=s[i]-'0';
		vector<int>ct;
		for(int jj=0;jj<=1;jj++)
		for(int i=0;i<=1;i++){
			if(takeatry(i,jj)){
				cout<<vt.size()+(b[n]!=a[n])<<endl;
				for(int j=0;j<vt.size();j++){
					int v=vt[j];
					if(b[n]!=a[n]&&j==lst[b[n]]){
						cout<<n<<" ";
						b[n]^=1;
					}
					cout<<v<<" ";
				}cout<<endl;
				int pdd=0;
				for(int i=1;i<=n;i++)if(a[i]!=b[i])pdd=1;
//				if(vt.size()>=n||pdd){bgot();}
				return;
			}
		}reverse(a+1,a+1+n);
		for(int jj=0;jj<=1;jj++)
		for(int i=0;i<=1;i++){
			if(takeatry(i,jj)){
				cout<<vt.size()+(b[n]!=a[n])<<endl;
				for(int j=0;j<vt.size();j++){
					int v=vt[j];
					if(b[n]!=a[n]&&j==lst[b[n]]){
						cout<<n-n+1<<" ";
						b[n]^=1;
					}
					cout<<n-v+1<<" ";
				}cout<<endl;
				int pdd=0;
				for(int i=1;i<=n;i++)if(a[i]!=b[i])pdd=1;
//				if(vt.size()>=n||pdd){debug("rved");bgot();}
				return;
			}
		}
		cout<<-1<<endl;
//		if(brute()){
//			bgot();
//		}
		return;
	}
}
//1 26 11101010010010011010101110
#ifdef int
signed main()
#else
int main()
#endif
{
//	freopen(".in","r",stdin);
//	freopen(".out","w",stdout);
//	ios::sync_with_stdio(0);
//	cin.tie(0);cout.tie(0);
	int T=1;
	cin>>T;  /*If there's only one test case, comment this line.*/
	while(T--){
//	if(T%10000==0)debug(T);
		Rewrite::Sizuru_Nakatsu();
	}
    return 0;
}



/* Code written by
		gala_xk(Shizuru_Nakatsu) 123*/





