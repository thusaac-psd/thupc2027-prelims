#include<bits/stdc++.h>
#define ll long long
using namespace std;
struct op{
	int a,b,c,d;
};
ll to2[110][110],to3[110][110];
vector<int> v[110][110];
ll d[110][110];
ll a[200010];
vector<op> ans;
int t,n;
int main(){
	scanf("%d",&t);
	while(t--){
		scanf("%d",&n);
		for(int i=1;i<=n;i++) scanf("%lld",&a[i]);
		ll s=0;
		for(int i=1;i<=n;i++) s+=a[i];
		int flg=1,lg=0;
		ll tn=0;
		for(int i=1;i<=n;i++) tn=max(tn,s/a[i]);
		while(tn>0){
			tn/=2;
			lg++;
		}
		for(int i=0;i<=lg;i++){
			for(int j=0;j<=lg;j++){
				to2[i][j]=to3[i][j]=d[i][j]=0;
				v[i][j].clear();
			}
		}
		for(int i=1;i<=n;i++){
			if(s%a[i]!=0){
				flg=0;
				break;
			}
			ll tmp=s/a[i],c2=0,c3=0;
			while(tmp%2==0){
				tmp/=2;
				c2++;
			}
			while(tmp%3==0){
				tmp/=3;
				c3++;
			}
			if(tmp!=1){
				flg=0;
				break;
			}
			v[c3][c2].push_back(i);
		}
		if(flg==0){
			printf("No\n");
			continue;
		}
		d[0][0]=1;
		for(int i=0;i<=lg;i++){
			int ph=-1;
			for(int j=0;j<=lg;j++){
				while(ph>=0&&d[i][j]<v[i][j].size()){
					ll mi=(1ll<<(j-ph));
					ll nd=min(d[i][ph]-v[i][ph].size(),(v[i][j].size()-d[i][j]+mi-1)/mi);
					d[i][ph]-=nd;
					d[i][j]+=mi*nd;
					for(int k=ph+1;k<=j;k++) to2[i][k]+=(nd<<(k-ph-1));
					while(ph>=0&&d[i][ph]<=v[i][ph].size()) ph--;
				}
				if(d[i][j]<v[i][j].size()){
					flg=0;
					break;
				}
				if(d[i][j]>v[i][j].size()) ph=j;
			}
			if(flg==0) break;
			for(int j=0;j<=lg;j++){
				d[i][j]-=v[i][j].size();
				d[i+1][j]+=d[i][j]*3;
				to3[i+1][j]+=d[i][j];
			}
		}
		if(flg==0){
			printf("No\n");
			continue;
		}
		for(int i=lg;i>=0;i--){
			for(int j=lg;j>=0;j--){
				int pt=0;
				while(to2[i][j]--){
					ans.push_back({2,v[i][j][pt],v[i][j][pt+1],0});
					v[i][j-1].push_back(min(v[i][j][pt],v[i][j][pt+1]));
					pt+=2;
				}
				while(to3[i][j]--){
					ans.push_back({3,v[i][j][pt],v[i][j][pt+1],v[i][j][pt+2]});
					v[i-1][j].push_back(min(v[i][j][pt],min(v[i][j][pt+1],v[i][j][pt+2])));
					pt+=3;
				}
			}
		}
		printf("Yes\n%d\n",(int)ans.size());
		for(op i:ans){
			printf("%d ",i.a);
			if(i.a==2) printf("%d %d\n",i.b,i.c);
			else printf("%d %d %d\n",i.b,i.c,i.d);
		}
		ans.clear();
	}
	return 0;
}