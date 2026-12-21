#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
ll t;
string a,b;
ll cnt[30][2];
void szzakioi()
{
	cin>>a>>b;
	for(int i=0;i<30;i++) cnt[i][0]=0,cnt[i][1]=0;
	for(int i=0;i<(int)(a.length());i++) cnt[a[i]-'a'+1][0]++;
	for(int i=0;i<(int)(b.length());i++) cnt[b[i]-'a'+1][1]++;
	bool exi=true;
	for(int i=0;i<30;i++)
		if((cnt[i][0]&1)!=(cnt[i][1]&1)) exi=false;
	if(exi) printf("1");
	else printf("0");
}
int main()
{
	ios::sync_with_stdio(false);cin.tie(0);
	cin>>t;
	while(t--) szzakioi();
	printf("\n");
	return 0;
}