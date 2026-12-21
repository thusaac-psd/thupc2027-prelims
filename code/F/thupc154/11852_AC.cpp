#include<bits/stdc++.h>
using namespace std;
#define int long long
struct node{
	int p,q,id;
};
struct opt{
	int type;
	int i,j,k;
};
int t;
const int nn=2e5+5;
int a[nn],n;
#define pb push_back
void print(vector<opt> ve){
	cout<<"Yes\n";
	cout<<ve.size()<<"\n";
	for(opt mzh:ve){
		if(mzh.type==3) cout<<mzh.type<<" "<<mzh.i<<' '<<mzh.j<<" "<<mzh.k<<endl;
		else cout<<mzh.type<<" "<<mzh.i<<' '<<mzh.j<<endl;
	}
}
vector<int> e[205][205];
void solve(){
	cin>>n;
	int sy=-1;
	for(int i=1;i<=n;i++){
		cin>>a[i];
	}
	__int128 sum=0;
	vector<node> ve;
	for(int i=1;i<=n;i++){
		int x=a[i];
		int p=0,q=0;
		while(x%2==0){
			x/=2;
			p++;
		}
		while(x%3==0){
			x/=3;
			q++;
		}
		if(sy==-1) sy=x;
		else{
			if(x!=sy){
				cout<<"no\n";
				return ;
			}
		}
		ve.pb({p,q,i});
		sum+=a[i]/sy;
	}
	int p=0,q=0;
	__int128 tmp=sum;
//	long long cut=tmp;
//	cerr<<cut<<endl;
	while(tmp%2==0){
		tmp/=2;
		p++;
	}
	while(tmp%3==0){
		tmp/=3;
		q++;
	}
	if(tmp!=1){
		cout<<"NO\n";
		return ;
	}
	for(int i=0;i<=p+1;i++){
		for(int j=0;j<=q+1;j++){
			e[i][j].clear();
		}
	}
	for(node mzh:ve){
		e[mzh.p][mzh.q].pb(mzh.id);
//		cout<<mzh.p<<" "<<mzh.q<<endl;
	}
	vector<opt> ans;
	auto pop2=[&](vector<int> &vec)->int{
		int x=vec.back();
		vec.pop_back();
		int y=vec.back();
		vec.pop_back();
		if(x>y) swap(x,y);
		ans.pb({2,x,y,0});
		return x;
	};
	auto pop3=[&](vector<int> &vec)->int{
		int x=vec.back();
		vec.pop_back();
		int y=vec.back();
		vec.pop_back();
		int z=vec.back();
		vec.pop_back();
		if(x>y) swap(x,y);
		if(y>z) swap(y,z);
		if(x>y) swap(x,y);
		ans.pb({3,x,y,z});
		return x;
	};
	for(int qq=0;qq<q;qq++){
		vector<int> r(p+2,0);
		for(int pp=p;pp>=0;pp--){
			int cur=e[pp][qq].size();
			int nd=r[pp+1]*2ll-cur;
			if(nd>=0) r[pp]=nd;
			else r[pp]=(nd%3+3)%3;
		}
		if(r[0]!=0){
			cout<<"No\n";
			return ;
		}
		for(int pp=0;pp<=p;pp++){
			int u=r[pp+1];
			for(int stp=0;stp<u;stp++){
				int id=pop2(e[pp][qq]);
				e[pp+1][qq].pb(id);
			}
			if(e[pp][qq].size()%3!=0){
				cout<<"No\n";
				return ;
			}
			while(!e[pp][qq].empty()){
				int id=pop3(e[pp][qq]);
				e[pp][qq+1].pb(id);
			}
		}
	}
	for(int pp=0;pp<p;pp++){
		if(e[pp][q].size()%2!=0){
			cout<<"No\n";
			return ;
		}
		while(!e[pp][q].empty()){
			int id=pop2(e[pp][q]);
			e[pp+1][q].pb(id);
		}
	}
	if(e[p][q].size()!=1){
		cout<<"No\n";
		return ;
	}
	print(ans);
}
signed main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>t;
	while(t--){solve();
	}
	return 0;
}