#include<bits/stdc++.h>
using namespace std;
const int N=2e6+5,P=1e9+7,M=70;long long t,n,b[N],flag=1,sm=0,sum[M+5][M+5],cnt[M+5][M+5],h[M+5];pair<int,int> a[N];
stack<pair<pair<int,int>,int> > q;queue<int> d[M+5][M+5];
int main(){
    ios::sync_with_stdio(0);cin.tie(0),cout.tie(0);
	h[0]=1;for(int i=1;i<=70;i++) h[i]=h[i-1]*2;
    cin>>t;while(t--){
        cin>>n,flag=1,sm=0,memset(sum,0,sizeof sum),memset(cnt,0,sizeof cnt);
		for(int i=0;i<=M;i++) for(int j=0;j<=M;j++) while(d[i][j].size()) d[i][j].pop();
		while(q.size()) q.pop();
		for(long long i=1,lst=0;i<=n;i++){
			long long x,c1=0,c2=0;cin>>b[i],x=b[i];
			while(x%2==0) c1++,x/=2;while(x%3==0) c2++,x/=3;
			if(!lst) lst=x;
			else if(lst!=x) flag=0;
			a[i]={c1,c2},sm+=b[i]/x,sum[c1][c2]++;
			d[c1][c2].push(i);
			// cout<<i<<":"<<c1<<" "<<c2<<"!\n";
		}
		long long c1=0,c2=0;while(sm%2==0) c1++,sm/=2;while(sm%3==0) c2++,sm/=3;
		if(sm>1) flag=0;
		if(!flag){cout<<"NO\n";continue;}
		// cout<<"		"<<c1<<" "<<c2<<"!\n";
		cnt[c1][c2]++;
		for(int j=c2;j>=0;j--){
			long long cc;
			for(int i=0;i<=c1;i++)
				if(cnt[i][j]&&sum[i][j]) cc=min(sum[i][j],cnt[i][j]),sum[i][j]-=cc,cnt[i][j]-=cc;
			// for(int j=c2;j>=0;j--,cout<<"\n") for(int i=0;i<=c1;i++) cout<<cnt[i][j]<<" ";cout<<"\n";
			for(int i=0;i<=c1;i++) if(sum[i][j]){//n*60
				if(cnt[i][j]&&sum[i][j]) cc=min(sum[i][j],cnt[i][j]),sum[i][j]-=cc,cnt[i][j]-=cc;
				for(long long k=i;sum[i][j]&&k<=c1;k++)
					if(cnt[k][j]){
						for(int l=k;l>i;l--){
							cc=min((sum[i][j]+h[l-i]-1)/h[l-i],cnt[l][j]);
						// cout<<l<<"->"<<i<<":"<<cc<<"	"<<sum[i][j]<<" "<<h[l-i]<<"  "<<cnt[l][j]<<"\n";
							for(int o=1;o<=cc;o++) q.push({{l,j},2}),cnt[l][j]--,cnt[l-1][j]+=2;
						}
						if(cnt[i][j]&&sum[i][j]) cc=min(sum[i][j],cnt[i][j]),sum[i][j]-=cc,cnt[i][j]-=cc;
					}
				if(sum[i][j]){flag=0;break;}
			}
			// for(int j=c2;j>=0;j--,cout<<"\n") for(int i=0;i<=c1;i++) cout<<cnt[i][j]<<" ";cout<<"\n";
			if(!flag) break;
			if(!j&&cnt[c1][j]){flag=0;break;}
			for(int i=0;i<=c1;i++) if(cnt[i][j]){
				for(int k=1;k<=cnt[i][j];k++) q.push({{i,j},3});
				cnt[i][j-1]+=cnt[i][j]*3,cnt[i][j]=0;
			}
			// for(int i=0;i<=c1;i++,cout<<"\n") for(int j=0;j<=c2;j++) cout<<cnt[i][j]<<" ";
		}
		if(!flag){cout<<"NO\n";continue;}
		cout<<"YES\n"<<q.size()<<"\n";
		while(q.size()){
			if(q.top().second==2){
				cout<<"2 ";int c1=0,c2=0,x=q.top().first.first-1,y=q.top().first.second;
				c1=d[x][y].front(),d[x][y].pop(),c2=d[x][y].front(),d[x][y].pop();
				if(c1>c2) swap(c1,c2);
				cout<<c1<<" "<<c2<<"\n",d[q.top().first.first][q.top().first.second].push(min(c1,c2));
			}else{
				cout<<"3 ";int c1=0,c2=0,c3=0,x=q.top().first.first,y=q.top().first.second-1;
				c1=d[x][y].front(),d[x][y].pop(),c2=d[x][y].front(),d[x][y].pop(),c3=d[x][y].front(),d[x][y].pop();
				if(c1>c2) swap(c1,c2);if(c2>c3) swap(c3,c2);
				if(c1>c2) swap(c1,c2);if(c2>c3) swap(c3,c2);
				if(c1>c2) swap(c1,c2);if(c2>c3) swap(c3,c2);
				if(c1>c2) swap(c1,c2);if(c2>c3) swap(c3,c2);
				cout<<c1<<" "<<c2<<" "<<c3<<"\n",d[q.top().first.first][q.top().first.second].push(c1);
			}
			q.pop();
		}
    }
    return 0;
}
