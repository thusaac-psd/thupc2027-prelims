template < class U, class V, class H = hash < U > > class hash_table
{
    constexpr static int L = 20, N = 1 << L;
    int p[N], c; bitset < N > o; U u[N]; V v[N];
    inline int h(const U &x)const
    {
        static const unsigned long long d = chrono::system_clock::now().time_since_epoch().count();
        int i = ( ( H()(x) + d ) * 11995408973635179863ull ) >> ( 64 - L );
        while ( o.test(i) && x != u[i] ) ++i &= N - 1; return i;
    }
public:
    inline int size()const { return c; }
    inline bool empty()const { return !c; }
    inline void clear() { if ( c < ( N >> 7 ) ) while ( c ) o.reset(p[--c]); else c = 0, o.reset(); }
    inline bool count(const U &x)const { return o.test(h(x)); }
    inline V get(const U &x, const V &y = V{})const { int i = h(x); return o.test(i) ? v[i] : y; }
    inline V &operator[](const U &x)
    {
        int i = h(x); if ( o.test(i) ) return v[i];
        return o.set(i), p[c++] = i, u[i] = x, v[i] = V{};
    }
};