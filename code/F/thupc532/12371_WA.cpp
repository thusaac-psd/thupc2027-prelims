#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2e5+7;
int T;
int n;
ll b[N];
struct node{
	ll val;
	int id;
}a[N];
unordered_map<ll,int>cnt;
inline bool operator < (const node &x,const node &y){
	return x.val==y.val?x.id<y.id:x.val<y.val;
}
inline bool operator > (const node &x,const node &y){
	return x.val==y.val?x.id>y.id:x.val>y.val;
}
set<node>s;
int vec[N];
int pvec;
struct opr{
	int d,i,j,k;
}pp[N];
int tot;
inline void op1(ll v){
	cnt[v]-=2;
	cnt[2ll*v]++;
	pp[++tot]={2,vec[pvec-1],vec[pvec],0};
	s.erase({v,vec[pvec]}),s.erase({v,vec[pvec-1]});
	s.insert({2ll*v,vec[pvec-1]});
	pvec-=2;
}
inline void op2(ll v){
	cnt[v]-=3;
	cnt[3ll*v]++;
	pp[++tot]={3,vec[pvec-2],vec[pvec-1],vec[pvec]};
	s.erase({v,vec[pvec]}),s.erase({v,vec[pvec-1]}),s.erase({v,vec[pvec-2]});
	s.insert({3ll*v,vec[pvec-2]});
	pvec-=3;
}
int main(){// #(2^a*3^b<=V) -> 1178
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>T;
	while(T--){
		cin>>n;
		tot=0;
		cnt.clear(),s.clear();
		for(int i=1;i<=n;i++)cin>>a[i].val,a[i].id=i,b[i]=a[i].val;
		bool flg=1;
		for(int i=1;i<=n;i++){
			while(b[i]%2==0)b[i]/=2ll;
			while(b[i]%3==0)b[i]/=3ll;
			if(i>1&&b[i]!=b[i-1])flg=0;
		}
		if(!flg){
			cout<<"No\n";
			continue;
		}
		for(int i=1;i<=n;i++)a[i].val/=b[i];
		for(int i=1;i<=n;i++)s.insert(a[i]),++cnt[a[i].val];
		while(s.size()>1){
			pvec=0;
			ll v=(*s.begin()).val;
			for(node x:s)
				if(x.val==v)vec[++pvec]=x.id;
			if(cnt[v]==1){
				flg=0;
				break;
			}
			int nd2=0,nd3=0;
			if(cnt[v*2ll]==1)nd2++;
			if(cnt[v*3ll]==1)nd3++;
			if(nd2){
				if(cnt[v]>=2){
					// op 1
					op1(v);
				}else{
					flg=0;
					break;
				}
			}
			if(cnt[v]==1){
				flg=0;
				break;
			}
			if(nd3&&cnt[v]>=3&&cnt[v]!=4){
				// op 2
				op2(v);
			}
			if(cnt[v]%2==1){
				if(cnt[v*3ll]==0){
					if(cnt[v]>=6){
						op2(v),op2(v);
						if(cnt[v]==1){
							flg=0;
							break;
						}else{
							if(cnt[v]%2==1){
								ll sz=cnt[v];
								for(int i=1;i<=sz/2-1;i++){
									//op 1
									op1(v);
								}
								op2(v);
								//op 2;
								cnt[v]=0;
							}else{
								ll sz=cnt[v];
								for(int i=1;i<=sz/2;i++){
									//op 1
									op1(v);
								}
								cnt[v]=0;
							}
						}
					}else{
						ll sz=cnt[v];
						for(int i=1;i<=sz/2-1;i++){
							//op 1
							op1(v);
						}
						op2(v);
						//op 2;
						cnt[v]=0;	
					}
				}else{
					ll sz=cnt[v];
					for(int i=1;i<=sz/2-1;i++){
						//op 1
						op1(v);
					}
					op2(v);
					//op 2;
					cnt[v]=0;	
				}
			}else{
				ll sz=cnt[v];
				for(int i=1;i<=sz/2;i++){
					//op 1
					op1(v);
				}
				cnt[v]=0;
			}
		}
		if(!flg){
			cout<<"No\n";
			continue;
		}
		cout<<"Yes\n";
		cout<<tot<<'\n';
		for(int i=1;i<=tot;i++){
			cout<<pp[i].d<<' '<<pp[i].i<<' '<<pp[i].j;
			if(pp[i].d==3)cout<<' '<<pp[i].k;
			cout<<'\n';
		}
	}
	return 0;
}
/*
1
9
1 1 1 1 1 1 1 1 1
*/