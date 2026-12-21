#include<bits/stdc++.h>
using namespace std;
#define mod 1000000007
#define int long long
int read(){
	int a=0,f=1;
	char c=getchar();
	while(c<'0'||c>'9'){
		if(c=='-'){
			f=-1;
		}
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		a=(a<<1)+(a<<3)+(c-'0');
		c=getchar();
	}
	return a*f;
}
void write(int x){
	if(x<0){
		putchar('-');
		x=-x;
	}
	if(x>9){
		write(x/10);
	}
	putchar(x%10+'0');
}

int n,ans;
int a[2000005];
vector<int> s[2000005];
int f1[2000005],f2[2000005]; 

void dfs(int x,int fa){
	ans+=abs(a[x]);
	for(int i=0;i<s[x].size();i++){
		int to=s[x][i]; 
		if(to==fa) continue;
		dfs(to,x); 
		if(a[x]*a[to]>0){
			ans-=min(abs(a[x]),abs(a[to]));
		}
	}
	
}

int Exgcd(int a,int b,int c,int &x,int &y){
	if(b==0){ x=1; y=0; return x; }
	int res=Exgcd(b,a%b,c,y,x);
	y=y-(a/b)*x;
	return res;
} 

bool ck(pair<int,int> t,pair<int,int> x,pair<int,int> y){
//	cout<<t.first<<" "<<t.second<<" "<<x.first<<" "<<x.second<<" "<<y.first<<" "<<y.second<<endl;
	if(x.first*y.second==x.second*y.first){
//		cout<<"!!"<<endl;
		if(x.first*t.second!=x.second*t.first) return 0;
		if(x.first<0) x.first==-x.first;
		if(y.first<0) y.first==-y.first;
		if(t.first<0) t.first==-t.first;
//		cout<<"?"<<t.first%__gcd(x.first,y.first)<<endl;
		return t.first%__gcd(x.first,y.first)==0;
	}else{
		int g=x.first*y.second-x.second*y.first; 
		if(g<0) g=-g; 
		return (t.first*y.second-t.second*y.first)%g==0 && (t.first*x.second-t.second*x.first)%g==0; 
	}
}

signed main(){
	int T=read(); 
	while(T--){
		int x1=read(); int y1=read(); int x2=read();int y2=read(); 
		int x3=read(); int y3=read();
		int tx1=read(); int ty1=read(); 
		int tx2=read(); int ty2=read(); 
		int tx3=read(); int ty3=read();
		if(ck({tx1-x1,ty1-y1},{x2+x3-2*x1,y2+y3-2*y1},{2*x3-x2-x1,2*y3-y2-y1})&&
		ck({tx2-x2,ty2-y2},{x1+x3-2*x2,y1+y3-2*y2},{2*x3-x2-x1,2*y3-y2-y1})&&
		ck({tx3-x3,ty3-y3},{x2+x1-2*x3,y2+y1-2*y3},{2*x2-x3-x1,2*y2-y3-y1})
		){
			printf("Yes\n");
		}else{
			printf("No\n");
		}
	}
	
	
	return 0;
}
