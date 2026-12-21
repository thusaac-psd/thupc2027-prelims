const int SZ = 1 << 18;
template <typename U, typename V>
struct hash_map {
    struct data {
        U u;
        V v;
        int nex;
    };
    data e[SZ << 1];
    int h[SZ], cnt;
    inline int hash(U u) { return u & (SZ - 1); }
    inline bool count(U u) {
        int hu = hash(u);
        for (int i = h[hu]; i; i = e[i].nex)
            if (e[i].u == u) return 1;
        return 0;
    }
    inline void clear() {
        if (cnt <= (SZ >> 1))
            for (int i = 1; i <= cnt; i++) h[hash(e[i].u)] = 0;
        else
            memset(h, 0, sizeof(h));
        cnt = 0;
    }
    inline int size() { return cnt; }
    V& operator[](U u) {
        int hu = hash(u);
        for (int i = h[hu]; i; i = e[i].nex)
            if (e[i].u == u) return e[i].v;
        return e[++cnt] = (data){u, 0, h[hu]}, h[hu] = cnt, e[cnt].v;
    }
};
