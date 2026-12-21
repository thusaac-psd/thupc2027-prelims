#include<bits/stdc++.h>
#define int long long
using namespace std;
int T,bi[30],bii[30];
string a,b;
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>T;
	while(T--){
		cin>>a>>b;
		for(int i=0;i<=27;i++){
			bi[i]=0;bii[i]=0;
		}
		if(a.size()%2!=b.size()%2){
			cout<<0;continue;
		}
		for(int i=0;i<a.size();i++){
			bi[a[i]-'a']+=1;
		}
		for(int i=0;i<b.size();i++){
			bii[b[i]-'a']+=1;
		}
//		cout<<10-T<<"\nyou\n";
		bool opp=0;
		for(int i=0;i<25;i++){
			if(bi[i]%2!=bii[i]%2){
				opp=1;break;
			}
		}
//		cout<<opp<<endl;
		if(opp==0){
			cout<<1;continue;
		}else{
			cout<<0;continue;
		}
	}
	return 0;
} 