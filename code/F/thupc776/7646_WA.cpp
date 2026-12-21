#include <bits/stdc++.h>
using namespace std;
#define int long long
char buf[1<<21],*p1=buf,*p2=buf;
inline char gc(){
	if(p1==p2){
		p2=(p1=buf)+fread(buf,1,1<<21,stdin);
		if(p1==p2) return EOF;
	}
	return *p1++;
}
inline int read(){
	int x=0,f=1;
	char c=gc();
	while(c<'0' || c>'9'){
		if(c=='-') f=-1;
		c=gc();
	}
	while(c>='0' && c<='9'){
		x=(x<<1)+(x<<3)+(c^48);
		c=gc();
	}
	return x*f;
}
const int N=2e5+10;
int t,n,sum,p,q,w,cp,cq,a[N],u[N],v[N],e[N],h[65][65],r[N][4];
bool f;
signed main() {
	t=read();
	while(t--){
		n=read(),sum=0,f=0,p=0,q=0;
		for(int i=1;i<=n;i++) a[i]=read(),sum+=a[i];
		for(int i=1;i<=n;i++){
			if(sum%a[i]!=0){
				f=1;
				break;
			}
			w=sum/a[i],cp=0,cq=0;
			while(w%2==0) w/=2,cp++;
			while(w%3==0) w/=3,cq++;
			if(w!=1){
				f=1;
				break;
			}
			u[i]=cp,v[i]=cq,p=max(p,cp),q=max(q,cq);
		}
		if(f){
			cout<<"No\n";
			continue;
		}
		memset(h,0,sizeof(h));
		for(int i=1;i<=n;i++) e[i]=h[u[i]][v[i]],h[u[i]][v[i]]=i;
		int c=0;
		for(int s=p+q;s>=0 && !f;s--)
			for(int i=0;i<=p && !f;i++){
				int j=s-i;
				if(j<0 || j>q) continue;
				int x=h[i][j],sz=0;
				for(int k=x;k;k=e[k]) sz++;
				if(i==0 && j==0){
					if(sz!=1) f=1;
					continue;
				}
				int x2=0,x3=0;
				if(i==0){
					if(sz%3!=0){
						f=1;
						break;
					}
					x3=sz/3;
				}
				else if(j==0){
					if(sz%2!=0){
						f=1;
						break;
					}
					x2=sz/2;
				}
				else{
					x3=sz%2;
					if(x3>sz/3){
						f=1;
						break;
					}
					x2=(sz-3*x3)/2;
				}
				for(int k=0;k<x2;k++){
					int i1=h[i][j];h[i][j]=e[i1];
					int i2=h[i][j];h[i][j]=e[i2];
					if(i1>i2) swap(i1,i2);
					c++,r[c][0]=2,r[c][1]=i1,r[c][2]=i2;
					e[i1]=h[i-1][j],h[i-1][j]=i1;
				}
				for(int k=0;k<x3;k++){
					int i1=h[i][j];h[i][j]=e[i1];
					int i2=h[i][j];h[i][j]=e[i2];
					int i3=h[i][j];h[i][j]=e[i3];
					if(i1>i2) swap(i1,i2);
					if(i1>i3) swap(i1,i3);
					if(i2>i3) swap(i2,i3);
					c++,r[c][0]=3,r[c][1]=i1,r[c][2]=i2,r[c][3]=i3;
					e[i1]=h[i][j-1],h[i][j-1]=i1;
				}
			}	
				if(f || c==0){
					cout<<"No\n";
					continue;
				}
				cout<<"Yes\n"<<c<<"\n";
				for(int i=1;i<=c;i++){
					cout<<r[i][0];
					for(int j=1;j<=r[i][0];j++) cout<<" "<<r[i][j];
					cout<<"\n"; 
				}
		}
    return 0;
}