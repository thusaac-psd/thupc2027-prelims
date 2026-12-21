//Linkwish's code
#include<bits/stdc++.h>
#define int long long
#define endl '\n'
#define si inline
#define fi first
#define se second
using namespace std;
typedef long long ll;typedef __int128 li;typedef long double ld;
typedef pair<int,int> pii;typedef pair<ll,ll> pll;typedef unsigned long long ull;
typedef const int ci;typedef const ll cl;ci iinf=INT_MAX;cl linf=1e18;
template<typename T>si bool gmax(T &x,const T y){if(x<y)return x=y,true;return false;}
template<typename T>si bool gmin(T &x,const T y){if(y<x)return x=y,true;return false;}

bool st;

namespace LinkWish{

    #define MULTITASKS

    int NowCase,TotalCase;
    si void SetTestCase(int Case){NowCase=Case;}

	ci N=1000005,M=75;

	int n,a[N];
	pii b[N];

	vector<int> pnt[M][M];
	int cnt;
	int note[N];

	si void clear(){
		for(int i=0;i<=61;i++)
			for(int j=0;j<=40;j++)
				pnt[i][j].clear();
	}

	struct node{
		int x,y,id,val;
		node(int X,int Y,int I,int V){x=X,y=Y,id=I,val=V;}
		si bool operator < (const node obj){
			return val<obj.val;
		}
	};

    void Main(){
		clear();

		cin>>n;
		int d=0,sum=0;
		for(int i=1;i<=n;i++){
			cin>>a[i],sum+=a[i];
			int x=a[i];
			int p=0,q=0;
			while(x%2==0)x/=2,p++;
			while(x%3==0)x/=3,q++;
			if(d==0)d=x;
			else if(x!=d){
				cout<<"No\n";
				return ;
			}
			note[i]=i,b[i]=pii(p,q);
		}
		cnt=n;

		vector<int> pos(n);
		iota(pos.begin(),pos.end(),1);
		sort(pos.begin(),pos.end(),[&](int x,int y){return b[x]>b[y];});

		int xx=0,yy=0;
		while(sum%2==0)sum/=2,xx++;
		while(sum%3==0)sum/=3,yy++;
		pnt[xx][yy].push_back(++cnt);

		vector<vector<int> > op;

		for(int id:pos){
			auto [x,y]=b[id];
			bool flag=false;
			for(int j=y;j<=yy&&!flag;j++){
				for(int i=x;i<=xx;i++){
					if(!pnt[i][j].empty()){
						int cur=pnt[i][j].back();
						pnt[i][j].pop_back();
						for(int k=i;k>x;k--){
							pnt[k-1][j].push_back(++cnt);
							op.push_back({cur,cnt,cnt+1});
							cur=++cnt;
						}
						for(int k=j;k>y;k--){
							pnt[x][k-1].push_back(++cnt);
							pnt[x][k-1].push_back(++cnt);
							op.push_back({cur,cnt-1,cnt,cnt+1});
							cur=++cnt;
						}
						note[cur]=id;
						flag=true;
						break;
					}
				}
			}
			if(!flag){
				cout<<"No\n";
				return ;
			}
		}
		reverse(op.begin(),op.end());
		cout<<"Yes\n";
		cout<<op.size()<<endl;
		for(auto v:op){
			cout<<v.size()-1<<' ';
			note[v[0]]=iinf;
			for(int i=1;i<(int)v.size();i++){
				cout<<note[v[i]]<<' ';
				gmin(note[v[0]],note[v[i]]);
			}
			cout<<endl;
		}
    }

    void mian(){
        #ifdef MULTITASKS
        cin>>TotalCase;
        for(int i=1;i<=TotalCase;i++)SetTestCase(i),Main();
        #else
        TotalCase=1,SetTestCase(1),Main();
        #endif
    }
}

bool ed;

signed main(){
    //cerr<<(&st-&ed)/1024.0/1024<<endl;
    //#ifndef ONLINE_JUDGE
    //freopen("in.in","r",stdin);
	//// freopen("out.out","w",stdout);
    //#endif
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    LinkWish::mian();
    return 0;
}