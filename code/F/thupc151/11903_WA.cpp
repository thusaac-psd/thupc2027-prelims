#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
ll n,a[200009],sum,g,cnt,q2[109],q3[109],timer;
ll cntt[65][45],s,bs;
int dpx[65][45][10],dpy[65][45][10];
set<int> st[65][45];
bool okx(int a,int b,int v) {
	return v>=0&&dpx[a][b][v%6]>=v;
}
bool oky(int a,int b,int v) {
	return v>=0&&dpy[a][b][v%6]>=v;
}
bool p(int a,int b,int nd,int &xl,int &yd) {
	if(!a&&!b) {
		xl=yd=0;
		return nd==0;
	}
	if(a==0) {
		xl=0;
		yd=nd;
		return yd>=0&&oky(0,b-1,yd);
	}
	if(b==0) {
		yd=0;
		xl=nd;
		return xl>=0&&okx(a-1,0,xl);
	}
	for(int c1=0; c1<6; c1++) {
		if(dpx[a-1][b][c1]==-1) continue;
		int c2=(nd-c1+6)%6;
		if(dpy[a][b-1][c2]==-1) continue;
		int ll=max(c1,nd-dpy[a][b-1][c2]);
		int hh=min(dpx[a-1][b][c1],nd-c2);
		if(ll>hh) continue;
		int x=ll+(c1-ll%6+6)%6;
		if(x<=hh) {
			xl=x;
			yd=nd-x;
			return true;
		}
	}
	return false;
}
void solve() {
	memset(dpx,0,sizeof(dpx));
	memset(dpy,0,sizeof(dpy));
	sum=0;
	g=0;
	cin>>n;
	for(int i=0; i<=63; i++) {
		for(int j=0; j<=43; j++) {
			cntt[i][j]=0;
		}
	}
	for(int i=1; i<=n; i++) {
		cin>>a[i];
		g=__gcd(g,a[i]);
		sum+=a[i];
	}
	for(int i=1; i<=n; i++) {
		a[i]/=g;
	}
	sum/=g;
	ll tmp=0;
	for(int i=1; i<=n; i++) {
		tmp=a[i];
		int a=0,b=0;
		while(tmp%2==0) tmp/=2,a++;
		while(tmp%3==0) tmp/=3,b++;
		if(tmp!=1) {
			cout<<"No"<<"\n";
			return ;
		}
		cntt[a][b]++;
		st[a][b].insert(i);
	}
	tmp=sum;
	int A=0,B=0;
	while(tmp%2==0) tmp/=2,A++;
	while(tmp%3==0) tmp/=3,B++;
	if(tmp!=1) {
		cout<<"No"<<"\n";
		return ;
	}
	//sort(a+1,a+n+1);
	for(int i=0; i<6; i++) {
		for(int j=0; j<=A; j++) {
			for(int k=0; k<=B; k++) {
				dpx[j][k][i]=dpy[j][k][i]=-1;
			}
		}
	}
	for(int i=0; i<=A; i++) {
		for(int j=0; j<=B; j++) {
			int md[6],ml[6];
			if(!i) {
				for(int k=0; k<6; k++) {
					ml[k]=-1;
				}
				ml[0]=0;
			} else {
				for(int k=0; k<6; k++) {
					md[k]=dpy[i][j-1][k];
				}
			}
			int lr[6],hr[6],add=cntt[i][j];
			for(int k=0; k<6; k++) {
				lr[k]=0x3f3f3f3f;
				hr[k]=-0x3f3f3f3f;
			}
			for(int c1=0; c1<6; c1++) {
				if(ml[c1]==-1) continue;
				for(int c2=0; c2<6; c2++) {
					if(md[c2]==-1) continue;
					int tmp1=(c1+c2)%6;
					lr[tmp1]=min(lr[tmp1],c1+c2+add);
					hr[tmp1]=max(hr[tmp1],ml[c1]+md[c2]+add);
				}
			}
			if(i==A&&j==B) {
				if(!(hr[1]!=-0x3f3f3f3f&&lr[1]<=1&&1<=hr[1])) {
					cout<<"No"<<"\n";
					return ;
				}
				continue;
			}
			int mx[6],my[6];
			for(int k=0; k<6; k++) {
				mx[k]=my[k]=-1;
			}
			for(int k=0; k<6; k++) {
				if(hr[k]==-0x3f3f3f3f) continue;
				int R=hr[k];
				int d=(2*(k%3))%3;
				for(int q=d; q<6; q+=3) {
					int e=(k-2*q)%6;
					if(e<0) e+=6;
					int u=R>=e?(R-e)/2:-1;
					if(u>=q) {
						int ua=q+((u-q)/6)*6;
						if(ua>mx[q]) mx[q]=ua;
					}
				}
				int p=k%2;
				int e2=(k-3*p)%6;
				if(e2<0) e2+=6;
				for(int q=p; q<=6; q+=2) {
					int v=R>=e2?(R-e2)/3:-1;
					if(v>=q) {
						int va=q+((v-q)/6)*6;
						if(va>my[q]) my[q]=va;
					}
				}
			}
			for(int k=0; k<6; k++) {
				dpx[i][j][k]=mx[k];
				dpy[i][j][k]=my[k];
			}
		}
	}
	//cout<<"Yes"<<"\n";
	vector<vector<int> > X(A+1,vector<int>(B+1,-1)),Y(A+1,vector<int>(B+1,-1));
	for(int i=0; i<=A; i++) {
		Y[i][B]=0;
	}
	for(int j=0; j<=B; j++) {
		X[A][j]=0;
	}
	for(int i=A; i>=0; i--) {
		for(int j=B; j>=0; j--) {
			if(!(i==A&&j==B)&&(X[i][j]<0||Y[i][j]<0)) {
				cout<<"No"<<"\n";
				return ;
			}
			int R=(i==A&&j==B)?1:2*X[i][j]+3*Y[i][j];
			int nd=R-cntt[i][j],xl=0,yd=0;
			if(!p(i,j,nd,xl,yd)) {
				cout<<"No"<<"\n";
				return ;
			}
			if(i>0) X[i-1][j]=xl;
			if(j>0) Y[i][j-1]=yd;
		}
	}
	vector<vector<ll> > v(A+1,vector<ll>(B+1));
	for(int i=0; i<=A; i++) {
		for(int j=0; j<=B; j++) {
			if(i==0&&j==0) v[i][j]=bs;
			else if(j==0) {
				v[i][j]=v[i-1][j]*2;
			} else if(i==0) {
				v[i][j]=v[i][j-1]*3;
			} else {
				v[i][j]=v[i-1][j]*2;
			}
		}
	}
	vector<pair<int,pair<int,int> > > ops;
	for(int i=0; i<=A; i++) {
		for(int j=0; j<=B; j++) {
			if(i==A&&j==B) continue;
			for(int t=0; t<X[i][j]; t++) {
				ops.push_back({2,{i,j}});
				cntt[i][j]-=2;
				cntt[i+1][j]++;
			}
			for(int t=0; t<Y[i][j]; t++) {
				ops.push_back({3,{i,j}});
				cntt[i][j]-=3;
				cntt[i][j+1]++;
			}
			if(cntt[i][j]!=0) {
				cout<<"No"<<"\n";
				return ;
			}
		}
	}
	cout<<"Yes"<<"\n";
	cout<<ops.size()<<"\n";
	for(int i=0;i<ops.size();i++) {
		if(ops[i].first==2) {
			int a=*st[ops[i].second.first][ops[i].second.second].begin();
			st[ops[i].second.first][ops[i].second.second].erase(st[ops[i].second.first][ops[i].second.second].find(a));
			int b=*st[ops[i].second.first][ops[i].second.second].begin();
			st[ops[i].second.first][ops[i].second.second].erase(st[ops[i].second.first][ops[i].second.second].find(b));
			cout<<2<<" "<<a<<" "<<b<<"\n";
			st[ops[i].second.first+1][ops[i].second.second].insert(min(a,b));
		}
		else {
			int a=*st[ops[i].second.first][ops[i].second.second].begin();
			st[ops[i].second.first][ops[i].second.second].erase(st[ops[i].second.first][ops[i].second.second].find(a));
			int b=*st[ops[i].second.first][ops[i].second.second].begin();
			st[ops[i].second.first][ops[i].second.second].erase(st[ops[i].second.first][ops[i].second.second].find(b));
			int c=*st[ops[i].second.first][ops[i].second.second].begin();
			st[ops[i].second.first][ops[i].second.second].erase(st[ops[i].second.first][ops[i].second.second].find(c));
			cout<<3<<" "<<a<<" "<<b<<" "<<c<<"\n";
			st[ops[i].second.first+1][ops[i].second.second].insert(min(a,min(b,c)));
		}
	}
}
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	int T;
	cin>>T;
	while(T--) {
		solve();
	}
	return 0;
}