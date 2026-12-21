#include<bits/stdc++.h>
#define int long long
#define rep(i,a,b) for(int i(a);i<=(b);++i)
#define req(i,a,b) for(int i(a);i>=(b);--i)
using namespace std;
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int T;
	cin>>T;
	while(T--){
		int n;
		string s;
		cin>>n>>s;
		s=' '+s;
		vector<int> ans;
		auto Add=[&](int x)->void{
			ans.push_back(x);
		};
		if(n==1){
			if(s[1]=='0') cout<<"0\n\n";
			else cout<<"1\n1\n";
			continue;
		}
		auto bf=[&](int st,int len,string src,string tgt,bool lm)->void{
			map<string,string> pre;
			map<string,int> pos;
			queue<string> q;
			pre[src]="";
			q.push(src);
			while(!q.empty()){
				string u=q.front();
				q.pop();
				if(u==tgt) break;
				rep(p,0,len-1){
					int l=-1,r=-1;
					req(j,p-1,0){
						if(u[j]==u[p]){
							l=j;
							break;
						}
					}
					if(l==-1&&!lm) continue;
					rep(j,p+1,len-1){
						if(u[j]==u[p]){
							r=j;
							break;
						}
					}
					string v=u;
					v[p]^=1;
					if(l!=-1) v[l]^=1;
					if(r!=-1) v[r]^=1;
					if(!pre.count(v)){
						pre[v]=u;
						pos[v]=p;
						q.push(v);
					}
				}
			}
			vector<int> add;
			for(string u=tgt;u!=src;u=pre[u]){
				add.push_back(pos[u]);
			}
			reverse(add.begin(),add.end());
			for(auto x:add) Add(st+x);
		};
		auto solve=[&]()->void{
			int i=1,tp=0;
			while(i<=n){
				int rem=n-i+1;
				if(tp==0){
					if(rem<=7){
						bf(i,rem,string(rem,'0'),s.substr(i,rem),i==1);
						break;
					}
					if(s[i]=='0') i++;
					else if(s[i]=='1'&&s[i+1]=='0') Add(i+1),Add(i+2),i+=2;
					else if(s[i]=='1'&&s[i+1]=='1'&&s[i+2]=='1') Add(i+1),i+=3;
					else{
						Add(i+1),Add(i+4),Add(i+3);
						i+=3,tp=1;
					}
				}
				else{
					if(rem<=7){
						string ss(rem,'0');
						ss[2]='1';
						bf(i,rem,ss,s.substr(i,rem),false);
						break;
					}
					if(s[i]=='0'&&s[i+1]=='0'&&s[i+2]=='1') i+=3,tp=0;
					else if(s[i]=='0'&&s[i+1]=='0'&&s[i+2]=='0') Add(i+3),Add(i+2),i+=2;
					else{
						if(s[i]=='0') Add(i+3),i++;
						else Add(i+1);
						if(s[i]=='1'&&s[i+1]=='0') Add(i+2),i+=2,tp=0;
						else if(s[i]=='1'&&s[i+1]=='1'&&s[i+2]=='0') Add(i+3),i+=3,tp=0;
						else if(s[i]=='1'&&s[i+1]=='1'&&s[i+2]=='1'&&s[i+3]=='1') i+=4,tp=0;
						else Add(i+5),Add(i+4),i+=4;
					}
				}
			}
		};
		if(s[n-1]==s[n]){
			solve();
		}
		else if(s[1]==s[2]){
			reverse(s.begin()+1,s.end());
			solve();
			for(auto &x:ans) x=n-x+1;
		}
		else{
			int pos=-1,minv=n;
			rep(i,2,n-3){
				if(s[i]==s[i+1]&&s[i+1]==s[i+2]){
					int val=min(i-1,n-i-2);
					if(val<minv) minv=val,pos=i;
				}
			}
			if(pos==-1){
				cout<<"-1\n";
				continue;
			}
			bool rev=false;
			if(pos-1<n-pos-2){
				rev=true;
				reverse(s.begin()+1,s.end());
				pos=n-pos-1;
			}
			vector<int> add;
			while(pos<n-2){
				if(s[pos+3]!=s[pos]){
					s[pos]^=1;
					s[pos+1]^=1;
					s[pos+2]^=1;
					add.push_back(pos+1);
				}
				pos++;
			}
			solve();
			reverse(add.begin(),add.end());
			ans.insert(ans.end(),add.begin(),add.end());
			if(rev) for(auto &x:ans) x=n-x+1;
		}
		if((int)ans.size()>n-1){
		if(n<=20){
			ans.clear();
			bf(1,n,string(n,'0'),s.substr(1,n),true);
			goto answ;
		}
			cout<<"-1\n";
			continue;
		}answ:
		cout<<ans.size()<<'\n';
		for(auto x:ans) cout<<x<<' ';
		cout<<'\n';
	}
	return 0;
}
