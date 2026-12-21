#include<iostream>
#include<vector>
#include<set>
using namespace std;
#define int long long
#define pii pair<int,int>
#define mp make_pair
int n,l=1,r;
set<pii> s;
vector<pii> q;
string ret;
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin>>n;
	r=n;
	s.insert(mp(1,n));
	while(!s.empty()){
		for(set<pii>::iterator it=s.begin();it!=s.end();it++){
			set<pii>::iterator nxt=it;
			nxt++;
			if(nxt==s.end()){
				q.push_back(mp(it->first,((it->first)+(it->second))>>1));
			}
			else{
				q.push_back(mp((((it->first)+(it->second))>>1)+1,((nxt->first)+(nxt->second))>>1));
				it=nxt;
			}
		}
		for(set<pii>::iterator it=s.begin();it!=s.end();){
			set<pii>::iterator tmp=it;
			tmp++;
			if(it->first!=(((it->first)+(it->second))>>1)){
				s.insert(mp(it->first,((it->first)+(it->second))>>1));
			}
			if(it->second!=(((it->first)+(it->second))>>1)+1){
				s.insert(mp((((it->first)+(it->second))>>1)+1,it->second));
			}
			s.erase(it);
			it=tmp;
		}
	}
	cout<<q.size()<<endl;
	for(int i=0;i<q.size();i++){
		cout<<q[i].first<<' '<<q[i].second<<endl;
	}
	cin>>ret;
	for(int i=0;i<q.size();i++){
		if(q[i].first<=l&&l<=q[i].second&&q[i].second<r){
			if(ret[i]=='0'){
				l=q[i].second+1;
			}
			else{
				r=q[i].second;
			}
		}
		if(l<q[i].first&&q[i].first<=r&&r<=q[i].second){
			if(ret[i]=='0'){
				r=q[i].first-1;
			}
			else{
				l=q[i].first;
			}
		}
	}
	cout<<l<<endl;
	return 0;
}