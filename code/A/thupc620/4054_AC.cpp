#include <bits/stdc++.h>
using namespace std;

const int maxn = 50;
int cnta[maxn],cntb[maxn];

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);

	//freopen("_.in","r",stdin);

	int t;
	cin>>t;
	//t=1;
	while(t--){
		string a,b;
		cin>>a>>b;
		int n=a.size() , m=b.size();
		for(int i=0;i<n;i++){
			cnta[a[i]-'a']++;
		}
		for(int i=0;i<m;i++){
			cntb[b[i]-'a']++;
		}
		bool flag=true;
		for(int i=0;i<26;i++){
			if( (cnta[i]&1) != (cntb[i]&1) ){
				flag=false;
				break;
			}
		}
		if(flag) cout<<1;
		else cout<<0;
		memset(cnta,0,sizeof(cnta));
		memset(cntb,0,sizeof(cntb));
	}
    return 0;
}