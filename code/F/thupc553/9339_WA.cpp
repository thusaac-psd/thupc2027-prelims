#include<bits/stdc++.h>
using namespace std;
vector<array<int,4>>ans;
multiset<pair<long long,int> >s;vector<int>tp; 
bool solve(){
	while(1){
		if(s.size()==1){
			return 1;
		}
		long long x=(*s.begin()).first;tp.clear();
		while(!s.empty()&&(*s.begin()).first==x){
			tp.emplace_back((*s.begin()).second);
			s.erase(s.begin());
		}
		if(tp.size()==1)return 0;
		int ct2=0,ct3=0,ct=tp.size();
		for(auto it:s){
			if(it.first==2*x){
				ct2++;
			}else if(it.second==3*x){
				ct3++;
			} 
		}
		int tmp=(3-ct%3)%3;
		if(ct2==1&&tmp!=0&&ct>=6){
			tmp=3;
		}
		for(int i=1;i<=tmp;i++){
			int xa=tp.back();tp.pop_back();
			int xb=tp.back();tp.pop_back();
			ans.emplace_back(array<int,4>{2,xb,xa,0});
			s.insert(make_pair(2*x,xb));
		}
		tmp=tp.size()/3;
		for(int i=1;i<=tmp;i++){
			int xa=tp.back();tp.pop_back();
			int xb=tp.back();tp.pop_back();
			int xc=tp.back();tp.pop_back();
			ans.emplace_back(array<int,4>{3,xc,xb,xa});
			s.insert(make_pair(3*x,xc));
		}
		
	}
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	int tt;cin>>tt;
	while(tt--){
		int n;cin>>n;
		s.clear();ans.clear();
		for(int i=1;i<=n;i++){
			long long x;cin>>x;
			s.insert(make_pair(x,i));
		}
		if(solve()){
			cout<<"Yes\n";
			for(auto it:ans){
				if(it[0]==2){
					cout<<it[0]<<" "<<it[1]<<" "<<it[2]<<"\n";
				}else{
					cout<<it[0]<<" "<<it[1]<<" "<<it[2]<<" "<<it[3]<<"\n";
				}
			}
		}else{
			cout<<"No\n";
		}
	}
	
	return 0;
} 