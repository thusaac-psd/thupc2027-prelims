#include <bits/stdc++.h>
#define mid ((l+r)>>1)
#define lowbit(x) (x&(-x))
using namespace std;
string s;
int n;
void fl(int pos){
	s[pos]^=1;
}
void solve(){
	cin>>n>>s;
	if(n==1){
		if(s=="0") cout<<"0\n\n";
		else cout<<"1\n1\n";
		return ;
	}
	if(n==2){
		if(s=="00") cout<<"0\n\n";
		else if(s=="11") cout<<"1\n1\n";
		else cout<<"-1\n";
		return ;
	}
	s=" "+s;
	string os=s;
	int fd=-1;
	for(int i=2;i<n;i++) if(s[i]==s[i-1]&&s[i]==s[i+1]) fd=i;
	if(fd==-1&&s[1]!=s[2]&&s[n-1]!=s[n]){
		cout<<"-1\n";
		return ;
	}
	vector<int> oper;
	if(fd==-1&&s[1]==s[2]&&s[1]=='1') fl(1),fl(2),oper.push_back(1),fd=2;
	else if(fd==-1&&s[n]==s[n-1]) fl(n),fl(n-1),oper.push_back(n),fd=n-1;
	else if(fd==-1) fl(1),fl(2),oper.push_back(1),fd=2;
	for(int i=2;i<n;i++) if(s[i]==s[i-1]&&s[i]==s[i+1]) fd=i;
	if(fd==n-1) while(fd!=2&&s[fd-2]==s[fd-1]) fd--;
	if(s[fd]=='1') fl(fd-1),fl(fd),fl(fd+1),oper.push_back(fd);
	int lpos=fd-1,rpos=fd+1;
	while(lpos!=1&&s[lpos-1]==s[lpos]) lpos--;
	while(rpos!=n&&s[rpos+1]==s[rpos]) rpos++;
	int l1=0,r1=0;
	for(int i=1;i<lpos;i++) l1+=(s[i]-'0'); 
	for(int i=n;i>rpos;i--) r1+=(s[i]-'0');
	while(lpos!=1&&rpos!=n){
		if(lpos>=4&&s[lpos-1]==s[lpos-2]&&s[lpos-1]==s[lpos-3]){
			oper.push_back(lpos-2);
			fl(lpos-3),fl(lpos-2),fl(lpos-1);
			l1-=3;
		}
		else if(rpos<=n-3&&s[rpos+1]==s[rpos+2]&&s[rpos+1]==s[rpos+3]){
			oper.push_back(rpos+2);
			fl(rpos+3),fl(rpos+2),fl(rpos+1);
			r1-=-3;
		}
		else if(l1>r1||(l1==r1&&lpos>n-rpos+1)){
			if(lpos==2||s[lpos-2]=='0'){//len=1
				oper.push_back(lpos+1);
				fl(lpos),fl(lpos+1),fl(rpos);
				oper.push_back(lpos);
				fl(lpos-1),fl(lpos),fl(lpos+1);
				lpos--,rpos--;
				l1--,r1++;
			}
			else{//len=2
				oper.push_back(rpos-1);
				fl(lpos),fl(rpos-1),fl(rpos);
				oper.push_back(lpos-1);
				fl(lpos-2),fl(lpos-1),fl(lpos);
				lpos-=2,rpos-=2;
				l1-=2,r1+=2;
			}
		}
		else{
			if(rpos==n-1||s[rpos+2]=='0'){//len=1
				oper.push_back(rpos-1);
				fl(lpos),fl(rpos-1),fl(rpos);
				oper.push_back(rpos);
				fl(rpos-1),fl(rpos),fl(rpos+1);
				lpos++,rpos++;
				r1--,l1++;
			}
			else{//len=2
				oper.push_back(lpos+1);
				fl(lpos),fl(lpos+1),fl(rpos);
				oper.push_back(rpos+1);
				fl(rpos),fl(rpos+1),fl(rpos+2);
				lpos+=2,rpos+=2;
				r1-=2,l1+=2;
			}
		}
		while(lpos!=1&&s[lpos-1]==s[lpos]) lpos--;
		while(rpos!=n&&s[rpos+1]==s[rpos]) rpos++;
	}
	vector<pair<int,int>> seg;
	for(int i=1;i<=n;i++){
		if(s[i]=='1'){
			int j=i;
			while(j!=n&&s[j+1]==s[j]) j++;
			while(j-i+1>=3){
				oper.push_back(i+1);
				fl(i),fl(i+1),fl(i+2);
				i+=3;
			} 
			if(i>j){
				i--; continue;
			}
			seg.push_back({i,j-i+1});
			i=j;
		}
	}
	if(lpos!=1){
		for(int i=seg.size()-1;i>=0;i--){
			if(seg[i].second==2){
				if(i==0){
					if(seg[i].first==1) oper.push_back(1);
					else{
						oper.push_back(seg[i].first+3);
						oper.push_back(seg[i].first+2);
						oper.push_back(seg[i].first+2);
						oper.push_back(seg[i].first+1);
					}
				}
				else if(seg[i-1].second==2){
//					cerr<<"OK\n";
					oper.push_back(n);
					oper.push_back(seg[i].first+1);
					oper.push_back(n-2);
					oper.push_back(seg[i-1].first+1);
					oper.push_back(n-1);
					i--;
				}
				else{
					oper.push_back(n-1);
					oper.push_back(seg[i].first+1);
					oper.push_back(seg[i-1].first+2);
					oper.push_back(seg[i-1].first+1);
					oper.push_back(n-1);
					i--;
				}
			}
			else{
				oper.push_back(seg[i].first+2);
				oper.push_back(seg[i].first+1);
			}
		}
	}
	else{
		for(int i=0;i<seg.size();i++){
			if(seg[i].second==2){
				if(i==seg.size()-1){
					if(seg[i].first==n-1) oper.push_back(n);
					else{
						oper.push_back(seg[i].first-2);
						oper.push_back(seg[i].first-1);
						oper.push_back(seg[i].first-1);
						oper.push_back(seg[i].first);
					}
				}
				else if(seg[i+1].second==2){
					oper.push_back(1);
					oper.push_back(seg[i].first);
					oper.push_back(3);
					oper.push_back(seg[i+1].first);
					oper.push_back(2);
					i++;
				}
				else{
					oper.push_back(2);
					oper.push_back(seg[i].first);
					oper.push_back(seg[i+1].first-2);
					oper.push_back(seg[i+1].first-1);
					oper.push_back(2);
					i++;
				}
			}
			else{
				oper.push_back(seg[i].first-2);
				oper.push_back(seg[i].first-1);
			}
		}
	}
	reverse(oper.begin(),oper.end());
	cout<<oper.size()<<"\n";
	for(auto v:oper) cout<<v<<" "; cout<<"\n";
	if(oper.size()>n-1){
		cerr<<os<<"\n";
		assert(0);
	}
//	for(int i=1;i<=n;i++) s[i]='0';
//	for(auto pos:oper){
//		int lst=pos-1,nxt=pos+1;
//		while(lst>=1&&s[lst]!=s[pos]) lst--; if(lst>=1) s[lst]^=1;
//		while(nxt<=n&&s[nxt]!=s[pos]) nxt++; if(nxt<=n) s[nxt]^=1;
//		s[pos]^=1;
////		cerr<<pos<<" "<<lst<<" "<<nxt<<s<<"\n";
//	}
//	if(s!=os){
//		for(auto v:oper) cerr<<v<<" "; cerr<<"\n";
//		cerr<<os<<s<<"\n";
//		assert(0);
//	}
}
signed main(){
//	freopen("test.in","r",stdin);
//	freopen("test.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	int T; cin>>T; while(T--) solve(); 
	return 0;
}