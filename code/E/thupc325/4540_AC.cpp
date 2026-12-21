#include<bits/stdc++.h>
using namespace std;
const int N=1e6+5;
int n;
char s[N];
void solve(){
	cin>>n;
	vector<pair<int, int> > vet;
	int l=2,r=n-1;
	while(1){
		if(l>r)break;
		vet.push_back({l,r});
		l++,r--;
	}
	vet.push_back({1,n/2});
	printf("%d\n",(int)vet.size());
	fflush(stdout);
	for(auto [l,r]:vet){
		printf("%d %d\n",l,r);
		fflush(stdout);
	}
	scanf("%s",s);
	int sz=vet.size();
	for(int i=0;i<sz;++i){
		if(s[i]=='0'){
			auto [l,r]=vet[i];
			if(s[sz-1]=='1'){
				printf("%d\n",l-1);
				fflush(stdout);
				return;
			}
			else{
				printf("%d\n",r+1);
				fflush(stdout);
				return;
			}
		}
	}
	l=n/2,r=(n+1)/2;
	if(s[sz-1]=='1')printf("%d\n",l);
	else printf("%d\n",r);
	fflush(stdout);
}
int main(){
	int T=1;//cin>>T;
	while(T--)solve();	
}