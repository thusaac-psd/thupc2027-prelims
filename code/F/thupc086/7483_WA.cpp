#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1100007;
const ll mod=998244353;
int t,n,op[N][4],ct;
ll a[N],x[N],y[N],f,g,db,dp[107][107],as,mxx,mxy;
set<int>s[107][107];
void MB(int x,int y){
	ct++;
	//cout<<'2'<<' '<<ct<<' '<<x<<' '<<y<<' '<<s[x][y].size()<<endl;
	op[ct][0]=2;
	op[ct][1]=*s[x][y].begin();
	s[x][y].erase(op[ct][1]);
	op[ct][2]=*s[x][y].begin();
	s[x][y].erase(op[ct][2]);
	s[x+1][y].insert(op[ct][1]);
}
void MT(int x,int y){
	ct++;
	//cout<<'3'<<' '<<ct<<' '<<x<<' '<<y<<' '<<s[x][y].size()<<endl;
	op[ct][0]=3;
	op[ct][1]=*s[x][y].begin();
	s[x][y].erase(op[ct][1]);
	op[ct][2]=*s[x][y].begin();
	s[x][y].erase(op[ct][2]);
	op[ct][3]=*s[x][y].begin();
	s[x][y].erase(op[ct][3]);
	s[x][y+1].insert(op[ct][1]);
}
int main(){
	cin>>t;
	while(t--){
		cin>>n;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			if(i==1) g=a[i];
			else g=__gcd(a[i],g);
		}
		f=1;
		as=0;
		for(int i=1;i<=n;i++){
			a[i]/=g;
			x[i]=y[i]=0;
			as+=a[i];
			while(a[i]%2==0){
				a[i]/=2;
				x[i]++;
			}
			while(a[i]%3==0){
				a[i]/=3;
				y[i]++;
			}
			if(a[i]!=1){
				f=0;
				break;
			}
		}
		//cout<<g<<' '<<as<<' '<<f<<endl;
		mxx=mxy=0;
		while(as%2==0){
			as/=2;
			mxx++;
		}
		while(as%3==0){
			as/=3;
			mxy++;
		}
		if(as!=1) f=0;
		if(!f){
			cout<<"No"<<endl;
			continue;
		}
		for(int i=0;i<=mxx;i++) for(int j=0;j<=mxy;j++) s[i][j].clear();
		for(int i=1;i<=n;i++){
			//cout<<x[i]<<' '<<y[i]<<' '<<mxx<<' '<<mxy<<endl;
			if(x[i]>mxx||y[i]>mxy){
				f=0;
				break;
			}
			s[x[i]][y[i]].insert(i);
		}
		if(!f){
			cout<<"No"<<endl;
			continue;
		}
		ct=0;
		for(int i=0;i<mxx;i++){
			for(int j=mxy;j>=0;j--){
				if(s[i][j].size()%2==0) continue;
				db=1;
				for(int k=j-1;k>=0;k--){
					db*=3;
					if(db>n){
						f=0;
						break;
					}
					if(s[i][k].size()>=db){
						for(int l=k;l<j;l++){
							if(l==k) for(int m=1;m<=db/3;m++) MT(i,l);
							else while(!s[i][l].empty()) MT(i,l);
						}
						db=0;
						break;
					}
					else db-=s[i][k].size();
				}
				if(db) f=0;
				if(!f) break;
			}
			if(f) for(int j=0;j<=mxy;j++){
				while(s[i][j].size()>=2) MB(i,j);
				if(s[i][j].size()>0){
					f=0;
					break;
				}
			}
			if(!f) break;
		}
		if(f) for(int i=0;i<mxy;i++){
			while(s[mxx][i].size()>=3) MT(mxx,i);
			if(s[mxx][i].size()>0){
				f=0;
				break;
			}
		}
		if(!f){
			cout<<"No"<<endl;
			continue;
		}
		cout<<"Yes"<<endl;
		for(int i=1;i<=ct;i++){
			cout<<op[i][0]<<' ';
			for(int j=1;j<=op[i][0];j++) cout<<op[i][j]<<' ';
			cout<<endl;
		}
	}
	return 0;
}