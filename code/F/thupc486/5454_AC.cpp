#include <bits/stdc++.h>
using namespace std;
#define int long long
typedef pair<int,int> pint;
const int N=2e5+114,M=67,Inf=1.1e18;
int a[N],n;
int A,B;
//map<int,int> mp;
int c[M][M];
vector<int> vec[M][M];
int tor[M][M],tod[M][M];
signed main(){
	std::ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int T;
	cin >> T;
	while(T--){
		cin >> n;
		for(int i=1;i<=n;++i) cin >> a[i];
		int s=0;
		for(int i=1;i<=n;++i) s+=a[i];
		A=0,B=0;
		for(int t=s;t%3==0;t/=3,++A);
		for(int t=s;t%2==0;t/=2,++B);
		for(int i=0;i<=A;++i){
			for(int j=0;j<=B;++j) vec[i][j].clear();
		}
		memset(c,0,sizeof(c));
		memset(tor,0,sizeof(tor));
		memset(tod,0,sizeof(tod));
		int cnt=0;
		for(int i=1;i<=n;++i){
			int t=s/a[i];
			if(a[i]*t!=s){
				cout << "No\n";
				goto QwQ;
			}
			int x=A,y=B;
			while(t%3==0) t/=3,--x;
			while(t%2==0) t/=2,--y;
			if(t!=1){
				cout << "No\n";
				goto QwQ;
			}
			++c[x][y];
			vec[x][y].push_back(i);
		}
//		for(int i=0;i<=A;++i){
//			for(int j=0;j<=B;++j) cout << c[i][j] << " ";
//			cout << "\n";
//		}
		for(int i=0;i<A;++i){
			for(int j=B;j>=0;--j){
				if(c[i][j]<-1000000){
					cout << "No\n";
					goto QwQ;
				}
				if(c[i][j]<0){
					if(j==0){
						cout << "No\n";
						goto QwQ;
					}
					tor[i][j-1]+=-c[i][j];
					c[i][j-1]+=c[i][j]*2;
					c[i][j]=0;
				}
				while(c[i][j]%3!=0){
					if(j==0){
						cout << "No\n";
						goto QwQ;
					}
					tor[i][j-1]+=1;
					c[i][j-1]-=2;
					c[i][j]+=1;
				}
			}
			for(int j=0;j<=B;++j){
				tod[i][j]+=c[i][j]/3;
				c[i+1][j]+=c[i][j]/3;
				c[i][j]=0;
			}
		}
		for(int i=A,j=0;j<B;++j){
			tor[i][j]+=c[i][j]/2;
			c[i][j+1]+=c[i][j]/2;
			c[i][j]=0;
		}
		cout << "Yes\n";
		for(int i=0;i<=A;++i){
			for(int j=0;j<=B;++j){
				cnt+=tod[i][j]+tor[i][j];
//				cout << i << " " << j << " " << tor[i][j] << " " << tod[i][j] << endl;
			}
		}
//		return 0;
		cout << cnt << "\n";
		for(int i=0;i<=A;++i){
			for(int j=0;j<=B;++j){
				if(tod[i][j]+tor[i][j]){
					sort(vec[i][j].begin(),vec[i][j].end());
					int k=0;
					while(tor[i][j]--){
						cout << 2 << " " << vec[i][j][k] << " " << vec[i][j][k+1] << "\n";
						vec[i][j+1].push_back(vec[i][j][k]);
						k+=2;
					}
					while(tod[i][j]--){
						cout << 3 << " " << vec[i][j][k] << " " << vec[i][j][k+1] << " " << vec[i][j][k+2] << "\n";
						vec[i+1][j].push_back(vec[i][j][k]);
						k+=3;
					}
				}
			}
		}
		QwQ:;
	}
	return 0;
}
/*
  
  3
  4
  1 1 1 1
  6
  1 1 1 1 1 1
  9
  1 1 1 1 1 1 1 1 1
  
  
  
  
 */