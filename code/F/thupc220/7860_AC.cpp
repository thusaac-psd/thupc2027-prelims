#include <bits/stdc++.h>
#ifdef bfp
#define log(...) fprintf(stderr,__VA_ARGS__)
#else
#define log(...) void(0)
#define endl '\n'
#endif
using namespace std;
using ll=long long;
using lf=long double;
using ull=unsigned long long;
const int N=2e5+10;
const int M=40;
struct elem{
	int v2,id;
	bool operator<(const elem&y)const{
		return v2==y.v2?id<y.id:v2>y.v2;
	}
};
int T,n;
ll ta[N],ca[N],ts,g;
int s2,s3;
set<elem>ss;
using SI=set<elem>::iterator;
vector<elem>a[M+5];
int cnt;
vector<int>e[N*3];
int m,ind[N*3];
vector<int>ans[N*3];
void Solve(ll&x,int&p2,int&p3){
	p2=p3=0;
	while(!(x&1))x>>=1,++p2;
	while(x%3==0)x/=3,++p3;
}
void dfs(int x){
	log("DFS %d\n",x);
	if(x<=n)return(void)(ind[x]=x);
	ind[x]=n+1;
	for(int i:e[x]){
		log("%d->%d\n",x,i);
		dfs(i),ind[x]=min(ind[x],ind[i]);
	}
	log("IND %d=%d\n",x,ind[x]);
	if(e[x].size()>1){
		++m;
		vector<int>().swap(ans[m]);
		for(int i:e[x])ans[m].push_back(ind[i]);
	}
}
int main(){
	cin.tie(0)->sync_with_stdio(0);
	#ifdef bfp
	freopen("F.in","r",stdin);
	#endif
	cin>>T;
	while(T--){
		log("------------T=%d\n",T);
		cin>>n;
		for(int i=1;i<=cnt;++i)vector<int>().swap(e[i]);
		cnt=n;
		g=0;
		ts=0;
		for(int i=0;i<M;++i)vector<elem>().swap(a[i]);
		int fl=1;
		for(int i=1;i<=n;++i){
			cin>>ta[i];
			ca[i]=ta[i];
			g=gcd(g,ta[i]);
			ts+=ta[i];
		}
		ts/=g;
		Solve(ts,s2,s3);
		if(ts!=1){
			cout<<"No\n";
			continue;
		}
		for(int i=1;i<=n;++i){
			ta[i]/=g;
			int p2,p3;
			Solve(ta[i],p2,p3);
			log("(%d,%d)\n",p2,p3);
			a[p3].push_back((elem){p2,i});
			if(ta[i]!=1)fl=0;
			if(p2>s2||p3>s3)fl=0;
		}
		if(!fl){
			cout<<"No\n";
			continue;
		}
		ss.clear();
		ss.insert((elem){s2,++cnt});
		int rt=cnt;
		for(int i=s3;i>=0;--i){
			log("---i=%d\n",i);
			if(a[i].size())sort(a[i].begin(),a[i].end());
			for(elem j:a[i]){
				SI t=ss.upper_bound((elem){j.v2,cnt+1});
				if(t==ss.begin()){
					fl=0;
					break;
				}
				--t;
				elem x=*t;
				log("j={%d,%d} x={%d,%d}\n",j.v2,j.id,x.v2,x.id);
				ss.erase(t);
				while(x.v2>j.v2){
					e[x.id].push_back(++cnt);
					ss.insert((elem){x.v2-1,cnt});
					log("Add {%d,%d}\n",x.v2-1,cnt);
					e[x.id].push_back(++cnt);
					x=(elem){x.v2-1,cnt};
				}
				e[x.id].push_back(j.id);
			}
			if(!fl)break;
			if(!ss.size())break;
			set<elem>st;
			for(SI i=ss.begin();i!=ss.end();++i){
				elem x=*i;
				e[x.id].push_back(++cnt);
				st.insert((elem){x.v2,cnt});
				e[x.id].push_back(++cnt);
				st.insert((elem){x.v2,cnt});
				e[x.id].push_back(++cnt);
				st.insert((elem){x.v2,cnt});
			}
			ss=st;
			assert(i>0);
		}
		if(!fl){
			cout<<"No\n";
			continue;
		}
		cout<<"Yes\n";
		m=0;
		dfs(rt);
		cout<<m<<"\n";
		int tn=n;
		for(int i=1;i<=m;++i){
			cout<<ans[i].size();
			assert(2<=ans[i].size()&&ans[i].size()<=3);
			tn-=ans[i].size()-1;
			ll v=ca[ans[i].back()];
			int mn=n+1;
			for(int j:ans[i]){
				cout<<" "<<j;
				mn=min(mn,j);
				assert(1<=j&&j<=n&&ca[j]==v);
				ca[j]=0;
			}
			ca[mn]=v*ans[i].size();
			cout<<"\n";
		}
		assert(tn==1);
	}
	return 0;
}