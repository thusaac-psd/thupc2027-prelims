#include<bits/stdc++.h>
using namespace std;
char buf[1<<23],*p1=buf,*p2=buf,obuf[1<<23],*O=obuf,*bs;
#define getchar() (p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<23,stdin),p1==p2)?EOF:*p1++)
template<class T> inline void Read(T &x){
	x=0;char c=getchar();
	while(!('0'<=c&&c<='9'))c=getchar();
	while('0'<=c&&c<='9')x=(x<<1)+(x<<3)+(c^48),c=getchar();
}
void Write(int x){
	if(x>9)Write(x/10);
	*O++=(x%10)^48;
}
inline void no(){
	O=bs;*O++='N',*O++='o',*O++='\n';
}
int T,n,mx,my,cx[200100],cy[200100],ct;
int hd[4910],tl[4910],cn[4910],v[400100],nt[400100],tot;
long long gd,sum,b,nd[70];
inline long long sl(long long x,int i){
	cx[i]=__builtin_ctzll(x);x>>=cx[i];cy[i]=0;
	while(x%3==0)cy[i]++,x/=3;
	return x;
}
inline void cln(){
	for(int i=0;i<=cx[0];i++)for(int j=0;j<=cy[0];j++){
		int p=i*70+j;hd[p]=cn[p]=0;
	}
	tot=0;
}
inline void ad(int x,int y,int z){
	int p=x*70+y,q=++tot;v[q]=z;
	if(hd[p])nt[tl[p]]=q;else hd[p]=q;
	tl[p]=q;cn[p]++;
}
inline int wr2(int x,int y){
	ct++;Write(2);*O++=' ';
	if(x>y)swap(x,y);
	Write(x);*O++=' ';Write(y);*O++='\n';return x;
}
inline int wr3(int x,int y,int z){
	ct++;int mn=min({x,y,z}),mx=max({x,y,z});
	Write(3);*O++=' ';Write(mn);*O++=' ';
	Write(x+y+z-mn-mx);*O++=' ';Write(mx);*O++='\n';return mn;
}
inline void solve(){
	bs=O;cln();Read(n);Read(b);ct=0;
	gd=sl(b,1);sum=b;mx=cx[1];my=cy[1];bool ok=1;
	for(int i=2;i<=n;i++){
		Read(b);
		if(!ok)continue;
		if(gd!=sl(b,i)){ok=0;continue;}
		sum+=b;mx=min(mx,cx[i]);my=min(my,cy[i]);
	}
	if(!ok){no();return;}
	sum/=gd;
	if(sl(sum,0)!=1){no();return;}
	for(int i=1;i<=n;i++)if(cx[i]>cx[0]||cy[i]>cy[0]){no();return;}
	cx[0]-=mx;cy[0]-=my;
	for(int i=1;i<=n;i++){
		cx[i]-=mx;cy[i]-=my;ad(cx[i],cy[i],i);
	}
	for(int i=0;i<cx[0];i++){
		for(int j=0;j<=cy[0];j++)nd[j]=0;
		for(int j=cy[0];j>=0;j--){
			int z=cn[i*70+j];
			if(nd[j]<=z){
				z-=nd[j];
				if(z&1){
					if(j==0){no();return;}
					nd[j-1]=3;
				}
			}
			else{
				if(j==0){no();return;}
				nd[j-1]=(nd[j]-z)*3;
			}
		}
		for(int j=0;j<=cy[0];j++){
			int p=i*70+j,q=hd[p],k=0,x,y,z;
			for(;k<nd[j];k+=3){
				x=v[q];q=nt[q];y=v[q];q=nt[q];z=v[q];q=nt[q];
				ad(i,j+1,wr3(x,y,z));
			}
			for(;k<cn[p];k+=2){
				x=v[q];q=nt[q];y=v[q];q=nt[q];
				ad(i+1,j,wr2(x,y));
			}
		}
	}
	for(int j=0;j<=cy[0];j++)nd[j]=0;
	nd[cy[0]]=1;
	for(int j=cy[0];j>=0;j--){
		int z=cn[cx[0]*70+j];
		if(nd[j]<=z){
			z-=nd[j];
			if(z%3!=0){
				if(j==0){no();return;}
				nd[j-1]=(3-z%3)*3;
			}
		}
		else{
			if(j==0){no();return;}
			nd[j-1]=(nd[j]-z)*3;
		}
	}
	for(int j=0;j<cy[0];j++){
		int p=cx[0]*70+j,q=hd[p];
		for(int k=0;k<nd[j];k+=3){
			int x=v[q],y,z;q=nt[q];y=v[q];q=nt[q];z=v[q];q=nt[q];
			ad(cx[0],j+1,wr3(x,y,z));
		}
	}
	if(cn[cx[0]*70+cy[0]]!=1){
		no();
		return;
	}
	char *en=O;int z=ct,l=5;
	do l++,z/=10;while(z);
	memmove(bs+l,bs,en-bs);O=bs;
	*O++='Y',*O++='e',*O++='s',*O++='\n';
	Write(ct);*O++='\n';O=en+l;
}
int main(){
	Read(T);
	while(T--)solve();
	fwrite(obuf,O-obuf,1,stdout);
	return 0;
}