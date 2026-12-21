# include <bits/stdc++.h>

const int N=200010,INF=0x3f3f3f3f;

typedef long long ll;

inline ll read(void){
	ll res,f=1;
	char c;
	while((c=getchar())<'0'||c>'9')
		if(c=='-') f=-1;
	res=c-48;
	while((c=getchar())>='0'&&c<='9')
		res=res*10+c-48;
	return res*f;
}

int n;
ll a[N],sum;

int wx,wy;

inline bool chk(ll x){
	wx=wy=0;
	while(x%2==0) x/=2,++wx;
	while(x%3==0) x/=3,++wy;
	return x==1; 
}

std::vector <int> w[65][65];

std::vector <std::array <int,4> > ret;

ll p2[70],p3[70];

int c[65][65];

inline void move(int i,int j,int k){
//	printf("move = %d %d %d\n",i,j,k);
	
	if(k==2){
		assert(i&&w[i][j].size()>=2);
		int a,b;
		a=w[i][j].back(),w[i][j].pop_back();
		b=w[i][j].back(),w[i][j].pop_back();
		w[i-1][j].push_back(std::min(a,b));
		ret.push_back({2,a,b,0});
	}
	if(k==3){
		assert(j&&w[i][j].size()>=3);
		int a,b,c;
		a=w[i][j].back(),w[i][j].pop_back();
		b=w[i][j].back(),w[i][j].pop_back();
		c=w[i][j].back(),w[i][j].pop_back();
		w[i][j-1].push_back(std::min({a,b,c}));
		ret.push_back({3,a,b,c});
		
	}
	
	return;
}

inline bool calc(int a,int b,int c){ // making sure w[a][b] >=c
//	printf("a = %d b = %d c = %d\n",a,b,c);

	if(c>n) return false;
	if(a>62||b>62) return false;
	if(w[a][b].size()>=c) return true;
	
	for(int i=a+1;p2[i-a]<=n&&i<=62;++i){
		if(w[i][b].size()){
			int d=w[i][b].size()%p2[i-a];

//			printf("d = %d\n",d);
			
			if(d) if(!calc(i,b,w[i][b].size()+p2[i-a]-d)) return false;
			
//			printf("imhere");
			
			int k=std::min(1ll*c-w[a][b].size(),w[i][b].size()/p2[i-a]);
			
//			printf("size = %d\n",w[i][b].size());
			
			for(int j=i,pw=p2[i-a-1];j>a;--j,pw>>=1){
//				printf("lim = %d\n",pw*k);

				for(int l=0;l<pw*k;++l) move(j,b,2);
			}
			
			if(w[a][b].size()==c) return true;
		}
	}
	
//	printf("currently size = %d\n",w[a][b].size());
	
	for(int i=b+1;p3[i-b]<=n&&i<=62;++i){
		
//		printf("i = %d wsize = %d\n",i,w[a][i].size());
		
		if(w[a][i].size()){
			int d=w[a][i].size()%p3[i-b];
			if(d) if(!calc(a,i,w[a][i].size()+p3[i-b]-d)) return false;
			
//			printf("d = %d\n",d);
			
			int k=std::min(1ll*c-w[a][b].size(),w[a][i].size()/p3[i-b]);
			
//			printf("i = %d (%d,%d) = %d\n",i,a,b,k);
			
			for(int j=i,pw=p3[i-b-1];j>b;--j,pw>>=1){
				for(int l=0;l<pw*k;++l) move(a,j,3);
			}
			
			if(w[a][b].size()==c) return true;
		}
	}
	
	int k=c-w[a][b].size();
	if(!calc(a+1,b+1,k*6)) return false;
	
	for(int l=0;l<k*6;++l) move(a+1,b+1,3);
	for(int l=0;l<k*2;++l) move(a+1,b,2);
	
//	printf("a = %d b = %d c = %d ended\n",a,b,c);
	
	return true;
	
}

inline void solve(void){
	n=read(); ret.clear(); sum=0;
	for(int i=1;i<=n;++i) a[i]=read(),sum+=a[i];
	
	for(int i=0;i<=64;++i) for(int j=0;j<=64;++j) w[i][j].clear();
	
//	puts("hello");
	
	for(int i=1;i<=n;++i){
		if(sum%a[i]||!chk(sum/a[i])){
			puts("No"); return;
		}
		w[wx][wy].push_back(i);
	}
	
	if(calc(0,0,1)){
		puts("Yes"); printf("%d\n",(int)ret.size());
		for(auto v:ret){
			printf("%d ",v[0]);
			for(int i=1;i<=v[0];++i) printf("%d ",v[i]); puts("");
		}
	}else puts("No");
	
	return;
}

int main(void){
	p2[0]=p3[0]=1;
	for(int i=1;i<=64;++i) p2[i]=p2[i-1]*2,p3[i]=p3[i-1]*3;
	
	int T=read();
	while(T--) solve();

	return 0;
}
