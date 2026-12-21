#include <bits/stdc++.h>
using namespace std;
const int _ = 1e6 + 5;

string s1, s2, ss1, ss2;
char stk[_], top = 0;

bool cmp(char x, char y)
{
  return x < y;
}

void solve()
{
  cin >> s1 >> s2;
  sort(s1.begin(), s1.end(), cmp);
  sort(s2.begin(), s2.end(), cmp);
  ss1 = "", ss2 = "";
  int cnta1 = 0, cnta2 = 0;
  for (int i = 0; i < s1.size(); i++)
  {
    if (i == 0 || ss1.size() == 0)
      ss1 += s1[i];
    else
    {
      if (s1[i] == ss1.back())
      {
        cnta1 += 2;
        ss1.pop_back();
      }
      else
        ss1 += s1[i];
    }
  }
  for (int i = 0; i < s2.size(); i++)
  {
    if (i == 0 || ss2.size() == 0)
      ss2 += s2[i];
    else
    {
      if (s2[i] == ss2.back())
      {
        cnta2 += 2;
        ss2.pop_back();
      }
      else
        ss2 += s2[i];
    }
  }
  if (cnta1 - cnta2 & 1)
  {
    cout << "0";
    return;
  }
  if (ss1.size() != ss2.size())
  {
    cout << "0";
    return;
  }
  for (int i = 0; i < ss1.size(); i++)
  {
    if (ss1[i] != ss2[i])
    {
      cout << "0";
      return;
    }
  }
  cout << "1";
}

int main()
{
  ios::sync_with_stdio(0);
  cin.tie(0);
  int T;
  cin >> T;
  while (T--)
    solve();
  return 0;
}