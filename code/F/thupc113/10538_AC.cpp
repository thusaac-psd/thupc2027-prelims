#include<bits/stdc++.h>
using namespace std;
#define debug(...) fprintf(stderr,__VA_ARGS__)
struct FSI{
	template<typename T>
	FSI& operator >> (T&res){
		res=0;T f=1;char ch=getchar();
		while(!isdigit(ch)){if(ch=='-') f=-1;ch=getchar();}
		while(isdigit(ch)){res=(res*10)+(ch-48);ch=getchar();}
		res*=f;
		return *this;
	}
} scan;
typedef long long ll;
const int N=2e5+5,M=105;
ll f[N],cur[M];
int x[N],y[N],cnt[M][M];
typedef pair<int,int> pii;
map<pii,vector<int> > mp;
void work(){
	memset(cnt,0,sizeof(cnt)),memset(cur,0,sizeof(cur));
	int n;
	scan>>n;
	for(int i=1;i<=n;i++) scan>>f[i];
//	设 S = p * 2^a * 3^b，则所有元素都应该是 p 的倍数, 且除掉 p 之后不能再含有除 2,3 之外的因子.
//	把每个元素 val = p * 2^(a-x) * 3*(b-y)，映射到二元组 (x,y).
//	考虑一个从 (0,0) 出发向其他方向推进的过程，x 方向推一下 *2, y 方向推一下 *3.
//	先分析：因为只有一个 (0,0)，所以若第 0 列与第 0 行同时有数则无解, 否则必定舍弃空行或空列.
//	那么既然行列同时有数，维护一整行的每个二元组的次数贪心.
	ll p=0;
	for(int i=1;i<=n;i++) p+=f[i];
	int a=0,b=0;
	while(p%2==0) a++,p/=2;
	while(p%3==0) b++,p/=3;
	// debug("a = %d, b = %d\n",a,b);
	for(int i=1;i<=n;i++){
		if(f[i]%p!=0){
			puts("No");
			return;
		} else {
			x[i]=y[i]=0;
			while(f[i]%2==0) f[i]/=2,y[i]++;
			while(f[i]%3==0) f[i]/=3,x[i]++;
			if(x[i]>b||y[i]>a){
				puts("No");
				return;
			}
			x[i]=b-x[i],y[i]=a-y[i],cnt[x[i]][y[i]]++;
		}
	}
	// debug("init done\n");
	// for(int i=1;i<=n;i++){
	// 	debug("(%d, %d)\n",x[i],y[i]);
	// }
	mp.clear();
	for(int i=1;i<=n;i++){
		mp[{x[i],y[i]}].emplace_back(i);
	}
	cur[0]=1;
	vector<pii> res;
	const auto upd=[&](int i,int p,int q){
		cur[p]--;
		for(int j=p+1;j<=q;j++) cur[j]++;
		for(int j=p;j<q;j++) res.emplace_back(i+1,j+1);
		cur[q]++;
	};
	for(int i=0;i<=b;i++){
		// debug("i = %d, cur = ",i);
		// for(int j=0;j<=a;j++) debug("%lld%c",cur[j]," \n"[j==a]);
		for(int j=0;j<=a;j++) if(cnt[i][j]){
//			暴力去扣应该是对的，因为所有数据总共只有 O(n) 个点，这样是 n\log V 的。
			for(int T=1;T<=cnt[i][j];T++){
				int lst=-1;
				for(int t=j;t>=0;t--){
					if(cur[t]){
						lst=t;
						break;
					}
				}
				if(lst==-1){
					puts("No");
					return;
				} else {
					upd(i,lst,j),cur[j]--;
				}
			}
		}
		for(int j=0;j<=a;j++){
			if(cur[j]){
				for(int t=1;t<=cur[j];t++) res.emplace_back(i+1,-(j+1));
				cur[j]*=3;
			}
		}
	}
	puts("Yes");
	reverse(res.begin(),res.end());
	printf("%d\n",(int)res.size());
	// for(int i=0;i<res.size();i++){debug("(%d, %d)\n",res[i].first,res[i].second);}
	for(auto &[p,q]:res){
		int s;
		if(q<0) s=1,q=-q;
		else s=-1;
		p--,q--;
		if(s==-1){
			auto &it=mp[{p,q+1}];
			assert(it.size()>=2);
			int x=it.back();it.pop_back();
			int y=it.back();it.pop_back();
			printf("2 %d %d\n",x,y);
			mp[{p,q}].emplace_back(min(x,y));
		} else {
			auto &it=mp[{p+1,q}];
			assert(it.size()>=3);
			int x=it.back();it.pop_back();
			int y=it.back();it.pop_back();
			int z=it.back();it.pop_back();
			printf("3 %d %d %d\n",x,y,z);
			mp[{p,q}].emplace_back(min({x,y,z}));
		}
	}
	return;
}
int main(){
	int T;
	scan>>T;
	while(T--) work();
	return 0;
}