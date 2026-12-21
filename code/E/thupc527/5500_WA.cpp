#include<bits/stdc++.h>
using namespace std;
queue<pair<int,int> > q;
pair<int,int> p[100005];
int vis[100005];
void fen(int l,int r){
	if (r-l<=1) return;
	int mid=(l+r)/2;
	int lmid=(l+mid)/2+1;
	int rmid=(mid+1+r)/2;
	q.push({lmid,rmid});
	fen(l,mid);
	fen(mid+1,r);
}
int main(){
	int n;
	cin>>n;
	q.push({1,(n+1)/2});
	fen(1,n); 
	cout<<q.size()<<endl;
	fflush(stdout);
	int ji=q.size();
	for (int i=1;i<=ji;i++){
		p[i]={q.front().first,q.front().second};
		cout<<q.front().first<<" "<<q.front().second<<endl;
		fflush(stdout);
		q.pop();
	}
	string s;
	cin>>s;
	int l=1,r=n;
	for (int i=1;i<=ji;i++){
		if (s[i-1]=='1'){
			l=max(l,p[i].first);
			r=min(r,p[i].second);
			//cout<<111<<endl; 
		}
		else{
			if (p[i].first>l) r=min(r,p[i].first-1);
			if (p[i].second<r) l=max(l,p[i].second+1);
			//cout<<l<<endl;
		}
	}
	cout<<l<<endl;
	fflush(stdout);
	return 0;
} 