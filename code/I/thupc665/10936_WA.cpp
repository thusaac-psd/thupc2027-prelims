#include<bits/stdc++.h>
#define int long long
#define i128  __int128
#define pii pair<int,int>
#define INF 0x3f3f3f3f3f 
#define Candydoge "Something Bad"
#define chemjunyu using
#define yuanyuanSYX26 namespace
#define wxr std;
chemjunyu yuanyuanSYX26 wxr;

struct mat{
	i128 a[3][3];
	mat(){
		memset(a,0,sizeof a);
	}
};
mat P,Q,M[3],W[6];
pii p[3],q[3];

mat mul(mat x,mat y){
	mat z;
	for(int i=0;i<3;i++){
		for(int j=0;j<3;j++){
			i128 s=0;
			for(int k=0;k<3;k++)s+=x.a[i][k]*y.a[i][k];
			z.a[i][j]=s;
		}
	}return z;
}

i128 det(mat x){
	return x.a[0][0]*(x.a[1][1]*x.a[2][2]-x.a[1][2]*x.a[2][1])
	-x.a[0][1]*(x.a[1][0]*x.a[2][2]-x.a[1][2]*x.a[2][0])
	+x.a[0][2]*(x.a[1][0]*x.a[2][1]-x.a[1][1]*x.a[2][0]);
}

void init(){
	mat e;
	for(int i=0;i<3;i++){
		e.a[i][i]=1;
	}for(int i=0;i<3;i++){
		M[i]=e;
		for(int k=0;k<3;k++){
			M[i].a[i][k]=(k==i ? -1 : 1);
		}
	}
	W[0]=e;
	W[1]=M[0];
	W[2]=M[1];
	W[3]=mul(M[0],M[1]);
	W[4]=mul(M[1],M[0]);
	W[5]=mul(W[3],M[0]);
}

bool sol(i128 b[3],i128 r[3]){
	i128 d=det(P);
	if(!d)return 0;
	for(int j=0;j<3;j++){
		mat t=P;
		for(int k=0;k<3;k++){
			t.a[j][k]=b[k];
		}i128 x=det(t);
		if(x%d)return 0;
		r[j]=x/d;
	}return 1;
}

bool chk(){
	for(int i=0;i<3;i++){
		P.a[i][0]=p[i].first,P.a[i][1]=p[i].second,P.a[i][2]=1;
		Q.a[i][0]=q[i].first,Q.a[i][1]=q[i].second,Q.a[i][2]=1;
		
	}
	if(!det(P)){
		return 0;
	}
	for(int t=0;t<6;t++){
		mat wp=mul(W[t],P),r;
		for(int i=0;i<3;i++){
			for(int j=0;j<3;j++){
				r.a[i][j]=Q.a[i][j]-wp.a[i][j];
			}
		}bool f=1;
		for(int i=1;i<3 && f;i++){
			for(int j=0;j<3;j++){
				if(r.a[i][j]!=r.a[0][j]){
					f=0;
					break;
				}
			}
		}
		if(!f)continue;
		i128 v[3];
		if(!sol(r.a[0],v))continue;
		if(v[0]+v[1]+v[2])continue;
		if((v[0]-v[1])%3 || (v[1]-v[2])%3)continue;
		return 1;
		
	}return 0;
}

signed main(){
	ios::sync_with_stdio(false);cin.tie(0);
	
	int T;
	cin>>T;
	while(T--){
        init();
		for(int i=0;i<3;i++)
			cin>>p[i].first>>p[i].second;
		for(int i=0;i<3;i++)
			cin>>q[i].first>>q[i].second;
		cout<<(chk() ? "YES\n" : "NO\n");
	}
	
	
	
	
	
	return 0;
}