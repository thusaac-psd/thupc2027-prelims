#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e5+5;
int n,sum,g,a[N],s2[N],s3[N],s[64][64],xia[64][64],you[64][64];
vector<int> v[64][64];
signed main(){
	ios::sync_with_stdio(0),cin.tie(0);
	int T;
	cin>>T;
	while(T--){
		sum=0,g=0;
		for(int i=0;i<=60;i++){
			for(int j=0;j<=60;j++){
				s[i][j]=xia[i][j]=you[i][j]=0;
				v[i][j].clear();
			}
		}
		cin>>n;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			s2[i]=s3[i]=0;
			sum+=a[i];
			g=__gcd(g,a[i]);
		}
		bool can=1;
		sum/=g;
		int x=0,y=0;
		while(sum%2==0){sum/=2;x++;}
		while(sum%3==0){sum/=3;y++;}
		if(sum!=1){
			cout<<"No\n";
			continue;
		}
		for(int i=1;i<=n;i++){
			a[i]/=g;
			//现在的a[i]必须全部能表示为(2^i)*(3^j)
			while(a[i]%2==0){a[i]/=2;s2[i]++;}
			while(a[i]%3==0){a[i]/=3;s3[i]++;}
			if(a[i]!=1){
				can=0;
				break;
			}
			v[s2[i]][s3[i]].push_back(i);
			s[s2[i]][s3[i]]++;
		}
		if(!can){
			cout<<"No\n";
			continue;
		}
		for(int j=y;j>=1;j--){
		    for(int i=0;i<x;i++){
				int S=s[i][j]-you[i][j]*3;
				if(i>0)S+=xia[i-1][j];
				if(S<0)you[i][j-1]-=S,S=0;
				xia[i][j]=(S+1)/2;
				you[i][j-1]+=S%2;
	    	}
    	}
		for(int i=0;i<=x;i++){
			for(int j=0;j<=y;j++){
				s[i][j]=s[i][j]-you[i][j]*3-xia[i][j]*2;
				if(i>0)s[i][j]+=xia[i-1][j];
				if(j>0)s[i][j]+=you[i][j-1];
			}
		}
		for(int i=0;i<x;i++){
			if(s[i][0]%2!=0||s[i][0]<0){
				can=0;
				break;
			}
			xia[i][0]=s[i][0]/2;
			s[i+1][0]+=s[i][0]/2;
			s[i][0]=0;
		}
		if(!can){
			cout<<"No\n";
			continue;
		}
		for(int j=0;j<y;j++){
			if(s[x][j]%3!=0||s[x][j]<0){
				can=0;
				break;
			}
			you[x][j]=s[x][j]/3;
			s[x][j+1]+=s[x][j]/3;
			s[x][j]=0;
		}
		if(!can){
			cout<<"No\n";
			continue;
		}
		cout<<"Yes\n";
		int cnt=0;
		for(int i=0;i<=x;i++){
			for(int j=0;j<=y;j++){
				cnt+=you[i][j]+xia[i][j];
			}
		}
		cout<<cnt<<'\n';
		for(int i=0;i<=x;i++){
			for(int j=0;j<=y;j++){
				int o=0;
				while(you[i][j]){
					you[i][j]--;
					cout<<3<<' '<<v[i][j][o]<<' '<<v[i][j][o+1]<<' '<<v[i][j][o+2]<<'\n';
					v[i][j+1].push_back(min({v[i][j][o],v[i][j][o+1],v[i][j][o+2]}));
					o+=3;
				}
				while(xia[i][j]){
					xia[i][j]--;
					cout<<2<<' '<<v[i][j][o]<<' '<<v[i][j][o+1]<<'\n';
					v[i+1][j].push_back(min(v[i][j][o],v[i][j][o+1]));
					o+=2;
				}
			}
		}
	}
	return 0;
}
/*
1
15
1 1 1 1 1 3 3 3 3 9 2 2 2 2 2

1
15
11 11 11 11 11 33 33 33 33 99 22 22 22 22 22

  0 1 2 j *3
0 5 4 1
1 5 0 0
2     0
i
*2


    0   1   2
0  1,1 1,1 0,1
1  2,0 1,0 0,1
2

*/