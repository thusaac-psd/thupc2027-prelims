#include <functional>
#include <vector>

#include <cstddef>
#include <cstdint>

namespace cp::inline defs
{

using i8 = std::int8_t;
using u8 = std::uint8_t;
using i16 = std::int16_t;
using u16 = std::uint16_t;
using i32 = std::int32_t;
using u32 = std::uint32_t;
using i64 = std::int64_t;
using u64 = std::uint64_t;
using i128 = __int128;
using u128 = unsigned __int128;
using isize = std::ptrdiff_t;
using usize = std::size_t;
using f32 = float;
using f64 = double;

#define DEF_I(t) \
    inline t operator""_##t(unsigned long long x) { return (t)x; }
#define DEF_F(t) \
    inline t operator""_##t(long double x) { return (t)x; }
DEF_I(i8) DEF_I(i16) DEF_I(i32) DEF_I(i64) DEF_I(i128) DEF_I(isize)
DEF_I(u8) DEF_I(u16) DEF_I(u32) DEF_I(u64) DEF_I(u128) DEF_I(usize)
DEF_F(f32) DEF_F(f64)
#undef DEF_I
#undef DEF_F
}  // namespace cp::inline defs
#include <algorithm>
#include <cctype>
#include <cerrno>
#include <charconv>
#include <concepts>
#include <cstdio>
#include <cstring>
#include <format>
#include <optional>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>

#if defined(_WIN32)
#include <io.h>
#elif __has_include(<unistd.h>)
#include <unistd.h>
#endif

#ifdef __linux__
#include <sys/mman.h>
#include <sys/stat.h>
#endif

#ifndef CP_FASTIO_AUTO_FLUSH
#define CP_FASTIO_AUTO_FLUSH 1
#endif

namespace cp
{

constexpr size_t IN_BUF_SIZE = 1 << 16;
constexpr size_t OUT_BUF_SIZE = 1 << 16;

#ifndef CP_FORMAT_STRING
#define CP_FORMAT_STRING
template <size_t N>
struct FixedString {
    char s[N];
    consteval FixedString(const char (&str)[N]) { std::ranges::copy(str, s); }
    constexpr auto view() const { return std::string_view{s, N - 1}; }
};

template <FixedString S>
struct FormatString {
    constexpr operator auto() const { return S.view(); }
};

namespace literals
{

template <FixedString S>
inline consteval auto operator""_fmt() {
    return FormatString<S>{};
}

}  // namespace literals
#endif

class FastIOBase {
protected:
    FILE* _target;
    char* _buf = nullptr;
    char* _end = nullptr;
    char* _pos = nullptr;

public:
    FastIOBase(FILE* target): _target(target) {}
};

class FastInput final: FastIOBase {
private:
    struct ReadIterator {
        [[gnu::always_inline]] auto& operator++() {
            return (++_t->_pos == _t->_end ? _t->sync() : void{}), *this;
        }
        void operator++(int) { ++*this; }
        int operator*() const {
            return eof() ? EOF : static_cast<unsigned char>(*_t->_pos);
        }
        bool eof() const { return _t->_pos == _t->_end; }
        void skipws() {
            while (!eof() && **this <= 32) ++*this;
        }
        ReadIterator(FastInput* t): _t(t) {
            if (_t->_pos == _t->_end) _t->sync();
        }

        FastInput* _t = nullptr;
    };

    bool _eof = false;

public:
    FastInput(FILE* target): FastIOBase(target) {
#ifdef __linux__
        int fd = fileno(target);
        struct stat sb;
        if (fstat(fd, &sb) == 0 && S_ISREG(sb.st_mode) && sb.st_size > 0) {
            _pos = _buf =
                (char*)mmap(nullptr, sb.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
            if (_buf != MAP_FAILED) {
                _end = _buf + sb.st_size;
                _eof = true;
                return;
            }
        }
#endif
        _buf = new char[IN_BUF_SIZE + 1];
        _pos = _end = _buf;
    }

    void sync() {
        if (_eof) return;
#if defined(_WIN32)
        int n = ::_read(::_fileno(_target), _buf, IN_BUF_SIZE);
        if (n < 0) n = 0;
#elif defined(_POSIX_VERSION)
        ssize_t n;
        do {
            n = ::read(::fileno(_target), _buf, IN_BUF_SIZE);
        } while (n < 0 && errno == EINTR);
        if (n < 0) n = 0;
#else
        auto n =
            std::fgets(_buf, IN_BUF_SIZE + 1, _target) ? std::strlen(_buf) : 0;
#endif
        _pos = _buf;
        _end = _buf + n;
        _eof = _pos == _end;
    }

    bool eof() const { return _eof && _pos == _end; }
    operator bool() const { return !eof(); }

    template <std::integral T>
    std::optional<T> scan() {
        ReadIterator it(this);
        bool neg = false;
        it.skipws();
        if constexpr (std::is_signed_v<T>) {
            if (*it == '-') neg = true, it++;
            else if (*it == '+') it++;
        }
        if (!std::isdigit(*it)) return std::nullopt;
        T res = 0;
        do res = res * 10 + (*it ^ 48), it++;
        while (std::isdigit(*it));
        return neg ? -res : res;
    }

    template <std::same_as<std::string> T>
    std::optional<T> scan() {
        ReadIterator it(this);
        it.skipws();
        if (it.eof()) return std::nullopt;
        T res{};
        do res.push_back(*it), it++;
        while (std::isgraph(*it));
        return res;
    }

    template <std::floating_point T>
    std::optional<T> scan() {
        ReadIterator it(this);
        T res = 0;
        bool neg = false, ok = false;
        it.skipws();
        if (*it == '-') neg = true, it++;
        else if (*it == '+') it++;
        if (std::isdigit(*it)) {
            ok = true;
            do res = res * 10 + (*it ^ 48), it++;
            while (std::isdigit(*it));
        }
        if (*it == '.' && std::isdigit(*(++it))) {
            ok = true;
            T mul = 0.1;
            do res += mul * (*it ^ 48), mul *= 0.1, it++;
            while (std::isdigit(*it));
        }
        return ok ? std::optional(neg ? -res : res) : std::nullopt;
    }

    template <typename... Args>
        requires(sizeof...(Args) > 1)
    auto scan() {
        using RetT = std::optional<std::tuple<Args...>>;
        auto helper = [this](auto& self, auto&&... args) -> RetT {
            constexpr auto I = sizeof...(args);
            if constexpr (I == sizeof...(Args)) {
                return std::tuple(std::forward<decltype(args)>(args)...);
            } else {
                auto val =
                    this->scan<std::tuple_element_t<I, std::tuple<Args...>>>();
                if (!val) return std::nullopt;
                return self(
                    self, std::forward<decltype(args)>(args)...,
                    std::move(val).value()
                );
            }
        };
        return helper(helper);
    }
};

class FastOutput final: FastIOBase {
private:
    struct WriteIterator {
        using difference_type = ptrdiff_t;

        [[gnu::always_inline]] WriteIterator& operator=(char c) {
            if (_t->_pos == _t->_end) _t->sync();
            *_t->_pos++ = c;
            return *this;
        }
        WriteIterator& operator++() { return *this; }
        auto& operator++(int) { return *this; }
        auto& operator*() { return *this; }

        FastOutput* _t;
    };

    void reserve(size_t size) {
        if (size > size_t(_end - _pos)) sync();
    }

public:
    FastOutput(FILE* target): FastIOBase{target} {
        _pos = _buf = new char[OUT_BUF_SIZE];
        _end = _buf + OUT_BUF_SIZE;
    }
    ~FastOutput() { flush(); }

    void sync() {
        if (_pos == _buf) return;
        std::fwrite(_buf, 1, _pos - _buf, _target);
        _pos = _buf;
    }

    void flush() {
        sync();
        std::fflush(_target);
    }

    void print(char c) { WriteIterator{this} = c; }

    template <FixedString S, typename... Args>
    void print(FormatString<S> fmt, Args&&... args) {
        using std::format_to;
        format_to(WriteIterator{this}, fmt, std::forward<Args>(args)...);
    }

    template <typename T>
        requires std::integral<T> || std::floating_point<T>
    void print(T x) {
        reserve(64);
        _pos = std::to_chars(_pos, _end, x).ptr;
    }

    template <std::convertible_to<std::string_view> T>
    void print(T&& x) {
        auto s = std::string_view(x);
        if (s.size() >= OUT_BUF_SIZE) {
            sync();
            fwrite(s.data(), 1, s.size(), _target);
        } else {
            reserve(s.size());
            _pos = std::ranges::copy(s, _pos).out;
        }
    }

    template <typename First, typename... Args>
        requires(sizeof...(Args) > 0)
    void print(First&& first, Args&&... args) {
        print(first), print(' '), print(args...);
    }

    template <typename... Args>
    void println(Args&&... args) {
        if constexpr (sizeof...(Args) > 0) print(args...);
        print('\n');
        if constexpr (CP_FASTIO_AUTO_FLUSH) flush();
    }

    template <typename... Args>
    void printsp(Args&&... args) {
        if constexpr (sizeof...(Args) > 0) print(args...);
        print(' ');
    }
};

inline cp::FastInput qin(stdin);
inline cp::FastOutput qout(stdout);

}  // namespace cp

#include <emmintrin.h>




namespace cp
{

namespace detail
{

template <typename F, typename S>
struct SignatureCheck: std::false_type {};

template <typename F, typename R, typename... Args>
    requires std::invocable<F, Args...> &&
    (std::same_as<R, void> ||
     std::convertible_to<std::invoke_result_t<F, Args...>, R>)
struct SignatureCheck<F, R(Args...)>: std::true_type {};

}  // namespace detail

template <typename F, typename S>
concept Fn = detail::SignatureCheck<const F&, S>::value;

template <typename F, typename S>
concept FnMut = detail::SignatureCheck<F&, S>::value;

template <typename F, typename S>
concept FnOnce = detail::SignatureCheck<F&&, S>::value;

template <typename T, typename R, typename S>
concept PairLike = (std::tuple_size_v<T> == 2) && requires(T p) {
    { get<0>(p) } -> std::convertible_to<R>;
    { get<1>(p) } -> std::convertible_to<S>;
};

template <typename T>
concept ArithmeticLike = requires(T x) {
    T{0};
    { x + x } -> std::convertible_to<T>;
    { x - x } -> std::convertible_to<T>;
    { x * x } -> std::convertible_to<T>;
    { x / x } -> std::convertible_to<T>;
    { -x } -> std::convertible_to<T>;
};

}  // namespace cp

namespace cp
{

namespace detail
{

enum SlotType : u8 {
    Empty = 0b10000000,
    Deleted = 0b10000001,
    Sentinel = 0b10000010,
};

alignas(16) inline const u8 default_ctrl[16]{
    Empty, Empty, Empty, Empty, Empty, Empty, Empty, Empty,
    Empty, Empty, Empty, Empty, Empty, Empty, Empty, Sentinel,
};

#pragma GCC push_options
#pragma GCC target("sse2")
template <
    typename Key,
    typename Mapped,
    FnMut<usize(const Key&)> Hash = std::hash<Key>,
    FnMut<bool(const Key&, const Key&)> Eq = std::equal_to<Key>,
    typename Alloc = std::allocator<std::pair<const Key, Mapped>>
>
class FlatHashMap {
private:
    using Slot = std::pair<const Key, Mapped>;
    struct alignas(Slot) AlignedBlock {};

    using SlotAlloc = std::allocator_traits<Alloc>::template rebind_alloc<Slot>;
    using SlotAllocTraits = std::allocator_traits<SlotAlloc>;

    using BlockAlloc =
        std::allocator_traits<Alloc>::template rebind_alloc<AlignedBlock>;
    using BlockAllocTraits = std::allocator_traits<BlockAlloc>;

    template <bool is_const>
    class Iterator {
        friend class FlatHashMap;

    private:
        using CtrlPtr = std::conditional_t<is_const, const u8*, u8*>;
        using SlotPtr = std::conditional_t<is_const, const Slot*, Slot*>;
        CtrlPtr _ctrl;
        SlotPtr _data;

        Iterator(CtrlPtr ctrl, SlotPtr data) noexcept:
            _ctrl(ctrl), _data(data) {
            while (*_ctrl == Empty || *_ctrl == Deleted) {
                _ctrl++;
                _data++;
            }
        }

    public:
        using value_type = Slot;
        using difference_type = isize;
        using reference =
            std::conditional_t<is_const, const value_type&, value_type&>;
        using pointer =
            std::conditional_t<is_const, const value_type*, value_type*>;

        Iterator() = default;
        reference operator*() const noexcept {
            return reinterpret_cast<reference>(*_data);
        }
        pointer operator->() const noexcept {
            return reinterpret_cast<pointer>(_data);
        }
        Iterator& operator++() noexcept {
            return *this = Iterator{_ctrl + 1, _data + 1};
        }
        Iterator operator++(int) noexcept {
            auto tmp = *this;
            ++*this;
            return tmp;
        }
        bool operator==(const Iterator& other) const noexcept {
            return _ctrl == other._ctrl;
        }
        bool operator!=(const Iterator& other) const noexcept {
            return _ctrl != other._ctrl;
        }
    };

    struct HashValue {
        u8 h;
        usize p;
    };

    static usize block_num(usize cap) {
        constexpr usize B = alignof(Slot);
        return (cap * sizeof(Slot) + cap + 16 + B - 1) / B;
    }

    HashValue do_hash(const Key& key) const {
        auto raw_hash = _hash(key);
        return HashValue{u8(raw_hash & 0x7F), (raw_hash >> 7) & _capacity};
    }

    void realloc(usize cap) {
        _capacity = cap;
        auto ptr = reinterpret_cast<std::byte*>(
            BlockAllocTraits::allocate(_block_alloc, block_num(cap))
        );
        _data = reinterpret_cast<Slot*>(ptr);
        _ctrl = reinterpret_cast<u8*>(ptr + sizeof(Slot) * cap);
    }

    void rehash(usize new_cap) {
        auto old_data = _data;
        auto old_ctrl = _ctrl;
        auto old_cap = _capacity;

        realloc(new_cap);
        _size = 0;
        _growth_left = _capacity * 7 / 8;
        std::memset(_ctrl, Empty, new_cap + 16);
        _ctrl[new_cap] = Sentinel;

        // move old data
        if (old_data) {
            for (usize i = 0; i < old_cap; i += 16) {
                auto v = _mm_loadu_si128((const __m128i*)(old_ctrl + i));
                for (u16 m = ~_mm_movemask_epi8(v); m > 0; m &= (m - 1)) {
                    auto old_idx = i + std::countr_zero(m);
                    auto& slot = old_data[old_idx];
                    auto hsh = do_hash(slot.first);
                    auto [_, new_idx] = lookup<true, true>(hsh, slot.first);
                    emplace_at(new_idx, hsh.h, std::move(slot));
                    SlotAllocTraits::destroy(_slot_alloc, &slot);
                }
            }
            auto old_block_num = block_num(old_cap);
            BlockAllocTraits::deallocate(
                _block_alloc, reinterpret_cast<AlignedBlock*>(old_data),
                old_block_num
            );
        }
    }

    template <bool need_insert_idx, bool on_init>
    std::pair<bool, usize> lookup(HashValue hsh, const Key& k) const {
        constexpr usize npos = -1;
        auto v_h = _mm_set1_epi8(hsh.h);
        auto v_e = _mm_set1_epi8(Empty);
        auto v_d = _mm_set1_epi8(Deleted);
        usize insert_idx = npos;
        for (usize i = hsh.p;; i = (i + 16) & _capacity) {
            auto v = _mm_loadu_si128((const __m128i*)(_ctrl + i));
            if constexpr (!on_init) {
                // check match place
                u16 m_h = _mm_movemask_epi8(_mm_cmpeq_epi8(v_h, v));
                for (; m_h != 0; m_h &= (m_h - 1)) {
                    auto offset = std::countr_zero(m_h);
                    usize idx = (i + offset) & _capacity;
                    if (_eq(_data[idx].first, k)) return {true, idx};
                }
                // check available insert index
                if (insert_idx == npos) {
                    u16 m_d = _mm_movemask_epi8(_mm_cmpeq_epi8(v_d, v));
                    if (m_d != 0) {
                        auto offset = std::countr_zero(m_d);
                        insert_idx = (i + offset) & _capacity;
                    }
                }
            }
            // check empty index
            u16 m_e = _mm_movemask_epi8(_mm_cmpeq_epi8(v_e, v));
            if (m_e != 0) {
                if constexpr (need_insert_idx) {
                    if (insert_idx != npos) return {false, insert_idx};
                    auto offset = std::countr_zero(m_e);
                    return {false, (i + offset) & _capacity};
                } else {
                    return {false, npos};
                }
            }
        }
    }

    template <typename... Args>
    void emplace_at(usize idx, u8 h, Args&&... args) {
        SlotAllocTraits::construct(
            _slot_alloc, _data + idx, std::forward<Args>(args)...
        );
        if (_ctrl[idx] == Empty) _growth_left--;
        _size++;
        _ctrl[idx] = h;
        if (idx < 15) _ctrl[_capacity + 1 + idx] = h;
    }

    Slot erase_at(usize idx) {
        auto res = std::move(_data[idx]);
        SlotAllocTraits::destroy(_slot_alloc, _data + idx);
        _size--;
        _ctrl[idx] = Deleted;
        if (idx < 15) _ctrl[_capacity + 1 + idx] = Deleted;
        return res;
    }

    void try_rehash() {
        if (_capacity == 0) {
            rehash(15);
        } else if (_growth_left == 0) {
            rehash(std::bit_ceil(_size * 2 + 1) - 1);
        }
    }

    usize _size{0};
    usize _capacity{0};
    usize _growth_left{0};
    Slot* _data{nullptr};
    u8* _ctrl{const_cast<u8*>(default_ctrl)};

    [[no_unique_address]] mutable Hash _hash;
    [[no_unique_address]] mutable Eq _eq;
    [[no_unique_address]] BlockAlloc _block_alloc;
    [[no_unique_address]] SlotAlloc _slot_alloc;

public:
    using key_type = Key;
    using mapped_type = Mapped;
    using value_type = Slot;
    using size_type = usize;
    using allocator_type = Alloc;
    using iterator = Iterator<false>;
    using const_iterator = Iterator<true>;

    FlatHashMap(Hash hash = {}, Eq eq = {}, const Alloc& alloc = {}) noexcept:
        _hash(std::move(hash)),
        _eq(std::move(eq)),
        _block_alloc(alloc),
        _slot_alloc(alloc) {}
    FlatHashMap(FlatHashMap&& other) noexcept { swap(other); }
    FlatHashMap(const FlatHashMap& other):
        _hash(other._hash),
        _eq(other._eq),
        _block_alloc(other._block_alloc),
        _slot_alloc(other._slot_alloc) {
        if (!other._data) return;

        realloc(other._capacity);
        _size = other._size;
        _growth_left = other._growth_left;

        std::memcpy(_ctrl, other._ctrl, _capacity + 16);
        for (usize i = 0; i < _capacity; i += 16) {
            auto v = _mm_loadu_si128((const __m128i*)(_ctrl + i));
            for (u16 m = ~_mm_movemask_epi8(v); m > 0; m &= (m - 1)) {
                auto idx = i + std::countr_zero(m);
                SlotAllocTraits::construct(
                    _slot_alloc, _data + idx, other._data[idx]
                );
            }
        }
    }
    auto& operator=(FlatHashMap&& other) noexcept {
        if (this != &other) swap(other);
        return *this;
    }
    auto& operator=(const FlatHashMap& other) {
        if (this != &other) FlatHashMap(other).swap(*this);
        return *this;
    }

    ~FlatHashMap() {
        if (_data) {
            for (usize i = 0; i < _capacity; i += 16) {
                auto v = _mm_loadu_si128((const __m128i*)(_ctrl + i));
                for (u16 m = ~_mm_movemask_epi8(v); m > 0; m &= (m - 1)) {
                    auto idx = i + std::countr_zero(m);
                    SlotAllocTraits::destroy(_slot_alloc, _data + idx);
                }
            }
            auto n = block_num(_capacity);
            BlockAllocTraits::deallocate(
                _block_alloc, reinterpret_cast<AlignedBlock*>(_data), n
            );
        }
    }

    void swap(FlatHashMap& other) noexcept {
        std::swap(_size, other._size);
        std::swap(_capacity, other._capacity);
        std::swap(_growth_left, other._growth_left);
        std::swap(_data, other._data);
        std::swap(_ctrl, other._ctrl);
        std::swap(_hash, other._hash);
        std::swap(_eq, other._eq);
        std::swap(_block_alloc, other._block_alloc);
        std::swap(_slot_alloc, other._slot_alloc);
    }

    auto begin() noexcept { return iterator(_ctrl, _data); }
    auto end() noexcept {
        return iterator(_ctrl + _capacity, _data + _capacity);
    }
    auto begin() const noexcept { return const_iterator(_ctrl, _data); }
    auto end() const noexcept {
        return const_iterator(_ctrl + _capacity, _data + _capacity);
    }

    mapped_type* get(const key_type& k) noexcept {
        auto [fl, idx] = lookup<false, false>(do_hash(k), k);
        return fl ? &_data[idx].second : nullptr;
    }
    const mapped_type* get(const key_type& k) const noexcept {
        auto [fl, idx] = lookup<false, false>(do_hash(k), k);
        return fl ? &_data[idx].second : nullptr;
    }

    iterator find(const key_type& k) noexcept {
        auto [fl, idx] = lookup<false, false>(do_hash(k), k);
        if (!fl) return end();
        return iterator(_ctrl + idx, _data + idx);
    }
    const_iterator find(const key_type& k) const noexcept {
        auto [fl, idx] = lookup<false, false>(do_hash(k), k);
        if (!fl) return end();
        return const_iterator(_ctrl + idx, _data + idx);
    }

    std::optional<iterator> insert(value_type value) {
        return emplace(std::move(value));
    }
    template <typename... Args>
        requires std::constructible_from<value_type, Args&&...>
    std::optional<iterator> emplace(Args&&... args) {
        Slot value(std::forward<Args>(args)...);
        try_rehash();
        auto hsh = do_hash(value.first);
        auto [fl, idx] = lookup<true, false>(hsh, value.first);
        if (fl) return std::nullopt;
        emplace_at(idx, hsh.h, std::move(value));
        return iterator(_ctrl + idx, _data + idx);
    }

    iterator try_insert(key_type key, mapped_type value) {
        return try_emplace(std::move(key), std::move(value));
    }
    template <typename... Args>
        requires std::constructible_from<Mapped, Args&&...>
    iterator try_emplace(key_type key, Args&&... args) {
        try_rehash();
        auto hsh = do_hash(key);
        auto [fl, idx] = lookup<true, false>(hsh, key);
        if (!fl)
            emplace_at(
                idx, hsh.h, std::piecewise_construct,
                std::forward_as_tuple(std::move(key)),
                std::forward_as_tuple(std::forward<Args>(args)...)
            );
        return iterator(_ctrl + idx, _data + idx);
    }
    template <FnMut<Mapped()> F>
    iterator try_insert_with(key_type key, F f) {
        try_rehash();
        auto hsh = do_hash(key);
        auto [fl, idx] = lookup<true, false>(hsh, key);
        if (!fl) emplace_at(idx, hsh.h, std::move(key), f());
        return iterator(_ctrl + idx, _data + idx);
    }

    bool erase(const key_type& k) {
        auto hsh = do_hash(k);
        auto [fl, idx] = lookup<false, false>(hsh, k);
        if (!fl) return false;
        erase_at(idx);
        return true;
    }
    void erase(iterator it) { erase_at(it._ctrl - _ctrl); }

    bool empty() const noexcept { return _size == 0; }
    usize size() const noexcept { return _size; }
    void clear() { FlatHashMap().swap(*this); }
};
#pragma GCC pop_options

}  // namespace detail

using detail::FlatHashMap;

}  // namespace cp
#include <cassert>
#include <random>
#include <stdexcept>


namespace cp
{

namespace detail
{

#define C inline constexpr
struct MontInfo {
    u32 P, P2 = P * 2, P_INV = [](u32 P) {
        u32 x = P % 2;
        for (int i = 0; i < 5; i++) x *= (2u - P * x);
        return -x;
    }(P);
    u32 R = (1ull << 32) % P, R2 = (u64)R * R % P, R3 = (u64)R2 * R % P;

    C u32 to_mont(u32 x) const { return mul(x, R2); }
    C u32 from_mont(u32 x) const { return x = redc(x), x < P ? x : x - P; }
    C u32 redc(u64 t) const { return (t + u64(u32(t) * P_INV) * P) >> 32; }
    C u32 add(u32 x, u32 y) const { return x += y, x >= P2 ? x - P2 : x; }
    C u32 sub(u32 x, u32 y) const { return x < y ? x + P2 - y : x - y; }
    C u32 mul(u32 x, u32 y) const { return redc(u64(x) * y); }
    C u32 inv(u32 a) const {
        i64 c = a, x = 1, y = 0, t;
        for (i64 b = P; b; std::swap(c, b), std::swap(x, y))
            t = c / b, c -= t * b, x -= t * y;
        return mul(x < 0 ? x + P : x, R3);
    }
};

template <typename D>
class ModintBase {
public:
    C ModintBase(): _val{0} {}
    C ModintBase(i32 x): _val{m.to_mont(x + (1 << 31) / m.P * m.P)} {}
    C ModintBase(u32 x): _val{m.to_mont(x)} {}
    C ModintBase(i64 x): _val{m.to_mont(x % m.P + m.P)} {}
    C ModintBase(u64 x): _val{m.to_mont(x % m.P)} {}
    C bool operator==(D other) const {
        u32 delta = _val >= other._val ? _val - other._val : other._val - _val;
        return delta == 0 || delta == m.P;
    }
    C bool operator!=(D other) const { return !(*this == other); }
    C u32 operator()() const { return m.from_mont(_val); }
    C D inv() const { return D(0, m.inv(_val)); }
    C D strict() const { return D(0, _val < m.P ? _val : _val - m.P); }
    C u32 raw() const { return _val; }

#define DEF_OP_ARI(op, expr)                                        \
    friend C D operator op(D lhs, D rhs) { return lhs op## = rhs; } \
    C D& operator op## = (D rhs) { return _val = (expr), *this; }
#define DEF_OP_INC(op, expr)                            \
    C D& operator op() { return _val = (expr), *this; } \
    C D operator op(int) {                              \
        D res(*this);                                   \
        return op(*this), res;                          \
    }
#define DEF_OP_UNARY(op, expr) \
    C D operator op() const { return D(0, (expr)); }

    DEF_OP_ARI(+, m.add(_val, rhs._val))
    DEF_OP_ARI(-, m.sub(_val, rhs._val))
    DEF_OP_ARI(*, m.mul(_val, rhs._val))
    DEF_OP_ARI(/, m.mul(_val, m.inv(rhs._val)))
    DEF_OP_INC(++, m.add(_val, m.R))
    DEF_OP_INC(--, m.sub(_val, m.R))
    DEF_OP_UNARY(+, _val)
    DEF_OP_UNARY(-, _val ? m.P2 - _val : 0)

#undef DEF_OP_ARI
#undef DEF_OP_INC
#undef DEF_OP_UNARY

private:
    static C const MontInfo& m = D::mont;

    C ModintBase(int, u32 x): _val{x} {}
    C operator D() const { return *static_cast<const D*>(this); }
    C operator D&() { return *static_cast<D*>(this); }

    u32 _val;
};

}  // namespace detail

template <typename T>
concept Modint = std::derived_from<T, detail::ModintBase<T>>;

template <u32 P>
struct SModint: detail::ModintBase<SModint<P>> {
    static_assert(P > 0 && P < (1 << 30), "P must be in [0, 2^{30})");

    static C detail::MontInfo mont{P};
    using detail::ModintBase<SModint<P>>::ModintBase;
};

struct DModint: public detail::ModintBase<DModint> {
    inline static detail::MontInfo mont{998244353};
    using detail::ModintBase<DModint>::ModintBase;

    static void set_mod(u32 P) {
        if (P == 0 || P >= (1 << 30))
            throw std::out_of_range("P must be in [0, 2^{30})");
        mont = detail::MontInfo{P};
    }
    static u32 get_mod() { return mont.P; }
};

template <Modint T, std::integral U>
C T pow(T x, U y) {
    if (y < 0) return pow(x.inv(), std::make_signed_t<U>(-y));
    T res{1};
    for (; y; y >>= 1, x = x * x)
        if (y & 1) res = res * x;
    return res;
}

template <Modint T>
C int legendre(T x) {
    auto r = pow(x, (x.mont.P - 1) / 2)();
    return r == x.mont.P - 1 ? -1 : r;
}

template <Modint T>
C std::optional<T> sqrt(T x) {
    static std::default_random_engine rng(std::random_device{}());
    if (x == T{0}) return x;
    if (legendre(x) != 1) return std::nullopt;
    T r{}, g{};
    do r = rng(), g = r * r - x;
    while (legendre(g) != -1);
    auto mul = [&](auto& x, auto& y) {
        return std::pair{x.second * y.second * g + x.first * y.first,
                         x.first * y.second + y.first * x.second};
    };
    std::pair<T, T> res{1, 0}, base{r, 1};
    for (u32 t = (x.mont.P + 1) / 2; t; t >>= 1) {
        if (t & 1) res = mul(res, base);
        base = mul(base, base);
    }
    return res.first;
}

#undef C

}  // namespace cp

using namespace cp::defs;
using cp::qin, cp::qout;

constexpr i32 MAXN = 2e3, MOD = 1e9 + 7;
using Mint = cp::SModint<MOD>;

i32 n, K, a[MAXN + 5], dis[MAXN + 5][MAXN + 5];
std::vector<i32> G[MAXN + 5];

// K > 0
Mint solve1() {
    Mint ans = n;
    for (i32 s = 1; s <= n; s++) {
        auto dfs = [&](auto&& self, i32 u, i32 d, i32 fa) -> void {
            if (u != s && a[u] - a[s] == d + K) ans++;
            for (auto& v: G[u]) {
                if (v != fa) self(self, v, d + 1, u);
            }
        };
        dfs(dfs, s, 0, 0);
    }
    return ans;
}

// K = 0
Mint solve2() {
    Mint ans = 0;
    for (i32 s = 1; s <= n; s++) {
        auto dfs = [&](auto&& self, i32 u, Mint cur, i32 d, i32 fa) -> void {
            if (a[u] - a[s] == d) {
                ans += cur;
                if (u != s) cur *= 2;
            }
            for (auto& v: G[u]) {
                if (v != fa) self(self, v, cur, d + 1, u);
            }
        };
        dfs(dfs, s, 1, 0, 0);
    }
    return ans;
}

struct PairHash {
    template <typename T, typename U>
    usize operator()(const std::pair<T, U>& p) const {
        usize x = std::hash<T>{}(p.first);
        usize y = std::hash<U>{}(p.second);
        return splitmix(x) ^ splitmix(y);
    }

    static u64 splitmix(u64 z) {
        z += 0x9e3779b97f4a7c15;
        z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9;
        z = (z ^ (z >> 27)) * 0x94d049bb133111eb;
        return z ^ (z >> 31);
    }
};

// K < 0
Mint solve3() {
    if (K % 2 != 0) return solve1();
    i32 K = -::K;
    Mint ans = n;
    cp::FlatHashMap<std::pair<i32, i32>, i32, PairHash> bk;
    for (i32 s = 1; s <= n; s++) {
        std::vector<i32> stk;
        bk.clear();
        auto dfs1 = [&](auto&& self, i32 u, i32 d, i32 fa) -> void {
            stk.push_back(u);
            if (d >= K / 2) {
                i32 x = stk[stk.size() - 1 - (K / 2 - 1)];
                if (a[x] != a[s] || x > s) {
                    bk.try_insert({x, a[u]}, 0)->second++;
                }
            }
            for (auto& v: G[u]) {
                if (v != fa) self(self, v, d + 1, u);
            }
            stk.pop_back();
        };
        auto dfs2 = [&](auto&& self, i32 u, i32 d, Mint cur, i32 fa) -> void {
            if (d < K / 2) {
                for (auto& v: G[u]) {
                    if (v != fa) self(self, v, d + 1, cur, u);
                }
                return;
            }
            std::vector<i32> son;
            for (auto& v: G[u]) {
                if (v != fa) son.push_back(v);
            }
            if (!son.empty()) {
                i32 x = a[s] + d - K / 2, sz = son.size();
                std::vector<Mint> val(sz), pre(sz), suf(sz);
                for (i32 i = 0; i < sz; i++) {
                    i32 v = son[i];
                    auto ptr = bk.get({v, x});
                    val[i] = ptr ? *ptr + 1 : 1;
                }
                pre.front() = suf.back() = 1;
                for (i32 i = 0; i + 1 < sz; i++) pre[i + 1] = pre[i] * val[i];
                for (i32 i = sz - 1; i > 0; i--) suf[i - 1] = suf[i] * val[i];
                for (i32 i = 0; i < sz; i++) {
                    self(self, son[i], d + 1, cur * pre[i] * suf[i], u);
                }
                Mint mul = 1;
                for (auto& i: val) mul *= i;
                ans += cur * (mul - 1);
            }
        };
        dfs1(dfs1, s, 0, 0);
        dfs2(dfs2, s, 0, 1, 0);
    }
    return ans;
}

void solve() {
    std::tie(n, K) = qin.scan<i32, i32>().value();
    for (i32 i = 1; i < n; i++) {
        auto [u, v] = qin.scan<i32, i32>().value();
        G[u].push_back(v);
        G[v].push_back(u);
    }
    for (i32 i = 1; i <= n; i++) a[i] = qin.scan<i32>().value();
    qout.println((K > 0 ? solve1() : K < 0 ? solve3() : solve2())());

    // clean
    for (i32 i = 1; i <= n; i++) G[i].clear();
}

int main() {
    u32 T = qin.scan<u32>().value();
    while (T--) solve();
    return 0;
}
/*
1
3 1
1 2
2 3
-1 1 2

*/