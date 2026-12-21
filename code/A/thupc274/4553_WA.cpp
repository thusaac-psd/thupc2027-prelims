#include <bits/stdc++.h>
using namespace std;
int T, cnt[26];
std::string a,b;
void work()
{
    std::cin>>a>>b;
	for (int i = 0; i < 26; i++) cnt[i] = 0;
	for (int i = 0;i<(int)a.size(); i++) cnt[a[i] - 'a']++;
	for (int i = 0;i<(int)b.size(); i++) cnt[b[i] - 'a']--;
	for (int i = 0; i < 26; i++)
		if (cnt[i] % 2 == 1)
		{
			std::cout<<0;
			return;
		}
	std::cout<<1;
}
int main()
{
	std::ios::sync_with_stdio(false);
	std::cin.tie(0);
	std::cout.tie(0);
    std::cin>>T;
    while (T--)
        work();
    return 0;
}
