#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=200005;
ll a[N],p2[62],p3[42];
vector<int> lst[62][42];
int od[N],oi[N],oj[N],oc[N];
int tx[3*N],ty[3*N],tc;
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	p2[0]=1;
	for(int i=1;i<62;i++)p2[i]=p2[i-1]*2;
	p3[0]=1;
	for(int i=1;i<42;i++)p3[i]=p3[i-1]*3;
	int t;
	cin>>t;
	while(t--){
		int n;
		cin>>n;
		ll s=0;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			s+=a[i];
		}
		int A=0,B=0;
		ll r=s;
		while(r%2==0){r/=2;A++;}
		while(r%3==0){r/=3;B++;}
		tc=0;
		int flag=1,fin=0,m=0;
		priority_queue<pair<ll,int>,vector<pair<ll,int>>,greater<pair<ll,int>>> pq;
		for(int i=1;i<=n;i++){
			ll x=a[i];
			int c2=0,c3=0;
			while(x%2==0){x/=2;c2++;}
			while(x%3==0){x/=3;c3++;}
			if(x!=r||c2>A||c3>B){flag=0;break;}
			if(lst[c2][c3].empty()){
				tx[tc]=c2;ty[tc]=c3;tc++;
				pq.push(make_pair(r*p2[c2]*p3[c3],c2*64+c3));
			}
			lst[c2][c3].push_back(i);
		}
		while(flag&&!pq.empty()){
			pair<ll,int> top=pq.top();
			pq.pop();
			int p=top.second/64,q=top.second%64;
			int tt=lst[p][q].size();
			if(p==A&&q==B){
				if(tt==1)fin=1;
				else flag=0;
				break;
			}
			int lo=(2*tt)%3,hi=tt/2;
			if(p==A){lo=0;hi=0;}
			if(q==B){lo=tt/2;hi=tt/2;}
			int bx=-1;
			for(int x=lo;x<=hi;x+=3){
				int rest=tt-2*x;
				if(rest<0)break;
				if(rest%3)continue;
				int y=rest/3;
				if(p<A){
					int c=lst[p+1][q].size()+x;
					if(c==1&&!(p+1==A&&q==B))continue;
				}
				if(p==0&&q<B){
					int d=lst[p][q+1].size()+y;
					if(d==1&&!(A==0&&q+1==B))continue;
				}
				bx=x;
				break;
			}
			if(bx<0){flag=0;break;}
			int x=bx,y=(tt-2*x)/3,pos=0;
			for(int k=0;k<y;k++){
				int i1=lst[p][q][pos],i2=lst[p][q][pos+1],i3=lst[p][q][pos+2];
				pos+=3;
				m++;
				od[m]=3;oi[m]=i1;oj[m]=i2;oc[m]=i3;
				if(lst[p][q+1].empty()){
					tx[tc]=p;ty[tc]=q+1;tc++;
					pq.push(make_pair(r*p2[p]*p3[q+1],p*64+q+1));
				}
				lst[p][q+1].push_back(min(i1,min(i2,i3)));
			}
			for(int k=0;k<x;k++){
				int i1=lst[p][q][pos],i2=lst[p][q][pos+1];
				pos+=2;
				m++;
				od[m]=2;oi[m]=i1;oj[m]=i2;oc[m]=0;
				if(lst[p+1][q].empty()){
					tx[tc]=p+1;ty[tc]=q;tc++;
					pq.push(make_pair(r*p2[p+1]*p3[q],(p+1)*64+q));
				}
				lst[p+1][q].push_back(min(i1,i2));
			}
			lst[p][q].clear();
		}
		if(!fin)flag=0;
		for(int i=0;i<tc;i++)lst[tx[i]][ty[i]].clear();
		if(!flag){
			cout<<"No\n";
			continue;
		}
		cout<<"Yes\n"<<m<<"\n";
		for(int i=1;i<=m;i++){
			if(od[i]==2)cout<<2<<" "<<oi[i]<<" "<<oj[i]<<"\n";
			else cout<<3<<" "<<oi[i]<<" "<<oj[i]<<" "<<oc[i]<<"\n";
		}
	}
	return 0;
}//（对我吃）