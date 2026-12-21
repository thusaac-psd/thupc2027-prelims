#include<bits/stdc++.h>
using namespace std;
using pi=pair<long long,int>;
const int N=2e5+5;
int T,n;
long long a[N],b[60][60],c[60][60],d[60],h[60][60];
vector<pi>e;
set<pi>st;
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>T;
	while(T--){
		e.clear();
		memset(b,0,sizeof b);
		memset(c,0,sizeof c);
		memset(h,0,sizeof h);
		cin>>n;
		long long m=0;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			m+=a[i];
		}
		int p=0,q=0;
		while(m%2==0){
			m>>=1;
			p++;
		}
		while(m%3==0){
			m/=3;
			q++;
		}
		bool fg=0;
		for(int i=1;i<=n;i++){
			if(a[i]%m)fg=1;
			a[i]/=m;
		}
		if(fg){
			cout<<"No\n";
			continue;
		}
		for(int i=1;i<=n;i++){
			long long z=a[i];
			int x=0,y=0;
			while(z%2==0){
				z>>=1;
				x++;
			}
			while(z%3==0){
				z/=3;
				y++;
			}
			if(x>p||y>q||z>1)fg=1;
			b[x][y]++;
		}
		if(fg){
			cout<<"No\n";
			continue;
		}
		c[p][q]=1;
		for(int i=0;i<=p;i++)
			for(int j=0;j<=q;j++)h[i][j]=i?h[i-1][j]*2:(j?h[i][j-1]*3:1);
		for(int j=q;~j;j--){
			for(int i=0;i<=p;i++){
				d[i]=(i&&d[i-1]?(d[i-1]-1)/2+1:0)+b[i][j];
				if(c[i][j]>=d[i])d[i]=0;
				else d[i]-=c[i][j];
			}
			if(d[p]>0){
				fg=1;
				break;
			}
			for(int i=p;~i;i--){
				long long x=i&&d[i-1]?(d[i-1]-1)/2+1:0;
				c[i][j]-=b[i][j]+x;
				if(i)c[i-1][j]+=x<<1;
				for(int k=1;k<=x;k++)e.push_back({h[i][j]>>1,2});
				if(j){
					c[i][j-1]+=c[i][j]*3; 
					for(int k=1;k<=c[i][j];k++)e.push_back({h[i][j]/3,3});
				}
			}
		}
		if(fg){
			cout<<"No\n";
			continue;
		}
		int len=(int)e.size();
		cout<<"Yes\n"<<len<<"\n";
		for(int i=1;i<=n;i++)st.insert({a[i],i});
		for(int i=len-1;~i;i--){
			cout<<e[i].second;
			long long y=0;
			int z=0;
			while(e[i].second--){
				auto x=*st.lower_bound({e[i].first,0});
				if(!z)z=x.second;
				y+=x.first;
				cout<<" "<<x.second; 
				st.erase(x);
			}
			st.insert({y,z});
			cout<<"\n";
		}
		st.clear();
	}
	return 0;
}
/*
2
3 1 2 3
8
1 1 1 2 2 2 3 6
*/