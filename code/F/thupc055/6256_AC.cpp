#include <bits/stdc++.h>
#define int long long
using namespace std;
int t;
int n,a[200005];
vector<int> buc[65][43];
vector<array<int,4> > ans;
void clear(){
	for(int i=0;i<=62;++i)
		for(int j=0;j<=40;++j) buc[i][j].clear();
	ans.clear();
}
signed main(){
	scanf("%lld",&t);
	while(t--){
		scanf("%lld",&n);
		int sa=0;
		for(int i=1;i<=n;++i) scanf("%lld",&a[i]),sa+=a[i];
		for(int i=1;i<=n;++i){
			if(sa%a[i]!=0){
				sa=-1;
				break;
			}
			a[i]=sa/a[i];
		}
		if(sa==-1){
			printf("No\n");
			continue;
		}
		for(int i=1;i<=n;++i){
			int c2=0,c3=0;
			while(a[i]%2==0) ++c2,a[i]/=2;
			while(a[i]%3==0) ++c3,a[i]/=3;
			if(a[i]>1) sa=-1;
			buc[c2][c3].push_back(i);
//			cerr<<c2<<","<<c3<<"\n";
		}
		if(sa==-1){
			printf("No\n");
			clear();
			continue;
		}
//		cerr<<"!@$#%^$%\n";
		bool flag=1;
		for(int i=62;~i;--i){
			if(i==0){
				for(int j=38;~j;--j){
					if((int)buc[i][j+1].size()%3!=0){
						flag=0;
						break;
					}
					while((int)buc[i][j+1].size()>=1){
//						cerr<<"mvl "<<i<<" "<<j+1<<"\n";
						int x=buc[i][j+1].back();buc[i][j+1].pop_back();
						int y=buc[i][j+1].back();buc[i][j+1].pop_back();
						int z=buc[i][j+1].back();buc[i][j+1].pop_back();
						if(x>y)swap(x,y);if(x>z)swap(x,z);if(y>z)swap(y,z);
						ans.push_back({3,x,y,z});
						buc[i][j].push_back(x);
					}
				}
				break;
			}
			int carry[43];
			for(int j=0;j<=38;++j){
				int cur=buc[i][j].size();
				if(j) cur-=carry[j-1]*3;
				if(cur<0) carry[j]=-cur;
				else carry[j]=cur&1;
				if(carry[j]>n){
					flag=0;
					break;
				}
			}
			if(!flag) break;
			for(int j=38;~j;--j){
				if((int)buc[i][j+1].size()<carry[j]*3){
					flag=0;
					break;
				}
				for(int k=0;k<carry[j];++k){
//					cerr<<"mvl "<<i<<" "<<j+1<<"\n";
					int x=buc[i][j+1].back();buc[i][j+1].pop_back();
					int y=buc[i][j+1].back();buc[i][j+1].pop_back();
					int z=buc[i][j+1].back();buc[i][j+1].pop_back();
					if(x>y)swap(x,y);if(x>z)swap(x,z);if(y>z)swap(y,z);
					ans.push_back({3,x,y,z});
					buc[i][j].push_back(x);
				}
			}
			if(!flag) break;
			for(int j=38;~j;--j){
				assert((int)buc[i][j].size()%2==0);
				while((int)buc[i][j].size()>=1){
//					cerr<<"mvd "<<i<<" "<<j<<"\n";
					int x=buc[i][j].back();buc[i][j].pop_back();
					int y=buc[i][j].back();buc[i][j].pop_back();
					if(x>y) swap(x,y);
					ans.push_back({2,x,y});
					buc[i-1][j].push_back(x);
				}
			}
		}
		if(!flag){
			printf("No\n");
			clear();
			continue;
		}
		assert((int)buc[0][0].size()==1);
		printf("Yes\n");
		printf("%lld\n",(int)ans.size());
		for(auto p:ans){
			if(p[0]==3) printf("%lld %lld %lld %lld\n",p[0],p[1],p[2],p[3]);
			else printf("%lld %lld %lld\n",p[0],p[1],p[2]);
		}
		clear();
	}
	return 0;
}