#include<bits/stdc++.h>
#define int long long
//#define OI
#define lowbit(x) (x&(-x))
//6767676767676767676767
using namespace std;
int a[214514],h[70][40],op[214514][4],ne[214514],m;
int gt(int x,int y){
	if(y<0)return 0;
	if(h[x][y]!=0){
		int u=h[x][y];
		h[x][y]=ne[h[x][y]];
		return u;
	}
	int bb[3];
	bb[0]=gt(x,y-1);
	if(bb[0]==0)return 0;
	bb[1]=gt(x,y-1);
	if(bb[1]==0)return 0;
	bb[2]=gt(x,y-1);
	if(bb[2]==0)return 0;
	sort(bb,bb+3);
	op[m][0]=bb[0];
	op[m][1]=bb[1];
	op[m][2]=bb[2];
	m++;
	return bb[0];
}
int n,p,q;
signed main(){
	ios_base::sync_with_stdio(0);cin.tie(0);
	int T;cin>>T;
	while(T--){
		p=q=0;
		bool fl=true;
		memset(h,0,sizeof(h));
		m=a[0]=0;
		cin>>n;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			a[0]+=a[i];
		}
		while(a[0]%2==0)a[0]/=2,p++;
		while(a[0]%3==0)a[0]/=3,q++;
		for(int i=1;i<=n;i++){
			int x=0,y=0;
			while(a[i]%2==0)a[i]/=2,x++;
			while(a[i]%3==0)a[i]/=3,y++;
			if(a[i]!=a[0]||x>p||y>q){
				fl=false;break;
			}
			ne[i]=h[x][y];
			h[x][y]=i;
		}
		for(int x=0;(x<p)&&fl;x++){
			for(int y=q;(y>=0)&&fl;y--){
				while(h[x][y]){
					int u=gt(x,y);
					int v=gt(x,y);
					if(!v){
						fl=false;break;
					}if(u>v){
						int tmp=u;u=v;v=tmp;
					}
					op[m][0]=u;op[m][1]=v;op[m][2]=0;
					m++;
					ne[u]=h[x+1][y];h[x+1][y]=u;
				}
			}
		}
		if(!fl||!gt(p,q)){
			cout<<"No\n";continue;
		}
		cout<<"Yes\n"<<m<<'\n';
		for(int i=0;i<m;i++){
			cout<<(op[i][2]!=0?3:2);
			for(auto v:op[i]){
				if(v)cout<<' '<<v;
			}cout<<'\n';
		}
	}
	return 0;
}