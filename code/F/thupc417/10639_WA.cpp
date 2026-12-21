#include<bits/stdc++.h>
#define int long long
using namespace std;
const int inf=0x3f3f3f3f3f3f3f3f;
int n;
struct node{
	int x, id;
};
struct answer{
	int k, k1, k2, k3;
}ans[200010];
int m;
bool cmp(node x, node y) {
	return x.x>y.x;
}
int funct(int sum, vector<node> v) {
	
//	cout<<sum<<":";
	for(node tmp:v) {
//		cout<<tmp.x<<" ";
	}
//	cout<<"\n";
	sort(v.begin(), v.end(), cmp);
	int siz = v.size();
	if(siz==1) {
		if(sum==v[0].x) {
			return v[0].id;
		}
		else {
//			printf("ERROR0\n");
			return 0;
		}
	}
	bool b2=0, b3=0;
	int sum2=sum/2, sum3=sum/3;
	if(sum%2!=0) b2=1;
	if(sum%3!=0) b3=1;
	for(node tmp:v) {
		int x=tmp.x;
		if(sum2%x!=0) b2=1;
		if(sum3%x!=0) b3=1;
	}
	if(!b2) {
		vector<node> w1, w2;
		int l1=0, l2=0;
		int s1=0, s2=0;
		for(node tmp:v) {
			int x=tmp.x;
			if((w1.empty() || w1[l1-1].x%x==0) && s1+x<=sum2) {
//				cout<<x<<" -> 1\n";
				w1.push_back(tmp);
				s1 += x;
				l1++;
			}
			else if((w2.empty() || w2[l2-1].x%x==0) && s2+x<=sum2) {
//				cout<<x<<" -> 2\n";
				w2.push_back(tmp);
				s2 += x;
				l2++;
			}
			else {
//			printf("ERROR1\n");
				return 0;
			}
		}
		int f1, f2;
		f1 = funct(s1, w1);
		f2 = funct(s2, w2);
		int mn = min(f1, f2);
		int mx = max(f1, f2);
		ans[++m] = answer{2, mn, mx, 0};
		if(mn==0) {
//			printf("ERROR2\n");
		}
		return min(f1, f2);
	}
	else if(!b3) {
		vector<node> w1, w2, w3;
		int l1=0, l2=0, l3=0;
		int s1=0, s2=0, s3=0;
		for(node tmp:v) {
			int x=tmp.x;
			if((w1.empty() || w1[l1-1].x%x==0) && s1+x<=sum3) {
//				cout<<x<<" -> 1\n";
				w1.push_back(tmp);
				s1 += x;
				l1++;
			}
			else if((w2.empty() || w2[l2-1].x%x==0) && s2+x<=sum3) {
//				cout<<x<<" -> 2\n";
				w2.push_back(tmp);
				s2 += x;
				l2++;
			}
			else if((w3.empty() || w3[l3-1].x%x==0) && s3+x<=sum3) {
//				cout<<x<<" -> 3\n";
				w3.push_back(tmp);
				s3 += x;
				l3++;
			}
			else {
				return 0;
			}
		}
		int f1, f2, f3;
		f1 = funct(s1, w1);
		f2 = funct(s2, w2);
		f3 = funct(s3, w3);
		int mn = min(min(f1, f2), f3);
		int mx = max(max(f1, f2), f3);
		if(mn==0) {
//			printf("ERROR3\n");
		}
		ans[++m] = answer{3, mn, f1+f2+f3-mn-mx, mx};
		return min(min(f1, f2), f3);
	}
	else {
		return 0;
	}
	
}
void solve() {
	scanf("%lld",&n);
	vector<node> a;
	int sum=0;
	for(int i=1;i<=n;i++) {
		int x;
		scanf("%lld",&x);
		a.push_back(node{x, i});
		sum+=x;
	}
	sort(a.begin(), a.end(), cmp);
	m=0;
	if(funct(sum, a)) {
		printf("Yes\n");
		printf("%lld\n", m);
		for(int i=1;i<=m;i++) {
			if(ans[i].k==3) {
				printf("%lld %lld %lld %lld\n", ans[i].k, ans[i].k1, ans[i].k2, ans[i].k3);
			}
			else {
				printf("%lld %lld %lld\n", ans[i].k, ans[i].k1, ans[i].k2);
			}
		}
	}
	else {
		printf("No\n");
	}
}
signed main() {
//	freopen("1.in","r",stdin);
//	freopen("1.out","w",stdout);
	int T;
	scanf("%lld",&T);
	while(T--) solve();
	return 0;
}
/*
1
61
72 36 1 1 2 1 1 1 1 2 1 1 1 1 1 1 1 1 6 1 1 1 1 2 1 1 1 1 2 1 1 1 1 1 1 1 1 4 12 4 1 1 1 1 1 1 1 1 1 1 1 3 3 1 1 1 3 1 1 1 18 
*/