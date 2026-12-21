#include<bits/stdc++.h>
using namespace std;
namespace MySpace{
    #define lowbit(x) (x&(-x))
    #define sqrt sqrtl
    #define whileu(p) while (p--)
    #define forl(a,b,c) for (auto a=b;a<=c;a=a+1)
    inline void read() {}
    template <typename T, typename... R>
    inline void read(T &x,R &... oth){
        x=0;T f=1;
        char c=getchar();
        while(c<'0' || c>'9') {
            if(c=='-') f=-1;
            c=getchar();
        }
        while(c>='0' && c<='9') x=(x<<1)+(x<<3)+(c&15),c=getchar();
        x*=f;
        read(oth...);
        return;
    }
    template<typename T>
    T qpow(T a,T n,T p){
        T res=1;a%=p;
        while (n){
            if (n&1) res=1ll*res*a%p;
            a=1ll*a*a%p;
            n>>=1;
        }
        return res;
    }
    template<typename T>
    T gcd(T a,T b){return (b>0?gcd(b,a%b):a);}
    template<typename T>
    T exgcd(T a,T b,T& x,T& y){
        if (b<=0ll){
            x=1ll,y=0ll;
            return a;
        }
        T d=exgcd(b,a%b,y,x);
        y-=(a/b)*x;
        return d;
    }
}
using namespace MySpace;
#define int long long
const int maxn=2e5+5;
int T,n;
int a[maxn];
vector<int> vec[62][40];
int up[40];
struct op{int d,x,y,z;};
vector<op> ans;
signed main(){
	read(T);
	while(T--){
		read(n);
		int sum=0;
		for (int i=1;i<=n;i++){
			read(a[i]);
			sum+=a[i];
		}
		int g=sum,X=0,Y=0;
		while (g%2==0) g/=2,X++;
		while (g%3==0) g/=3,Y++;
		for (int p=0;p<=X;p++)
			for (int q=0;q<=Y;q++)
				vec[p][q].clear();
		bool ok=1;
		for (int i=1;i<=n;i++){
			if (a[i]%g!=0){
				ok=0;
				break;
			}
			int v=a[i]/g,p=0,q=0;
			while (v%2==0) v/=2,p++;
			while (v%3==0) v/=3,q++;
			if (v!=1 || p>X || q>Y){
				ok=0;
				break;
			}
			vec[p][q].push_back(i);
		}
		if (!ok){
			printf("No\n");
			continue;
		}
		ans.clear();
		for (int p=0;p<X && ok;p++){
			int need=0;
			for (int q=Y;q>=0;q--){
				int cur=vec[p][q].size();
				if (cur>=need){
					int rem=cur-need;
					if (rem&1){
						if (q==0){
							ok=0;
							break;
						}
						up[q-1]=1;
						need=3;
					}
					else{
						if (q>0) up[q-1]=0;
						need=0;
					}
				}
				else{
					int def=need-cur;
					if (q==0 || def>n/3){
						ok=0;
						break;
					}
					up[q-1]=def;
					need=def*3;
				}
			}
			if (!ok) break;
			for (int q=0;q<=Y;q++){
				if (q<Y){
					for (int t=0;t<up[q];t++){
						int x=vec[p][q].back();vec[p][q].pop_back();
						int y=vec[p][q].back();vec[p][q].pop_back();
						int z=vec[p][q].back();vec[p][q].pop_back();
						ans.push_back({3,x,y,z});
						vec[p][q+1].push_back(min({x,y,z}));
					}
				}
				while (!vec[p][q].empty()){
					int x=vec[p][q].back();vec[p][q].pop_back();
					int y=vec[p][q].back();vec[p][q].pop_back();
					ans.push_back({2,x,y,0});
					vec[p+1][q].push_back(min(x,y));
				}
			}
		}
		if (!ok){
			printf("No\n");
			continue;
		}
		for (int q=0;q<Y;q++){
			if (vec[X][q].size()%3!=0){
				ok=0;
				break;
			}
			while (!vec[X][q].empty()){
				int x=vec[X][q].back();vec[X][q].pop_back();
				int y=vec[X][q].back();vec[X][q].pop_back();
				int z=vec[X][q].back();vec[X][q].pop_back();
				ans.push_back({3,x,y,z});
				vec[X][q+1].push_back(min({x,y,z}));
			}
		}
		if (!ok || vec[X][Y].size()!=1){
			printf("No\n");
			continue;
		}
		printf("Yes\n%lld\n",(int)ans.size());
		for (auto i:ans){
			if (i.d==2) printf("2 %lld %lld\n",i.x,i.y);
			else printf("3 %lld %lld %lld\n",i.x,i.y,i.z);
		}
	}
	return 0;
}