#include<bits/stdc++.h>
#define ll long long
using namespace std;
struct node{
	int d,x,y,z;
};
#ifdef LOCAL
#define debug(x) cerr<<x<<'\n'
#else
#define debug(x)
#endif
const int MAXN=2e5+10,MAXT=12e6+10;
int t;
int n;
ll a[MAXN],s;
int cnt[65][40],to2[65][40],to3[65][40],need[65][40];
vector<int> id[65][40];
vector<node> op;
bool insert(ll val,int c){
	int x=0,y=0;
	while(!(val&1)){
		x++;
		val>>=1;
	}
	while(val%3==0){
		y++;
		val/=3;
	}
	if(val!=1) return 0;
	cnt[x][y]++;
	id[x][y].push_back(c);
	return 1;
}
inline int tp2(vector<int> &vec){
	assert(vec.size()>=2);
	int x=vec.back();
	vec.pop_back();
	int y=vec.back();
	vec.pop_back();
	op.push_back(node{2,x,y,0});
	return min(x,y);
}
inline int tp3(vector<int> &vec){
	assert(vec.size()>=3);
	int x=vec.back();
	vec.pop_back();
	int y=vec.back();
	vec.pop_back();
	int z=vec.back();
	vec.pop_back();
	op.push_back(node{3,x,y,z});
	return min(min(x,y),z);
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>t;
	while(t--){
		cin>>n;s=0;
		memset(cnt,0,sizeof(cnt));
		memset(need,0,sizeof(need));
		memset(to2,0,sizeof(to2));
		memset(to3,0,sizeof(to3));
		for(int i=0;i<=64;i++){
			for(int j=39;j>=0;j--){
				id[i][j].clear();
			}
		}
		for(int i=1;i<=n;i++) cin>>a[i],s+=a[i];
		bool f=1;
		for(int i=1;i<=n;i++){
			if(s%a[i]!=0){
				f=0;
				break;
			}
			ll now=s/a[i];
			f&=insert(now,i);
			if(!f) break;
		}
		if(!f) cout<<"no\n";
		else{
			for(int i=0;i<=64;i++){
				for(int j=39;j>=1;j--){
					if(i){
						if(cnt[i][j]<need[i-1][j]*2){
							need[i][j]=need[i-1][j]*2-cnt[i][j];
							cnt[i][j]=0;
						}
						else{
							cnt[i][j]-=need[i-1][j]*2;
						}
						to2[i][j]=need[i-1][j];
					}
					need[i][j]+=(300000-cnt[i][j])%3;
					cnt[i][j-1]+=(cnt[i][j]+2)/3;
					to3[i][j]=(cnt[i][j]+2)/3;
					if(need[i][j]>=n){
						f=0;
						break;
					}
				}
				if(!f) break;
			}
			for(int j=1;j<=39;j++){
				if(need[64][j]){
					f=0;
					break;
				}
			}
			if(!f) cout<<"no\n";
			else{
				cout<<"yes\n";
				for(int i=64;i>=0;i--){
					for(int j=39;j>=1;j--){
						while(to2[i][j]){
							id[i-1][j].push_back(tp2(id[i][j]));
							to2[i][j]--;
						}
						while(to3[i][j]){
							id[i][j-1].push_back(tp3(id[i][j]));
							to3[i][j]--;
						}
					}
					if(i!=0){
						while(id[i][0].size()>=2) id[i-1][0].push_back(tp2(id[i][0]));
					}
				}
				cout<<op.size()<<'\n';
				for(node e:op){
					if(e.d==2){
						cout<<2<<' '<<e.x<<' '<<e.y<<'\n';
					}
					else{
						cout<<3<<' '<<e.x<<' '<<e.y<<' '<<e.z<<'\n';
					}
				}
				op.clear();
			}
		}
	}
	return 0;
}
//5 1 1 2 4 4