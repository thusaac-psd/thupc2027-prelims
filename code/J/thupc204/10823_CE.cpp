#include <string>
#include <iostream>
#include <stack>
#include <cassert>
using namespace std;

bool unable(string_view s)
{
    bool flag = false;
    if(s[0] == s[1]) flag = true;
    if(s[s.size()-1] == s[s.size()-2]) flag = true;

    int cnt = 0;
    for(int i = 0;i < s.size();++i)
    {
        s[i] == 0 ? cnt = 0 : cnt += 1;
        if(cnt >= 3)
        {
            flag = true;
            break;
        }
    }
        
    return !flag;
}

void get_solution(const string & s)
{
    stack<size_t> stk;
    
}


void prepare_double_zero_at_first(const string & s, stack<size_t> & stk)
{
    size_t mask = 0;
    mask |= size_t(s[0] == 0);
    mask |= (size_t(s[1] == 0) << 1);

    switch(mask)
    {
        case 0b11: //both 0, ok
        {
            return;
        }
        case 0b00: //both 1,ok
        {
            if(s[2] == '1')
            {
                stk.push(1);
                safe_flip(s,0);
                safe_flip(s,2);
                safe_flip(s,1);
            }
            stk.push(0);
            safe_flip(s,0);
            safe_flip(s,1);
            return;
        }
        case 0b10: // 10...
        {

        }
    }
}




void deminish_one(const string & s, size_t one_pos, stack<size_t> & stk)
{
    assert(one_pos > 1 && s[one_pos - 1] == '0' && s[one_pos - 1] == '0');
    int mask = 0;
    if(one_pos + 1 < s.size() && s[one_pos + 1] == '1')
        mask |= 1;
    if(mask && one_pos + 2 < s.size() && s[one_pos + 2] == '1')
        mask |= (1 << 1);

    switch(mask)
    {
    case 0b00: demish_single_one(s,one_pos,stk);break;
    case 0b01: demish_double_one(s,one_pos,stk);break;
    case 0b11: demish_triple_one(s,one_pos,stk);break;
    default: break;
    }
}

void demish_single_one(const string & s, size_t one_pos, stack<size_t> & stk)
{
    // ...0010... <- ...1110... <- ...0000...
    stk.push(one_pos - 2);
    stk.push(one_pos - 1);

    safe_flip(one_pos);
}

void demish_triple_one(const string & s, size_t one_pos, stack<size_t> & stk)
{
    // ...00111... <- ...00000...
    stk.push(one_pos + 1);

    safe_flip(s,one_pos);
    safe_flip(s,one_pos + 1);
    safe_flip(s,one_pos + 2);
}


void deminish_double_one(const string & s, size_t one_pos, stack<size_t> & stk)
{
    // 00...0110 <- 11...1110 <- 11...0000... <- 00...0000...
    if(one_pos > 1)
    {
        stk.push(1);
        stk.push(one_pos);
        stk.push(0);
    }
    else
    {
        demish_single_one(one_pos);
        demish_single_one(one_pos + 1);
    }   
    
}



void safe_flip(const string & s, size_t pos)
{
    if(pos < 0 || pos >= s.size())
        return;
    
    bool is_zero = (s[pos] == '0');
    s[pos] = is_zero ? '1' : '0';
}


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    for(int i = 0;i < T; ++ i)
    {
        int n;
        cin >> n;

        string s;
        cin >> s;

        if(unable(s))
        {
            cout << "-1\n";
            continue;
        }
            
        get_solution(s);
    }


    return 0;
}
