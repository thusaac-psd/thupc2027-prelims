#include<bits/stdc++.h>
using namespace std;
#define int long long
#define rep(i,a,b) for(int i=(a);i<=(b);i++)
#define per(i,a,b) for(int i=(a);i>=(b);i--)
const int mxn=2e5+5;
int n,a[mxn];
int cnt[66][66],f[66][66];
int sx[66][66],sy[66][66],cx[66][66],cy[66][66];
set<int>st[66][66];
void solve(){
	cin>>n;int sum=0;
	rep(i,1,n)cin>>a[i],sum+=a[i];
	int c2=0,c3=0;
	while(sum%2==0)sum/=2,++c2;
	while(sum%3==0)sum/=3,++c3;
	memset(cnt,0,sizeof(cnt));
	memset(sx,0,sizeof(sx));
	memset(sy,0,sizeof(sy));
	memset(cx,0,sizeof(cx));
	memset(cy,0,sizeof(cy));
	memset(f,0,sizeof(f));
	for(int i=0;i<66;i++)for(int j=0;j<66;j++)st[i][j].clear();
	for(int i=1;i<=n;i++){
		int t=a[i];
		int t2=0,t3=0;
		while(t%2==0)t/=2,++t2;
		while(t%3==0)t/=3,++t3;
		if(t!=sum){
			cout<<"No"<<endl;
			return;
		}
		if(t2<=c2 and t3<=c3)++cnt[t2][t3],st[t2][t3].insert(i);
		else{
			cout<<"No"<<endl;
			return;
		}
	}
	for(int i=0;i<=c2;i++)for(int j=0;j<=c3;j++){//[i,j]:2^i*3^j
		//a[i][j]+sx[i-1][j]+sy[i][j-1]=2*sx[i][j]+3*sy[i][j]
		int tsum=cnt[i][j];
		if(i)tsum+=sx[i-1][j];
		if(j)tsum+=sy[i][j-1];
		if(i==c2 and j==c3){
			if(tsum==1);
			else{
				cout<<"No\n";
				return;
			}
		}else if(i==c2){
			//i cannot +1
			if(tsum%3==0){
				sy[i][j]=tsum/3;
				sx[i][j]=0;
			}else{
				cout<<"No\n";
				return;
			}
		}else if(j==c3){
			if(tsum%2==0){
				sx[i][j]=tsum/2;
				sy[i][j]=0;
			}else{
				cout<<"No\n";
				return;
			}
		}else{
			sy[i][j]=tsum%2;//must ok !
			sx[i][j]=(tsum-3*sy[i][j])/2;//ok neg			
		}

	}//(c2,c3)²»ÐèÒª¶¯£¡£¡£¡£¡
	sx[c2][c3]=sy[c2][c3]=0; 
	//f[i][j]<=1/3(sxi,j+fi,j-1)
	//f[i][j]<=syi+1,j+2*fi+1,j
	//i:c2->0,j:0->c3
	for(int i=c2;i>=0;i--)for(int j=0;j<=c3;j++){
		int t;
		if(j>0)t=sx[i][j]+f[i][j-1];
		else t=sx[i][j];t/=3;
		t=min(t,sy[i+1][j]+2*f[i+1][j]);
		//check
		f[i][j]=t;
		
		if(abs(f[i][j])>n*n+100){//so big
			cout<<"No\n";
			return;
		} 
	}
//	cerr<<"CNT: \n";for(int i=0;i<=c2;i++){
//		for(int j=0;j<=c3;j++){
//			cerr<<cnt[i][j]<<' ';
//		}cerr<<'\n';
//	}
//	cerr<<"sx: \n";for(int i=0;i<=c2;i++){
//		for(int j=0;j<=c3;j++){
//			cerr<<sx[i][j]<<' ';
//		}cerr<<'\n';
//	}	cerr<<"sy: \n";for(int i=0;i<=c2;i++){
//		for(int j=0;j<=c3;j++){
//			cerr<<sy[i][j]<<' ';
//		}cerr<<'\n';
//	}
//	cerr<<"f: \n";for(int i=0;i<=c2;i++){
//		for(int j=0;j<=c3;j++){
//			cerr<<f[i][j]<<' ';
//		}cerr<<'\n';
//	}
	int cc=0;
	for(int i=0;i<=c2;i++)for(int j=0;j<=c3;j++){
		cx[i][j]=sx[i][j]-3*f[i][j];if(j>0)cx[i][j]+=f[i][j-1];
		cy[i][j]=sy[i][j]+2*f[i][j];if(i>0)cy[i][j]-=f[i-1][j];
		cc+=cx[i][j]+cy[i][j];
		if(cx[i][j]<0 or cy[i][j]<0){
			cout<<"No"<<endl;
			return;
		}
	}
//	cerr<<"cx: \n";for(int i=0;i<=c2;i++){
//		for(int j=0;j<=c3;j++){
//			cerr<<cx[i][j]<<' ';
//		}cerr<<'\n';
//	}	cerr<<"cy: \n";for(int i=0;i<=c2;i++){
//		for(int j=0;j<=c3;j++){
//			cerr<<cy[i][j]<<' ';
//		}cerr<<'\n';
//	}
	cout<<"Yes"<<endl;
	cout<<cc<<endl;
	for(int i=0;i<=c2;i++)for(int j=0;j<=c3;j++){
		//cx ge 2,cy ge 3
		for(int t=1;t<=cx[i][j];t++){
			vector<int>v;v.clear();
			for(int f=0;f<2;f++){
				auto val=*st[i][j].begin();
				st[i][j].erase(st[i][j].begin());
				v.push_back(val);
			}
			cout<<"2 ";for(int f:v)cout<<f<<' ';cout<<endl;
			st[i+1][j].insert(v[0]);
		}
		for(int t=1;t<=cy[i][j];t++){
			vector<int>v;v.clear();
			for(int f=0;f<3;f++){
				auto val=*st[i][j].begin();
				st[i][j].erase(st[i][j].begin());
				v.push_back(val);
			}
			cout<<"3 ";for(int f:v)cout<<f<<' ';cout<<endl;
			st[i][j+1].insert(v[0]);
		}
	}
}
signed main(){
	ios_base::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	int T=1;
	cin>>T;
	for(;T--;)solve();
	return 0;
}

/*
1
8
1 1 1 2 2 2 3 6
*/