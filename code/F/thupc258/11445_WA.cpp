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
	int n;
	ll a[200005],s=0;
	ll gcd(ll x,ll y){
		if(y==0)return x;
		return gcd(y,x%y);
	}
	struct node{
		int a,b,c;
	}q[200005];;
	bool cmd(node c,node d){
		if(c.a==d.a)return c.b<d.b;
		return c.a<d.a;
	} 
	bool cmd2(node c,node d){
		if(c.b==d.b)return c.a<d.a;
		return c.b<d.b;
	} 
	void Sizuru_Nakatsu(){
		/*fill your code here*/
		cin>>n;s=0;
		ll c=0;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			c=gcd(a[i],c);
		}
		for(int i=1;i<=n;i++){
			a[i]/=c;
			s+=a[i];
			q[i]={0,0,i};
			while(a[i]%2==0){
				a[i]/=2;
				q[i].a++;
			}
			while(a[i]%3==0){
				a[i]/=3;
				q[i].b++;
			}if(a[i]>1){
				cout<<"No"<<endl;return;
			}
		}
		sort(q+1,q+1+n,cmd);
		priority_queue<pair<int,int>,vector<pair<int,int> >,greater<pair<int,int> > >qr,qr2;
		vector<node >ans;
		for(int i=1;i<=n;i++){
//			debug(q[i].a,q[i].b);
			if(q[i].a>q[i-1].a){
				for(int j=1;j<=q[i].a-q[i-1].a;j++){
					while(!qr2.empty())qr2.pop();
					while(!qr.empty()){
						pair<int,int> pr=qr.top();qr.pop();
						pair<int,int> pr2=qr.top();qr.pop();
						if(pr.first!=pr2.first){
							cout<<"No"<<endl;return;
						}
						if(!qr.empty()&&qr.top().first==pr2.first){
							pair<int,int> cc=qr.top();qr.pop();
							if(qr.top().first==cc.first){
								qr.push(cc);
							}
							else{
								ans.push_back({pr.second,pr2.second,cc.second});
								qr.push({pr.first+1,pr.second});
								continue;
							}
						}
						ans.push_back({pr.second,pr2.second,0});
//						debug(pr.first,pr.second);
						qr2.push({pr.first,pr.second});
					}
					qr=qr2;
				}
			}
			qr.push({q[i].b,q[i].c});
		}
//		debug(qr.size());
		while(qr.size()>=3){
			pair<int,int> pr=qr.top();qr.pop();
			pair<int,int> pr2=qr.top();qr.pop();
			pair<int,int> pr3=qr.top();qr.pop();
//			debug(pr,pr2,pr3);
			if(pr.first!=pr2.first||pr.first!=pr3.first){
				cout<<"No"<<endl;return;
			}
			ans.push_back({pr.second,pr2.second,pr3.second});
			qr.push({pr.first+1,pr.second});
		}
		if(qr.size()==2){
			cout<<"No"<<endl;return;
		}
		cout<<"YES"<<endl;
		cout<<ans.size()<<endl;
		for(auto v:ans){
			if(v.c==0){
				cout<<"2 "<<v.a<<" "<<v.b<<endl;
			}
			else
				cout<<"3 "<<v.a<<" "<<v.b<<" "<<v.c<<endl;
		}
		return;
	}
}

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
		Rewrite::Sizuru_Nakatsu();
	}
    return 0;
}



/* Code written by
		gala_xk(Shizuru_Nakatsu)*/





