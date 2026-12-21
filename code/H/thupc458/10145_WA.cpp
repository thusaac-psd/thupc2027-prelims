#include<bits/stdc++.h>
#define i128 __int128_t
#define u64 unsigned long long
#define ll long long
#define pii pair<ll ,ll >

using namespace std;
constexpr ll N=2000000+5,INF=1e18,mod=1e9+7,B=333;
constexpr int lgn=19;
#define int ll
namespace IO{
    char buf[1<<20],*p1=buf,*p2=buf;
    inline char gc(){return p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<20,stdin),p1==p2)?EOF:*p1++;}
    inline void read(int &x){
        x=0;char c=gc();
        while(c<'0'||c>'9')c=gc();
        while(c>='0'&&c<='9')x=x*10+(c-'0'),c=gc();
    }
    char obuf[1<<20];int p3=0;
    inline void flush(){fwrite(obuf,1,p3,stdout);p3=0;}
    inline void write(int x,bool tag){
        if(x<0){
            obuf[p3++]='-';
            x=-x;
        }
        int stk[25],top=0;
        if(x==0)stk[++top]=0;
        while(x)stk[++top]=x%10,x/=10;
        while(top)obuf[p3++]=stk[top--]+'0';
        if(tag)obuf[p3++]='\n';
        else obuf[p3++]=' ';
        if(p3>=(1<<19))flush();
    }
}

using IO::read;
using IO::write;
int n,root;
int arr[N];
vector<int >ve[N];
pii f[N];
int ans=0;

void dfs(int x,int fa){
    int maxx1=0,maxx2=0,sum1=0,sum2=0;
    for(auto i:ve[x]){
        if(i!=fa){
            dfs(i,x);
            maxx1=max(maxx1,f[i].first);
            maxx2=max(maxx2,f[i].second);
            sum1+=f[i].first;
            sum2+=f[i].second;
        }
    }

    int res1=sum1-maxx1;
    int res2=sum2-maxx2;
    if(arr[x]>=0){
        if(arr[x]>=maxx1){
			for(auto i:ve[x]){
                if(i!=fa){
                    f[i].first=0;
                }
            }
			f[x].first=arr[x];
            if(maxx2<=sum2-maxx2){
				for(auto i:ve[x]){
                    if(i!=fa){
                        f[i].second=0;
                    }
                }
				f[x].second=maxx2;
                f[x].first=arr[x]+maxx2;
			}
		}
		else{
			if((maxx1-arr[x])<=sum1-maxx1){
				for(auto i:ve[x]){
                    if(i!=fa){
                        f[i].first=0;
                    }
                }
				f[x].first=maxx1;
                f[x].second=maxx1-arr[x];
				if(max(maxx2-f[x].second,0ll)+max(arr[x]+maxx2-f[x].first,0ll)<=sum2-maxx2){
				    for(auto i:ve[x]){
                        if(i!=fa){
                            f[i].second=0;
                        }
                    }
				    f[x].second=max(maxx2,f[x].second);
                    f[x].first=max(arr[x]+maxx2,f[x].first);
			    }
			}
            else{
				if(arr[x]+maxx2<=sum2-maxx2){
					for(auto i:ve[x]){
                        if(i!=fa){
                            f[i].second=0;
                        }
                    }
					f[x].second=maxx2;
					f[x].first=arr[x]+maxx2;
				}
			}
		}
 
	}
    else{
		arr[x]*=-1;
		if(arr[x]>=maxx2){
			for(auto i:ve[x]){
                if(i!=fa){
                    f[i].second=0;
                }
            }
			f[x].second=arr[x];
            if(maxx1<=sum1-maxx1){
				for(auto i:ve[x]){
                    if(i!=fa){
                        f[i].first=0;
                    }
                }
				f[x].first=maxx1;
                f[x].second=arr[x]+maxx1;
			}
		}
		else{
			if((maxx2-arr[x])<=sum2-maxx2){
				for(auto i:ve[x]){
                    if(i!=fa){
                        f[i].second=0;
                    }
                }
				f[x].second=maxx2;
                f[x].first=maxx2-arr[x];
				if(max(maxx1-f[x].first,0ll)+max(arr[x]+maxx1-f[x].second,0ll)<=sum2-maxx2){
				    for(auto i:ve[x]){
                        if(i!=fa){
                            f[i].first=0;
                        }
                    }
				    f[x].first=max(maxx1,f[x].first);
                    f[x].second=max(arr[x]+maxx1,f[x].second);
			    }
			}
            else{
				if(arr[x]+maxx1<=sum1-maxx1){
					for(auto i:ve[x]){
                        if(i!=fa){
                            f[i].first=0;
                        }
                    }
					f[x].first=maxx1;
					f[x].second=arr[x]+maxx1;
				}
			}
		}
	}
}
void sol(){
    cin>>n;
    ans=0;
    for(int i=1;i<=n;++i){
        ve[i].clear();
        cin>>arr[i];
        f[i]={0,0};
    }
    for(int i=1;i<n;++i){
        int a,b;
        cin>>a>>b;
        ve[a].push_back(b);
        ve[b].push_back(a);
    }
    if(n==1){
        cout<<abs(arr[1])<<'\n';
        return ;
    }
    if(n==2){
        if((arr[1]>=0&&arr[2]>=0)||(arr[1]<=0&&arr[2]<=0)){
            cout<<max(abs(arr[1]),abs(arr[2]))<<'\n';
        }
        else{
            cout<<abs(abs(arr[1])+abs(arr[2]))<<'\n';
        }
        return ;
    }
    for(int i=1;i<=n;++i){
        if(ve[i].size()>=2){
            root=i;
        }
    }
    dfs(root,0);
	for(int i=1;i<=n;++i){
        ans+=f[i].first+f[i].second;
    }
    cout<<ans<<'\n';

}

#undef int
signed main(){
    //freopen(".in","r",stdin);
    //freopen("large.03.in","r",stdin);
    //freopen(".out","w",stdout);
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);

    ll c;
    ll T=1;
    //cin>>c;
    cin>>T;
    while(T--){
        sol();
    }
    return 0;
}