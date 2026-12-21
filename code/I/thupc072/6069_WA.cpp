#include<bits/stdc++.h>
using namespace std;
#define pii pair<long long,long long>
#define X first
#define Y second

int t;
pii p1,p2,p3;
pii q1,q2,q3;

pii rd(){
	pii rt={0,0};
	cin>>rt.X>>rt.Y;
	return rt;
}

pii vec(pii A,pii B){
	return {B.X-A.X,B.Y-A.Y};
}

int eq(pii A,pii B,int o){
	B.X*=o;
	B.Y*=o;
	if(A==B){
		return 1;
	}
	return 0;
}

//https://www.luogu.com.cn/paste/ttxtmgse
int n;
long double a[105][105];
long double eps=1e-10;

bool gss(){
	int p;
	for(int i=1;i<=n;++i){
		p=i;
		while(p<=n && fabs(a[p][i])<eps){
			++p;
		}
		if(p>n){
			return 0;
		}
		if(p!=i){
			for(int j=1;j<=n+1;++j){
				swap(a[p][j],a[i][j]);
			}
		}
		double t=a[i][i];
		for(int j=1;j<=n+1;++j){
			a[i][j]/=t;
		}
		for(int j=1;j<=n;++j){
			if(j!=i){
				t=a[j][i];
				for(int k=1;k<=n+1;++k){
					a[j][k]-=t*a[i][k];
				}
			}
		}
	}
	return 1;
}

int solve(){
	pii A=vec(p1,p2),B=vec(p1,p3);
	pii K={A.X-B.X,A.Y-B.Y};
	int f1=0,f2=0;
	if(eq(vec(q1,q2),A,1)==1){
		f1=1;
	}
	if(eq(vec(q1,q2),B,-1)==1){
		f1=1;
	}
	if(eq(vec(q1,q2),K,-1)==1){
		f1=1;
	}
	if(eq(vec(q1,q3),A,-1)==1){
		f2=1;
	}
	if(eq(vec(q1,q3),B,1)==1){
		f2=1;
	}
	if(eq(vec(q1,q3),K,1)==1){
		f2=1;
	}
	if(f1==0 || f2==0){
		return 0;
	}
	if(eq(vec(q1,q2),vec(q1,q3),-1)==1){
		return 0;
	}
	pii C={A.X+B.X,A.Y+B.Y};
	pii D={A.X*2-B.X,A.Y*2-B.Y};
	pii gl=vec(p1,q1);
	n=2;
	a[1][1]=C.X;
	a[1][2]=D.X;
	a[1][3]=gl.X;
	a[2][1]=C.Y;
	a[2][2]=D.Y;
	a[2][3]=gl.Y;
	gss();
	long long s=round(a[1][3]),t=round(a[2][3]);
	return (C.X*s+D.X*t==gl.X && C.Y*s+D.Y*t==gl.Y);
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>t;
	while(t--){
		p1=rd();
		p2=rd();
		p3=rd();
		q1=rd();
		q2=rd();
		q3=rd();
		if(solve()==0){
			cout<<"No\n";
		}
		else{
			cout<<"Yes\n";
		}
	}
	return 0;
}