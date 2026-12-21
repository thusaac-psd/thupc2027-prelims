#include<bits/stdc++.h>
#define int long long
using namespace std;
int t,n;
string s,S;
signed main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>t;
	while(t--){
		cin>>n>>s,s=" "+s,S=s;vector<int>o;
		int c=0,mx=0;
		for(int i=1;i<=n;i++){
			if(i==1||s[i]!=s[i-1])c=1;
			else c++;mx=max(mx,c);
		}
		if(mx==1){cout<<"-1\n";continue;}int l,r;
		if(mx==2){
			if(s[1]==s[2]){
				if(s[1]=='1'&&s[2]=='1'&&s[3]=='1')o.emplace_back(2),s[1]^=1,s[2]^=1,s[3]^=1;
				else if(s[1]=='1')o.emplace_back(1),s[1]^=1,s[2]^=1;
				else if(s[3]=='1')o.emplace_back(1),o.emplace_back(2),s[3]^=1;l=1,r=3;
			}
			else if(s[n-1]==s[n]){
				if(s[n]=='1'&&s[n-1]=='1'&&s[n-2]=='1')o.emplace_back(n-1),s[n]^=1,s[n-1]^=1,s[n-2]^=1;
				else if(s[n]=='1')o.emplace_back(n),s[n]^=1,s[n-1]^=1;
				else if(s[n-2]=='1')o.emplace_back(n),o.emplace_back(n-1),s[n-2]^=1;l=n-2,r=n;
			}
			else{cout<<"-1\n";continue;}
		}
		else{for(int i=1;i+2<=n;i++)if(s[i]==s[i+1]&&s[i+1]==s[i+2]){if(s[i]=='1')o.emplace_back(i+1),s[i]^=1,s[i+1]^=1,s[i+2]^=1;l=i,r=i+2;break;}}
		while(l!=1||r!=n){
			if(l!=1&&s[l-1]=='0'){l--;continue;}if(r!=n&&s[r+1]=='0'){r++;continue;}
			if(l==1&&r==n-2&&s[n]=='1'){o.emplace_back(r+2);break;}if(l==1&&r==n-1){o.emplace_back(r-1),o.emplace_back(r);break;}
			if(r==n&&l==3&&s[1]=='1'){o.emplace_back(l-2);break;}if(r==n&&l==2){o.emplace_back(l+1),o.emplace_back(l);break;}
			if(l>3&&s[l-1]=='1'&&s[l-2]=='1'&&s[l-3]=='1'){o.emplace_back(l-2),s[l-1]^=1,s[l-2]^=1,s[l-3]^=1,l-=3;continue;}
			if(r+3<=n&&s[r+1]=='1'&&s[r+2]=='1'&&s[r+3]=='1'){o.emplace_back(r+2),s[r+1]^=1,s[r+2]^=1,s[r+3]^=1,r+=3;continue;}
			int nl=l-1,cl=0;while(nl>0&&s[nl]=='1')nl--,cl++;int nr=r+1,cr=0;while(nr<=n&&s[nr]=='1')nr++,cr++;
			if(cl){
				vector<int>p;for(int i=l;i<=l+(3-cl)-1;i++)p.emplace_back(i);for(int i=r-cl+1;i<=r;i++)p.emplace_back(i);
				for(int i:{0,1,2})s[p[i]]^=1;o.emplace_back(p[1]);l+=3-cl,r-=cl;continue;
			}
			else{
				vector<int>p;for(int i=l;i<=l+cr-1;i++)p.emplace_back(i);for(int i=r-(3-cr)+1;i<=r;i++)p.emplace_back(i);
				for(int i:{0,1,2})s[p[i]]^=1;o.emplace_back(p[1]);l+=cr,r-=3-cr;
			}
		}
		reverse(o.begin(),o.end()),cout<<o.size()<<"\n";for(int v:o)cout<<v<<" ";cout<<"\n";
		/*
		set<int>st[2];for(int i:{0,1})st[i].insert(0),st[i].insert(n+1);
		for(int i=1;i<=n;i++)s[i]='0',st[s[i]-'0'].insert(i);
		for(int v:o){
			int l=*prev(st[s[v]-'0'].lower_bound(v)),r=*st[s[v]-'0'].upper_bound(v);
			for(int x:{l,v,r})if(x!=0&&x!=n+1)st[s[x]-'0'].erase(x),s[x]^=1,st[s[x]-'0'].insert(x);
		}
		for(int i=1;i<=n;i++)assert(s[i]==S[i]);*/
	}
}