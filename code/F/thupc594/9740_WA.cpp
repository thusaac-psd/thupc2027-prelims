#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pa pair<int,int>
#define mkp make_pair
#define FI first
#define SE second
int t,n,a[200005],num[75][75],prm,flag[200005],mx,opt,tol[75]; 
int op[14000005],cnt,res;
struct did{
	int x,y,z;
};
vector<did> ans;
vector<int> p[75][75],now,mrg;
vector<int> thr[75][75],er[75][75];
void dolas(int j){
	for(int i=62;i>=0;i--){
		mrg.clear();
		for(int k:p[i][j]){
			flag[k]=2;
			er[i][j].push_back(k);
		}
	} 
	for(int i=0;i<=62;i++){
		sort(er[i][j].begin(),er[i][j].end());
		if((er[i][j].size())%2)break;
		for(int k=0,x,y;k<er[i][j].size();k+=2){
			x=er[i][j][k];
			y=er[i][j][k+1];
			op[++cnt]=2;
			ans.push_back({x,y,0});
//			cout<<x<<" "<<y<<"\n";
			res--;
			num[i+1][j]++;
			er[i+1][j].push_back(x);
		}
	}
	cout<<"Yes\n";
	cout<<cnt<<"\n";
	for(int i=0;i<cnt;i++){
		if(op[i+1]==2)cout<<"2 "<<ans[i].x<<' '<<ans[i].y<<"\n";
		else cout<<"3 "<<ans[i].x<<' '<<ans[i].y<<" "<<ans[i].z<<"\n";
	}
	return ;
}
void dopre(int j){
	int ned=0;
	for(int i=62;i>=0;i--,ned*=2){
		tol[i]=0;
		mrg.clear();
		if(ned){
			if(ned>num[i][j]){
				ned-=num[i][j];
				for(int k:p[i][j]){
					flag[k]=2;
					er[i][j].push_back(k);
				}
				tol[i]=1;
				continue;
			}else{
				num[i][j]-=ned;
				for(int k=0;k<ned;k++){
					flag[p[i][j][k]]=2;
					er[i][j].push_back(p[i][j][k]);
				}
				for(int k=ned;k<p[i][j].size();k++){
					mrg.push_back(p[i][j][k]);
				}
				swap(mrg,p[i][j]);
				ned=0;
			}
		}
		for(int k:p[i][j]){
			flag[k]=3;
			thr[i][j].push_back(k);
		}
		if(num[i][j]%3!=0)ned=3-num[i][j]%3;
	} 
	if(ned){
		cout<<"No\n";
		opt=1;
		return ;
	}
	for(int i=0;i<=62;i++){
		if(er[i][j].size()%2||thr[i][j].size()%3){
			cout<<"No\n";
			opt=1;
			return ;
		}
		sort(er[i][j].begin(),er[i][j].end());
		sort(thr[i][j].begin(),thr[i][j].end());
		for(int k=0,x,y,z;k<thr[i][j].size();k+=3){
			x=thr[i][j][k];
			y=thr[i][j][k+1];
			z=thr[i][j][k+2];
			ans.push_back({x,y,z});
			op[++cnt]=3;
			res-=2;
			num[i][j+1]++;
			p[i][j+1].push_back(x);
		}
		for(int k=0,x,y;k<er[i][j].size();k+=2){
			x=er[i][j][k];
			y=er[i][j][k+1];
			op[++cnt]=2;
			ans.push_back({x,y,0});
			res--;
			num[i+1][j]++;
			if(tol[i+1])er[i+1][j].push_back(x);
			else thr[i+1][j].push_back(x);
		}
	}
}
void solve(){
	cin>>n;
	for(int i=0;i<=62;i++){
		for(int j=0;j<=62;j++){
			num[i][j]=0;
			p[i][j].clear();
			thr[i][j].clear();
			er[i][j].clear();
		}
	}
	prm=0;
	for(int i=1,x;i<=n;i++){
		cin>>a[i];
		x=a[i];
		while(x%2==0)x/=2;
		while(x%3==0)x/=3;
		if(!prm)prm=x;
		if(prm!=x){
			cout<<"No\n";
			return ;
		}
	}
	mx=0;
	for(int i=1,x,y,z;i<=n;i++){
		x=a[i];
		y=z=0;
		while(x%2==0){
			x/=2;
			y++;
		}
		while(x%3==0){
			x/=3;
			z++;
		}
		num[y][z]++;
		p[y][z].push_back(i);
		mx=max(mx,z);
//		cout<<y<<" "<<z<<" "<<i<<"\n";
	}
	res=n;
	cnt=0;
	ans.clear();
	opt=0;
	for(int j=0,ned,s;j<=62;j++){
		ned=0;
		if(j>=mx){
			s=0;
			for(int i=62;i>=0;i--){
				s+=num[i][j]*(1ll<<i);
			}
			for(int i=0;i<=62;i++){
				if(s==(1ll<<i)){
					dolas(j);
					return ;
				}
			}	
		}
		dopre(j);
		if(opt)return ;
	}
}
/*
2
14
1 1 1 1 1 1 1 1 1 2 2 2 3 6
5
300000000 300000000 200000000 200000000 200000000 
*/
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>t;
	while(t--){
		solve();
	}
	return 0;
}
