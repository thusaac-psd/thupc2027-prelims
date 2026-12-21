#include<bits/stdc++.h>
using namespace std;
#define int long long
#define lli long long
#define db long double
#define ull unsigned long long
#define F(i,k,n) for (int i=(k);i<=(n);i++)
#define R(i,k,n) for (int i=(k);i>=(n);i--)
#define pu push_back
#define mpr make_pair
#define ins insert
#define lowb(x) (x&(-x))
#define ls(p) (p<<1)
#define rs(p) (p<<1|1)
#define G(i,j) ((i)*(n+1)+(j))
#define mes(a,b) memset(a,b,sizeof a)
const int N=2e5+10;
const int M=102;
const int inf=2e18;
const int mod=1e9+7;
int u[M][M],V[M][M],num[M][M];
stack<int>vec[M][M];
int mx2,mx3;
int sum,t;
int n,a[N];
vector<vector<int> >ans;
signed main(){
//	freopen("P10218_1.in","r",stdin);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin>>t;
    while (t--){
    	cin>>n;
    	sum=0;
		F(i,1,n) cin>>a[i],sum+=a[i];
		mx2=mx3=0;
//		cerr<<"SDADASD\n";
		while (sum%2==0) mx2++,sum/=2;
		while (sum%3==0) mx3++,sum/=3;
		F(i,0,mx2) F(j,0,mx3){
			u[i][j]=V[i][j]=0;
			num[i][j]=0;
			while ((int)vec[i][j].size()) vec[i][j].pop();
		}
		bool fl=1;
		F(i,1,n){
			int g2=0,g3=0;
			while (a[i]%2==0) a[i]/=2,g2++;
			while (a[i]%3==0) a[i]/=3,g3++;
			vec[g2][g3].push(i);
			num[g2][g3]++;
			if (sum!=a[i]){
				fl=0;
			}
		}
		if (!fl){
			cout<<"No\n";
			continue;
		}
		F(i,0,mx2){
			int v=0;
//			F(j,0,mx3){
//				cout<<(i?num[i][j]+u[i-1][j]:num[i][j])<<' ';
//			}
//			cout<<'\n';
			R(j,mx3,1){
				v*=3;
				if (i==mx2 && j==mx3) v=1; 
				if (i) num[i][j]+=u[i-1][j];
				V[i][j]=v/3; 
				if (num[i][j]<v){
					u[i][j]=0;
					v=v-num[i][j];
					num[i][j]=0;
				}
				else{
					num[i][j]-=v;
					if (num[i][j] && i==mx2){
						fl=0;
					}
					if (num[i][j]%2){
						v=1;
						u[i][j]=(num[i][j]+1)/2;
					}
					else u[i][j]=num[i][j]/2,v=0;
//					cout<"AA|A ";
				}
			}
			v*=3;
			if (i==mx2 && 0==mx3) v=1; 
//			cout<<num[i][0]<<' '<<v<<'\n';
			if (i) num[i][0]+=u[i-1][0];
			if (num[i][0]<v) fl=0;
			num[i][0]-=v;
			V[i][0]=v/3;
			if (num[i][0]%2) fl=0;
			if (num[i][0] && i==mx2) fl=0;
			u[i][0]=num[i][0]/2;
		}
		if (!fl){
			cout<<"No\n";
			continue;
		}
		cout<<"Yes"<<'\n';
//		F(i,0,mx2){
//			F(j,0,mx3){
//				cout<<V[i][j]<<' ';
//			}
//			cout<<'\n'; 
//		}
		F(i,0,mx2){
			F(j,0,mx3){
				F(k,1,V[i][j]){
					vector<int>g;
					g.pu(vec[i][j].top());
					vec[i][j].pop();
					g.pu(vec[i][j].top());
					vec[i][j].pop();
					g.pu(vec[i][j].top());
					vec[i][j].pop();
					sort(g.begin(),g.end());
					vec[i][j+1].push(g[0]);
					ans.pu(g);
				} 
				F(k,1,u[i][j]){
					vector<int>g;
					g.pu(vec[i][j].top());
					vec[i][j].pop();
					g.pu(vec[i][j].top());
					vec[i][j].pop();
					sort(g.begin(),g.end());
					vec[i+1][j].push(g[0]);
					ans.pu(g);
				}
			}
		}
		cout<<(int)ans.size()<<'\n';
		F(i,0,(int)ans.size()-1){
			vector<int>g=ans[i];
			cout<<(int)g.size()<<' ';
			F(j,0,(int)g.size()-1) cout<<g[j]<<" ";
			cout<<'\n';
		}
		ans.clear();
	}
    return 0;
}