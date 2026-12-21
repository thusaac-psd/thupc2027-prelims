#include<bits/stdc++.h>
#define OPT __attribute__((optimize("Ofast,unroll-loops"),target("arch=sapphirerapids,prefer-vector-width=512")))
#pragma GCC optimize("Ofast,no-stack-protector")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,tune=native")
#pragma GCC optimize("Ofast,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
using namespace std;
namespace file_read{
    namespace input_file_io{
        char ib[1<<25],*ip1=ib,*ip2=ib;
        inline char gc(){
            return (ip1==ip2&&(ip2=(ip1=ib)+fread(ib,1,1<<24,stdin)),ip1==ip2?EOF:*ip1++);
        }
        inline int read(){
            int x=0;
            char c=gc();
            while(c<'0'||c>'9')c=gc();
            while(c>='0'&&c<='9'){
                x=(x<<3)+(x<<1)+(c^'0');
                c=gc();
            }
            return x;
        }
    };
    namespace output_file_io{
        char ob[1<<25],*op=ob;
        inline void pc(char c){
            *op++=c;
        }
        void write(int x){
            if(x<0){
                pc('-');
                x=-x;
            }
            if(x==0)pc('0');
            static int number_stack[40];
            int total_count=0;
            while(x)number_stack[++total_count]=x%10,x/=10;
            while(total_count){
                pc(number_stack[total_count]+'0');
                --total_count;
            }
        }
        inline void final_write(){
            fwrite(ob,op-ob,1,stdout);
    	}
    };
	using namespace input_file_io;
	using namespace output_file_io;
};
using namespace file_read;
const int N=4000005;
int n,p[N],s[N],a[N];
int rev[1<<21],an[N];
int v1[1<<22],d1[1<<22],d2[1<<22],vt=0;
const int T1=5;
int wc[15],wh[1<<11],w1[1<<T1],w2[1<<(11-T1)];
int a1[1<<T1][N],hd[1<<T1],nxt[N],vv1[N],vv2[N];
struct n_t{
	int a,b;
};//std::vector<n_t> tt1[128];
int main(){
	int T=read();
	while(T--){
		n=read();
		for(int i=1;i<=n;++i)p[i]=read(),a[i]=p[i]-i;
		for(int i=1;i<=n;++i)s[i]=s[i-1]+(p[i]==i);
		int km=0;
		while((1<<(km+1))<=n)++km;
		int ans=s[n];
		//0:0
		//01:01
		for(int t=km;t>=2;--t){
			int fl=0;
			for(int i=1;i<=n-(1<<t)+1;++i){
				int he=s[i-1]+s[n]-s[i+(1<<t)-1];
				if(ans<he+(1<<t))fl=1;
			}
			if(!fl)continue;
			rev[0]=0;
			for(int z=1;z<=t;++z){
				#pragma GCC unroll 16
				for(int i=0;i<(1<<(z-1));++i){
					rev[i+(1<<(z-1))]=rev[i]|(1<<(t-z));
				}
			}
			++vt;
			int t0=t/2;
		//	#pragma GCC unroll 16
			//#pragma GCC unroll 16
			for(int i=0;i<(1<<t);++i){
				int r=rev[i]-i+(1<<t);
				if(v1[r]!=vt){
					v1[r]=vt;
					d1[r]=i;d2[r]=0;
					for(int j=0;j<t0;++j)if(!(i>>j&1)&&!(i>>(t-j-1)&1)){
						d2[r]|=1<<j;
					}
				}
			}
			for(int i=1;i<=n-(1<<t)+1;++i)an[i]=0;
			for(int i=0;i<t0;++i)wc[i]=(1<<i)+(i==t-i-1?0:(1<<(t-i-1)));
			wh[0]=0;
			for(int S=1;S<(1<<t0);++S){
				int c=__builtin_ctz(S);
				wh[S]=wh[S^(1<<c)]+wc[c];
			}
			int t1=t0/2,t2=t0-t1;
			for(int S=0;S<(1<<t1);++S)w1[S]=wh[S];
			for(int S=0;S<(1<<t2);++S)w2[S]=wh[S<<t1];
			for(int S=0;S<(1<<t1);++S){
				memset(a1[S],0,sizeof(int)*(n+1));
			}
			for(int S=0;S<(1<<t2);++S){
//				tt1[S].clear();
				hd[S]=0;
			}
			for(int i=1;i<=n;++i){
				int r=a[i]+(1<<t);
				if(r<0||r>(2<<t)||v1[r]!=vt)continue;
				int j=i-d1[r];
				if(j<0)continue;
				int S=d2[r];
				int S2=(S>>t1),S1=(S&((1<<t1)-1));
				nxt[i]=hd[S2];hd[S2]=i;
				vv1[i]=j;vv2[i]=S1;
//				tt1[S2].emplace_back((n_t){j,S1});
//				for(int T=S2;;T=S2&(T-1)){
//					int x=j-w2[T];
//					if(x>0)++a1[S1][x];
//					if(T==0) break;
//				}
			}

			int aaa[60];
			for(int S2=0;S2<(1<<t2);S2++) {
				int cc=0;
				for(int T=S2;;T=S2&(T-1)){
					aaa[++cc]=w2[T];
				//	printf("%d\n",cc);
					if(T==0) break;
				}
				std::sort(aaa+1,aaa+cc+1);
				for(int i=hd[S2];i;i=nxt[i]) {
					int aa=vv1[i],bb=vv2[i];
					int l=0,r=cc,mm;
					while(l<r) {
						mm=(l+r+1)/2;
						if(aaa[mm]<aa) l=mm;else r=mm-1;
					}
					#pragma GCC unroll 16
					for(int k2=1;k2<=l;k2++) a1[bb][aa-aaa[k2]]++;
				}
//					int x=j-w2[T];
//					if(x>0)++a1[S1][x];
				//}
			}
//			continue;

			for(int z=t1-1;z>=0;--z){
				int w=wc[z];
				for(int S=(1<<z);S<(1<<(z+1));++S){
					int S2=S^(1<<z);
					#pragma GCC unroll 16
					for(int i=1;i<=w-1;++i)a1[S2][i]+=a1[S][i];
					#pragma GCC unroll 16
					for(int i=w;i<=n;++i)a1[S2][i-w]+=a1[S][i],a1[S2][i]+=a1[S][i];
				}
			}
			if(t%2){
				int w=(1<<t0);
				for(int i=w+1;i<=n;++i){
					a1[0][i-w]+=a1[0][i];
				}
			}
			for(int i=1;i<=n-(1<<t)+1;++i){
				int he=s[i-1]+s[n]-s[i+(1<<t)-1];
				he+=a1[0][i];
				ans=max(ans,he);
			}
		}
		printf("%d\n",ans);
	}
	return 0;
}