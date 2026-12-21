#include<bits/stdc++.h>
using namespace std;
const int N=2e5+5;
long long a[N];
vector<int>S[61][41];
struct node{
	int d,a,b,c;
};
vector<node>ans;
long long fcnt;
void mg2(int A,int B){
	int sz=S[A][B].size();
	ans.push_back({2,S[A][B][sz-1],S[A][B][sz-2],0});
	S[A+1][B].push_back(min({S[A][B][sz-1],S[A][B][sz-2]}));
	S[A][B].pop_back();
	S[A][B].pop_back();
	fcnt--;
	return;
}
void mg3(int A,int B){
	int sz=S[A][B].size();
	ans.push_back({3,S[A][B][sz-1],S[A][B][sz-2],S[A][B][sz-3]});
	S[A][B+1].push_back(min({S[A][B][sz-1],S[A][B][sz-2],S[A][B][sz-3]}));
	S[A][B].pop_back();
	S[A][B].pop_back();
	S[A][B].pop_back();
	fcnt-=2;
	return;
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int T;
	cin>>T;
	while(T--){
		ans.clear();
		for(int i=0;i<=60;i++){
			for(int j=0;j<=40;j++){
				S[i][j].clear();
			}
		}
		int n;
		cin>>n;
		long long g=0;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			g=__gcd(g,a[i]);
		}
		int err=0;
		long long tot=0;
		for(int i=1;i<=n;i++){
			a[i]/=g;
			tot+=a[i];
			int A=0,B=0;
			while(a[i]%2==0){
				A++;
				a[i]/=2;
			}
			while(a[i]%3==0){
				B++;
				a[i]/=3;
			}
			if(a[i]!=1){
				err=1;
			}
			S[A][B].push_back(i);
		}
		if(err){
			cout<<"No"<<'\n';
			continue;
		}
		fcnt=n;
		long long l=0;
		while(tot%2==0){
			tot/=2;
			l++;
		}
		for(int i=0;i<l;i++){
			for(int j=40;j>=0;j--){
				int sz=S[i][j].size();
				if(sz%2!=0){
					long long X=1;
					for(int ii=j-1;ii>=0;ii--){
						X*=3;
						int Y=S[i][ii].size();
						if(Y>=X){
							while(X>0){
								mg3(i,ii);
								X-=3;
							}
							for(int jj=ii+1;jj<j;jj++){
								while(S[i][jj].size()>=3){
									mg3(i,jj);
								}
							}
							break;
						}
						else X-=Y;
					}
				}
			}
			for(int j=0;j<=40;j++){
				while(S[i][j].size()>=2){
					mg2(i,j);
				}
			}
		}
		for(int j=0;j<=40;j++){
			while(S[l][j].size()>=3){
				mg3(l,j);
			}
		}
		if(fcnt==1){
			cout<<"Yes"<<'\n';
			int sz=ans.size();
			cout<<sz<<'\n';
			for(auto i:ans){
				if(i.d==2) cout<<i.d<<' '<<i.a<<' '<<i.b<<'\n';
				else cout<<i.d<<' '<<i.a<<' '<<i.b<<' '<<i.c<<'\n';
			}
		}
		else{
			cout<<"No"<<'\n';
		}
	}
}