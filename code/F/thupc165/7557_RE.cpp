#include<bits/stdc++.h>
#define int long long
using namespace std;

int T,n,a[200005],sum;
int N,M,f[105][105];
vector<int>V[105][105];
int pt1,stk[200005][4];

signed main(){
	cin.tie(0)->sync_with_stdio(0);
	cin>>T;
	while(T--){
		for(int i=0;i<=N;i++)for(int j=0;j<=M;j++){
			f[i][j]=0;V[i][j].clear();
		}
		pt1=N=M=0;
		cin>>n;sum=0;
		for(int i=1;i<=n;i++){
			cin>>a[i];sum+=a[i];
		}
		bool satis=1;
		for(int i=1;i<=n;i++){
			satis&=(sum%a[i]==0);if(!satis)break;
			int cr=sum/a[i],c2=0,c3=0;
			while(cr%2==0){cr/=2;c2++;}
			while(cr%3==0){cr/=3;c3++;}
			if(cr!=1){satis=0;break;}
			f[c2][c3]++;
			V[c2][c3].push_back(i);
			N=max(N,c2);M=max(M,c3);
		}
		if(!satis){cout<<"No\n";continue;}
		for(int i=N;i>=1;i--){
			for(int j=0;j<=M;j++){
				if(f[i][j]&1){
					int sum=1,rem,cnt;
					for(int k=j+1;k<=M;k++){
						sum*=3;
						if(f[i][k]>=sum){
							f[i][k]-=sum;rem=k;cnt=sum;sum=0;break;
						}
						sum-=f[i][k];f[i][k]=0;
					}
					if(sum){satis=0;break;}
					for(int k=rem;k>j;k--){
						if(k>rem)cnt+=V[i][k].size();
						cnt/=3;
						for(int _=0;_<cnt;_++){
							stk[++pt1][0]=3;
							stk[pt1][1]=V[i][k].back();V[i][k].pop_back();
							stk[pt1][2]=V[i][k].back();V[i][k].pop_back();
							stk[pt1][3]=V[i][k].back();V[i][k].pop_back();
							sort(stk[pt1]+1,stk[pt1]+4);
							V[i][k-1].push_back(stk[pt1][1]);
						}
					}
					f[i][j]++;
				}
				while(!V[i][j].empty()){
					stk[++pt1][0]=2;
					stk[pt1][1]=V[i][j].back();V[i][j].pop_back();
					stk[pt1][2]=V[i][j].back();V[i][j].pop_back();
					if(stk[pt1][1]>stk[pt1][2])swap(stk[pt1][1],stk[pt1][2]);
					V[i-1][j].push_back(stk[pt1][1]);
				}
				f[i-1][j]+=f[i][j]/2;
			}
			if(!satis)break;
		}
		if(!satis){
			cout<<"No\n";continue;
		}
		for(int i=M;i>0;i--){
			while(!V[0][i].empty()){
				stk[++pt1][0]=3;
				stk[pt1][1]=V[0][i].back();V[0][i].pop_back();
				stk[pt1][2]=V[0][i].back();V[0][i].pop_back();
				stk[pt1][3]=V[0][i].back();V[0][i].pop_back();
				sort(stk[pt1]+1,stk[pt1]+4);
				V[0][i-1].push_back(stk[pt1][1]);
			}
		}
		cout<<"Yes\n";
		cout<<pt1<<'\n';
		for(int i=1;i<=pt1;i++){
			cout<<stk[i][0]<<' ';
			for(int j=1;j<=stk[i][0];j++)cout<<stk[i][j]<<' ';
			cout<<'\n';
		}
	}
	return 0;
}

/*
1
8
1 1 2 2 6 12 12 36
*/