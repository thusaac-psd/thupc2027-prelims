#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define MAXN 200010
#define fir first
#define sec second
int T,n;
ll a[MAXN];
struct nod{
	ll a=0,b=0,c=0;
};
vector<nod>seq;
inline bool check(){
	ll all=0;
	for(int i=1;i<=n;++i) all+=a[i];
	for(int i=1;i<=n;++i)if(all%a[i]!=0) return false;
	map<ll,set<ll>>spt;
	for(int i=1;i<=n;++i) spt[a[i]].insert(i);
	for(auto it=spt.begin();it!=spt.end();){
		if(it->sec.size()==1)
			if(it==--spt.end()) return true;
			else return false;
		if(it->sec.size()&1)
			if(!spt.count(it->fir*3))
				if(it->sec.size()<9)
					if(it!=--spt.end()) return false;
					else{
						if(it->sec.size()!=3) return false;
						set<ll>::iterator itt[3]={it->sec.begin()};
						for(int i=1;i<3;++i) itt[i]=itt[i-1],++itt[i];
						seq.push_back({*itt[0],*itt[1],*itt[2]});
						spt[it->fir*3].insert(*itt[0]);
						for(int i=0;i<3;++i) it->sec.erase(itt[i]);
					}
				else{
					set<ll>::iterator itt[9]={it->sec.begin()};
					for(int i=1;i<9;++i) itt[i]=itt[i-1],++itt[i];
					seq.push_back({*itt[0],*itt[1],*itt[2]});
					seq.push_back({*itt[3],*itt[4],*itt[5]});
					seq.push_back({*itt[6],*itt[7],*itt[8]});
					spt[it->fir*3].insert(*itt[0]),
					spt[it->fir*3].insert(*itt[3]),
					spt[it->fir*3].insert(*itt[6]);
					for(int i=0;i<9;++i) it->sec.erase(itt[i]);
				}
			else{
				set<ll>::iterator itt[3]={it->sec.begin()};
				for(int i=1;i<3;++i) itt[i]=itt[i-1],++itt[i];
				seq.push_back({*itt[0],*itt[1],*itt[2]});
				spt[it->fir*3].insert(*itt[0]);
				for(int i=0;i<3;++i) it->sec.erase(itt[i]);
			}
		if(it->sec.empty()){spt.erase(it++);continue;}
		for(auto itt=it->sec.begin();itt!=it->sec.end();){
			auto ittt=itt;++itt;
			seq.push_back({*ittt,*itt});
			spt[it->fir*2].insert(*ittt);
			it->sec.erase(ittt),it->sec.erase(itt++);
		}spt.erase(it++);
	}return true;
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>T;
	while(T--){
		cin>>n;
		seq.clear();
		for(int i=1;i<=n;++i) cin>>a[i];
		if(!check()) cout<<"No"<<endl;
		else{
			cout<<"Yes"<<endl;
			cout<<seq.size()<<endl;
			for(int i=0;i<seq.size();++i)
				if(seq[i].c) cout<<3<<" "<<seq[i].a<<
							" "<<seq[i].b<<" "<<seq[i].c<<endl;
				else cout<<2<<" "<<seq[i].a<<" "<<seq[i].b<<endl;
		}
	}
	return 0;
}