#include<bits/stdc++.h>
#define bll __int128
#define ull unsigned long long
#define ll long long
#define uint unsigned
#define pb push_back
#define mkp make_pair
#define fi first
#define se second
#define inf 1000000000
#define infll 1000000000000000000ll
#define pii pair<int,int>
#define rep(i,a,b,c) for(int i=(a);i<=(b);i+=(c))
#define per(i,a,b,c) for(int i=(a);i>=(b);i-=(c))
#define F(i,a,b) for(int i=a,i##end=b;i<=i##end;i++)
#define dF(i,a,b) for(int i=a,i##end=b;i>=i##end;i--)
#define SZ(x) ((int)x.size())
#define all(x) x.begin(),x.end()
using namespace std;
bool ST;
void fre(){
	// freopen(".in","r",stdin),freopen(".out","w",stdout);
}
inline int lowbit(int x){ return x&(-x); }
template<typename T>inline void chkmax(T &x,const T &y){ x=std::max(x,y); }
template<typename T>inline void chkmin(T &x,const T &y){ x=std::min(x,y); }
const int mod=998244353,maxn=1000005;
int n,a[maxn],pl[maxn],pr[maxn],c[maxn],seq[maxn];
bool chk(vector<int>ans){
	if(SZ(ans)>n-1){
		cerr<<n<<'\n';
		F(i,1,n)cerr<<seq[i];cerr<<'\n';
		return cerr<<"size exceeds n"<<':'<<SZ(ans)<<'\n',0;
	}
	vector<int>s(n+1,0);
	for(int&x:ans){
		if(x<1||x>n)return cerr<<"invalid position\n",0;
		int l=x-1,r=x+1;
		while(l>0&&s[l]!=s[x])--l;
		while(r<=n&&s[r]!=s[x])++r;
		if(l>0)s[l]^=1;
		if(r<=n)s[r]^=1;
		s[x]^=1;
	}
	F(i,1,n)if(s[i]!=seq[i])return cerr<<"Wrong answer\n",0;
	return 1;
}
vector<int>Solve(){
	vector<pii>vec;
	F(i,1,n){
		if(!vec.empty()&&vec.back().fi==a[i])++vec.back().se;
		else vec.push_back({a[i],1});
	}
	int mx=0;
	for(auto&[col,len]:vec)chkmax(mx,len);
	vector<int>ans;
	if(mx<=2){
		if(vec[0].se==2&&a[1])ans.push_back(1),a[1]^=1,a[2]^=1;
		else if(vec.back().se==2&&a[n])ans.push_back(n),a[n-1]^=1,a[n]^=1;
		else if(vec[0].se==2)ans.push_back(1),a[1]^=1,a[2]^=1;
		else ans.push_back(n),a[n-1]^=1,a[n]^=1;
	}
	int sum,m,pos;
	auto init=[&](){
		sum=pos=m=0;
		vec.clear();
		F(i,1,n){
			if(!vec.empty()&&vec.back().fi==a[i])++vec.back().se;
			else vec.push_back({a[i],1});
		}
		for(auto&[col,len]:vec)c[++m]=col,pl[m]=sum+1,pr[m]=sum+len,sum+=len;
		F(i,1,m)if(!c[i]&&pr[i]-pl[i]+1>=3)pos=i;
	}; init();
	auto calc=[&](int x){
		return pr[x]-pl[x]+1;
	};
	if(!pos){
		if(calc(1)>=3){
			int len=calc(1);
			F(i,1,len)a[i]^=1;
			if(len%3==1){
				ans.push_back(len-1);
				len-=2;
				ans.push_back(len-1);
				len-=2;
			} else if(len%3==2){
				ans.push_back(len-1);
				len-=2;
			}
			while(len>0)ans.push_back(len-1),len-=3;
		} else if(calc(m)>=3){
			int len=calc(m);
			F(i,n-len+1,n)a[i]^=1;
			if(len%3==1){
				ans.push_back(n-(len-1)+1);
				len-=2;
				ans.push_back(n-(len-1)+1);
				len-=2;
			} else if(len%3==2){
				ans.push_back(n-(len-1)+1);
				len-=2;
			}
			while(len>0)ans.push_back(n-(len-1)+1),len-=3;
		} else{
			F(i,2,m-1)if(pr[i]-pl[i]+1>=3){
				ans.push_back(pl[i]+1);
				F(j,pl[i],pl[i]+2)a[j]^=1;
				break;
			}
		}
		init();
	}
	int l=pos,r=pos,L=pl[pos],R=pr[pos];
	while(l>1||r<m){
		if(l>1&&!c[l-1]){
			--l,L=pl[l];
			continue;
		}
		if(r<m&&!c[r+1]){
			++r,R=pr[r];
			continue;
		}
		if(l>1){
			while(calc(l-1)>=3)ans.push_back(pr[l-1]-1),pr[l-1]-=3,L-=3;
			if(pl[l-1]>pr[l-1]){
				--l;
				continue;
			}
		}
		if(r<m){
			while(calc(r+1)>=3)ans.push_back(pl[r+1]+1),pl[r+1]+=3,R+=3;
			if(pl[r+1]>pr[r+1]){
				++r;
				continue;
			}
		}
		if(l>1&&r<m){
			int x=calc(l-1),y=calc(r+1);
			if(x==1&&y==2){
				ans.push_back(L+1);
				ans.push_back(R+1);
				ans.push_back(L);
				L=pl[--l],R=pr[++r];
			} else if(x==2&&y==1){
				ans.push_back(R-1);
				ans.push_back(R);
				ans.push_back(L-1);
				L=pl[--l],R=pr[++r];
			} else if(x==1&&y==1){
				if(l==2){
					ans.push_back(R-1);
					ans.push_back(1);
					ans.push_back(R);
					R=pr[++r],L=pl[--l];
				} else if(r==m-1){
					ans.push_back(L+1);
					ans.push_back(n);
					ans.push_back(L);
					R=pr[++r],L=pl[--l];
				} else{
					ans.push_back(R-1);
					ans.push_back(R);
					R=pr[++r],++pr[l-1],++L;
				}
			} else{
				ans.push_back(L+1);
				ans.push_back(R+1);
				R=pr[++r],pr[l-1]+=2,L+=2;
			}
			continue;
		}
		if(l==1){
			if(calc(r+1)==2){
				ans.push_back(2);
				ans.push_back(R+1);
				ans.push_back(1);
			} else{
				ans.push_back(R-1);
				ans.push_back(R);
			}
			R=pr[++r];
			continue;
		}
		if(calc(l-1)==2){
			ans.push_back(n-1);
			ans.push_back(L-1);
			ans.push_back(n);
		} else{
			ans.push_back(L+1);
			ans.push_back(L);
		}
		L=pl[--l];
	}
	reverse(all(ans));
	return ans;
}
bool check(){
	vector<pii>vec;
	F(i,1,n){
		if(!vec.empty()&&vec.back().fi==a[i])++vec.back().se;
		else vec.push_back({a[i],1});
	}
	int mx=0;
	for(auto&[col,len]:vec)chkmax(mx,len);
	if(mx<=2&&vec[0].se==1&&vec.back().se==1)return 0;
	return 1;
}
void solve(){
	cin>>n;
	string str;cin>>str;
	F(i,1,n)a[i]=str[i-1]=='1',seq[i]=a[i];
	if(!check())return cout<<"-1\n",void();
	F(i,1,n)a[i]=seq[i];
	vector<int>ans=Solve();
	F(i,1,n)a[i]=seq[n-i+1];
	vector<int>res=Solve();
	for(int&i:res)i=n-i+1;
	if(SZ(ans)>SZ(res))res.swap(ans);
	cout<<SZ(ans)<<'\n';
	for(int&i:ans)cout<<i<<' ';	
	cout<<'\n';
	if(!chk(ans));
}
bool ED;
signed main(){
	fre(),ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int T=1;cin>>T;
	F(____,1,T)solve();
	cerr<<"time used: "<<(double)clock()/CLOCKS_PER_SEC<<endl;
	cerr<<"memory used: "<<abs(&ST-&ED)/1024.0/1024.0<<" MB"<<endl;
}
// g++ thupcj.cpp -o a -std=c++14 -O2