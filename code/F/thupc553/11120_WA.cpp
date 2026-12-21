#include<bits/stdc++.h>
using namespace std;
vector<array<long long,4>>ans;
multiset<pair<long long,long long> >s;vector<long long>tp; 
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
		long long ct2=0,ct=tp.size();
		for(auto it:s){
			if(it.first==2*x){
				ct2++;
			}
		}
		long long tmp=(3-ct%3)%3;
		if(ct&(ct-1)==0){
			tmp=ct/2;
		}else{
			ct-=2*tmp;ct2+=tmp;
			if(ct2==1&&ct>=6){
				tmp+=3;
			}
		}
		for(long long i=1;i<=tmp;i++){
			long long xa=tp.back();tp.pop_back();
			long long xb=tp.back();tp.pop_back();
			ans.emplace_back(array<long long,4>{2,xb,xa,0});
			s.insert(make_pair(x+x,xb));
		}
		tmp=tp.size()/3;
		for(long long i=1;i<=tmp;i++){
			long long xa=tp.back();tp.pop_back();
			long long xb=tp.back();tp.pop_back();
			long long xc=tp.back();tp.pop_back();
			ans.emplace_back(array<long long,4>{3,xc,xb,xa});
			s.insert(make_pair(x+x+x,xc));
		}
		
	}
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	long long tt;cin>>tt;
	while(tt--){
		long long n;cin>>n;
		s.clear();ans.clear();
		for(long long i=1;i<=n;i++){
			long long x;cin>>x;
			s.insert(make_pair(x,i));
		}
		if(solve()){
			cout<<"Yes\n";
			cout<<ans.size()<<"\n";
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