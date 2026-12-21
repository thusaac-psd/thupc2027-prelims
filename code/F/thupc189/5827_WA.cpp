#include<bits/stdc++.h>
using namespace std;

int T,n;
long long a[200010];
long long b[100][100],tmp[100];
vector<int> V[100][100];
struct Data{
	int o,a,b,c;
};
vector<Data> ans;

long long GCD(long long x,long long y){
	if(x%y==0) return y;
	return GCD(y,x%y);
}
void Clear(){
	ans.clear();
	for(int i=0;i<=70;++i){
		for(int j=0;j<=40;++j){
			b[i][j]=0;
			V[i][j].clear();
		}
	}
	return;
}

int main()
{
	// freopen("1.in","r",stdin);
	// freopen("1.out","w",stdout);

	scanf("%d",&T);
	while(T--){
		scanf("%d",&n);
		long long G=0;
		for(int i=1;i<=n;++i){
			scanf("%lld",&a[i]);
			if(i==1) G=a[i];
			else G=GCD(G,a[i]);
		}

		long long sum=0;
		int flag=1;
		for(int i=1;i<=n;++i) a[i]/=G,sum+=a[i];
		long long x=sum,N2=0,N3=0;
		while(x%2==0) x/=2,++N2;
		while(x%3==0) x/=3,++N3;

		for(int i=1;i<=n;++i){
			a[i]/=G,sum+=a[i];
			long long x=a[i],cnt2=0,cnt3=0;
			while(x%2==0) x/=2,++cnt2;
			while(x%3==0) x/=3,++cnt3;
			if(x>1) flag=0;
			if(cnt2>N2||cnt3>N3) flag=0;
			V[cnt2][cnt3].push_back(i);
			++b[cnt2][cnt3];
		}
		
		// for(int i=0;i<=N2;++i){
		// 	for(int j=0;j<=N3;++j){
		// 		printf("%lld ",b[i][j]);
		// 	}
		// 	printf("\n");
		// }
		// printf("\n");

		if(!flag){
			printf("No\n");
			Clear();
			continue;
		}

		for(int i=0;i<N2;++i){
			long long val=0;
			for(int j=N3;j>=0;--j) tmp[j]=0;
			for(int j=N3;j>=0;--j){
				if(b[i][j]>=val){
					while(b[i][j]>=val+2){
						b[i][j]-=2;
						b[i+1][j]++;
						int B=V[i][j].back();
						V[i][j].pop_back();
						int A=V[i][j].back();
						V[i][j].pop_back();
						if(A>B) swap(A,B);
						ans.push_back({2,A,B,0});
						V[i+1][j].push_back(A);
					}
					val=b[i][j]-val;
					tmp[j]=val;
				}
				else val-=b[i][j];
				val=val*3;
			}
			if(val) flag=0;
			// for(int i=0;i<=N2;++i){
			// 	for(int j=0;j<=N3;++j){
			// 		printf("%lld ",b[i][j]);
			// 	}
			// 	printf("\n");
			// }
			// printf("\n");
			for(int j=0;j<=N3;++j){
				if(tmp[j]){
					b[i][j]-=2;
					b[i+1][j]++;
					int B=V[i][j].back();
					V[i][j].pop_back();
					int A=V[i][j].back();
					V[i][j].pop_back();
					if(A>B) swap(A,B);
					ans.push_back({2,A,B,0});
					V[i+1][j].push_back(A);
				}
				while(b[i][j]>=3){
					b[i][j]-=3;
					b[i][j+1]++;
					int A=V[i][j].back();
					V[i][j].pop_back();
					int B=V[i][j].back();
					V[i][j].pop_back();
					int C=V[i][j].back();
					V[i][j].pop_back();
					if(A>B) swap(A,B);
					if(A>C) swap(A,C);
					if(B>C) swap(B,C);
					ans.push_back({3,A,B,C});
					V[i][j+1].push_back(A);
				}
				if(b[i][j]) flag=0;
			}
			// for(int i=0;i<=N2;++i){
			// 	for(int j=0;j<=N3;++j){
			// 		printf("%lld ",b[i][j]);
			// 	}
			// 	printf("\n");
			// }
			// printf("\n");
		}
		int i=N2;
		for(int j=0;j<N3;++j){
			while(b[i][j]>=3){
				b[i][j]-=3;
				b[i][j+1]++;
				int A=V[i][j].back();
				V[i][j].pop_back();
				int B=V[i][j].back();
				V[i][j].pop_back();
				int C=V[i][j].back();
				V[i][j].pop_back();
				if(A>B) swap(A,B);
				if(A>C) swap(A,C);
				if(B>C) swap(B,C);
				ans.push_back({3,A,B,C});
				V[i][j+1].push_back(A);
			}
			if(b[i][j]) flag=0;
		}

		if(!flag){
			printf("No\n");
			Clear();
			continue;
		}
		printf("Yes\n");
		printf("%d\n",(int)ans.size());
		for(auto v:ans){
			if(v.o==2) printf("%d %d %d\n",v.o,v.a,v.b);
			else printf("%d %d %d %d\n",v.o,v.a,v.b,v.c);
		}
	}

	return 0;
}