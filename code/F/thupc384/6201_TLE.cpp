#include <bits/stdc++.h>
using namespace std;

const int MAXN=2e5+10;
int head[100][100];  // 链表
int val[2*MAXN], nxt[2*MAXN], tot; 
int A[MAXN],B[MAXN],C[MAXN],Type[MAXN],ans; 
void pushCell (int x,int y,int id) // 前向星 
{
	tot++;
	val[tot]=id;
	nxt[tot]=head[x][y];
	head[x][y]=tot;
} 
int popCell (int x,int y)
{
	int ba=head[x][y];
	head[x][y]=nxt[ba];
	return val[ba];
}

int T,n,ok;
long long a[MAXN],cnt[100][100],sum,tmp,rm;  // rm:除完23剩余的 
long long x[MAXN],y[MAXN];
long long tp[100],down[100],m[100];
long long sl[100][100],sd[100][100];  // sl[i][j]: (i,j)有多少往左拆， sd[i][j]：..往下 
 
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	cin>>T; 
	while (T--) {
		cin>>n; sum=0; tmp=0; rm=0; ans=0;
		memset(x,0,sizeof(x));
		memset(y,0,sizeof(y));
		for (int i=0;i<n;i++) {
			cin>>a[i];
			sum+=a[i];
		}
		int p=0,q=0;
		rm=sum;
		while (rm%2==0) {
			rm/=2;
			p++;
		}
		while (rm%3==0) {
			rm/=3;
			q++;
		}
		ok=1;
		for (int i=0;i<n;i++) {
			tmp=a[i];
			while (tmp%2==0) {
				tmp/=2;
				x[i]++;
			}
			while (tmp%3==0) {
				tmp/=3;
				y[i]++;
			}
			if (tmp!=rm || x[i]>p || y[i]>q) ok=0;
		}
		if (!ok) {
			cout<<"No"<<endl;
			continue;
		}
		for (int i=0;i<=p;i++)
			for (int j=0;j<=q;j++) {
				cnt[i][j]=0;
				sl[i][j]=0;
				sd[i][j]=0; 
				head[i][j]=0;
			}
		for (int i=0;i<=p;i++) {
			tp[i]=0;
		}
		tp[p]=1;
		for (int i=0;i<n;i++) cnt[x[i]][y[i]]++;
		for (int i=q;i>=0 && ok;i--) {   // m[j]: 格子j至少要往左送多少块 
			m[0]=0;
			for (int j=1;j<=p;j++) {
				tmp=cnt[j-1][i]+m[j-1]-tp[j-1];
				if (tmp>0) m[j]=(tmp+1)/2;
				else m[j]=0;
				if (m[j]>n) m[j]=n+1;
			}
			for (int j=0;j<=p;j++) down[j]=0;
			long long right=0;
			for (int j=p;j>=0;j--) {
				long long rm=tp[j]+2*right;  // rm: 本格还剩多少块 
				if (rm>n) {
					ok=0;
				//	cout<<"1"<<endl;
					break;
				}
				tmp=rm-cnt[j][i];  // tmp: 走完本格还有多少块 
				if (tmp<0) {
					ok=0;
				//	cout<<"2"<<endl;
					break;
				}
				if (i==0) {
					sl[j][i]=tmp;
					right=tmp;
				}
				else {
					if (m[j]>tmp) {
						ok=0;
					//	cout<<j<<" "<<i<<" "<<tmp<<" "<<"3"<<endl;
						break;
					}
					sl[j][i]=m[j];
					sd[j][i]=tmp-m[j];
					down[j]=3*(tmp-m[j]);
					right=m[j];
				}
			}
			if (ok && i==0 && right!=0) {
				ok=0;
			//	cout<<4<<endl;
			}
			for (int j=0;j<=p;j++) tp[j]=down[j];
		}
		if (!ok) {
			cout<<"No"<<endl;
			continue;
		}
		// 剩下的yes
		
		tot=0;
		for (int i=0;i<n;i++) pushCell(x[i],y[i],i+1);
		for (int s=0;s<=p+q;s++) {
			for (int tx=0;tx<=p;tx++) {
				int ty=s-tx;
				if (ty<0 || ty>q) continue;
				if (tx==p && ty==q) continue;
				long long cnt2=0, cnt3=0;  // 2个横合，3个竖合 
				if (tx<p) cnt2=sl[tx+1][ty];
				if (ty<q) cnt3=sd[tx][ty+1];
				for (long long t=0;t<cnt2;t++) {
					int i=popCell(tx,ty), j=popCell(tx,ty);
					if (i>j) swap(i,j);
					ans++;
					Type[ans]=2; A[ans]=i; B[ans]=j;
					pushCell(tx+1,ty,i);  // 小的压回去 
				}
				for (long long t=0;t<cnt3;t++) {
					int kkk[3];
					kkk[0]=popCell(tx,ty);
					kkk[1]=popCell(tx,ty);
					kkk[2]=popCell(tx,ty);
					sort(kkk,kkk+3);
					ans++;
					Type[ans]=3; A[ans]=kkk[0]; B[ans]=kkk[1]; C[ans]=kkk[2];
					pushCell(tx,ty+1,kkk[0]);
				}
			}
		}
		cout<<"Yes"<<endl<<ans<<endl;
		for (int i=1;i<=ans;i++) {
			if (Type[i]==2) cout<<2<<" "<<A[i]<<" "<<B[i]<<endl;
			else cout<<3<<" "<<A[i]<<" "<<B[i]<<" "<<C[i]<<endl; 
		}
	}
} 
/*
10
8
1 1 1 2 2 2 3 6
3
1 2 3
3
1 1 5
6
1 1 1 1 1 1
10
1 2 3 4 5 6 7 8 9 10
1
114514
2
2 10
6
1 16 2 4 8 1
10
9 9 9 1 1 1 4 4 6 6
7
5 5 10 10 15 15 15
*/