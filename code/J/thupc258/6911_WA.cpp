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
#define debug(...) cerr << "[" << #__VA_ARGS__ << "]:", debug_out(__VA_ARGS__)

namespace Rewrite{
	string s;
	int n,a[200005],b[200005];
		vector<int>vt;
	void modi(int x){
//		debug(x);
		for(int i=x-1;i>=1;i--){
			if(b[i]==b[x]){
				b[i]^=1;
				break;
			}
		}
		for(int i=x+1;i<=n;i++){
			if(b[i]==b[x]){
				b[i]^=1;
				break;
			}
		}
		b[x]^=1;vt.push_back(x);
//		debug(x);
//		for(int i=1;i<=n;i++)cerr<<b[i];cerr<<endl;
	}
	void Sizuru_Nakatsu(){
		/*fill your code here*/
		n=rand()%30+1;
		s="                           ";
		cin>>n>>s;
		s=" "+s;
		vt.clear();
		for(int i=0;i<=n+10;i++)b[i]=0;
//		for(int i=1;i<=n;i++){
//			s[i]=rand()%2+'0';
//		}
		for(int i=1;i<=n;i++){
			a[i]=s[i]-'0';
//			debug(i);
//			debug(a[i],b[i]);
			if(b[i]!=a[i]){
					if(i>=n){
						cout<<-1<<endl;
						return;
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
						cout<<-1<<endl;
						return;
					}
					int x=0;
					for(int c=1;c<=3;c++){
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
						cout<<-1<<endl;
						return;
					}
					modi(x);
				}
			}
		}
		cout<<vt.size()<<endl;
		for(auto v:vt)cout<<v<<" ";cout<<endl;
int pdd=0;
		for(int i=1;i<=n;i++)if(a[i]!=b[i])pdd=1;
		if(vt.size()>=n||pdd){
		for(int i=1;i<=n;i++)cout<<a[i]<<" ";cout<<endl;
		for(int i=1;i<=n;i++)cout<<b[i]<<" ";cout<<endl;
			debug(s);assert(0);
		}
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





