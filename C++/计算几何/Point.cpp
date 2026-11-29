// 基础点与向量，直接复制到计算几何代码最前面

using ld = long double;

inline constexpr ld EPS = 1e-12L;
inline const ld PI = acosl(-1.0L);

auto sgn(ld x) -> int {
    return (x > EPS) - (x < -EPS);
}

auto eq(ld x, ld y) -> bool {
    return sgn(x - y) == 0;
}

struct Point {
    ld x = 0, y = 0;

    auto operator+(const Point& p) const -> Point {
        return {x + p.x, y + p.y};
    }

    auto operator-(const Point& p) const -> Point {
        return {x - p.x, y - p.y};
    }

    auto operator*(ld k) const -> Point {
        return {x * k, y * k};
    }

    auto operator/(ld k) const -> Point {
        return {x / k, y / k};
    }

    auto operator<(const Point& p) const -> bool {
        return x != p.x ? x < p.x : y < p.y;
    }

    auto operator==(const Point& p) const -> bool {
        return x == p.x && y == p.y;
    }
};

auto operator*(ld k, const Point& p) -> Point {
    return p * k;
}

auto dot(const Point& a, const Point& b) -> ld {
    return a.x * b.x + a.y * b.y;
}

auto cross(const Point& a, const Point& b) -> ld {
    return a.x * b.y - a.y * b.x;
}

auto cross(const Point& o, const Point& a, const Point& b) -> ld {
    return cross(a - o, b - o);
}

auto norm2(const Point& p) -> ld {
    return dot(p, p);
}

auto length(const Point& p) -> ld {
    return sqrtl(max<ld>(0, norm2(p)));
}

auto dist(const Point& a, const Point& b) -> ld {
    return length(a - b);
}

auto same(const Point& a, const Point& b) -> bool {
    return eq(a.x, b.x) && eq(a.y, b.y);
}

auto perp(const Point& p) -> Point {
    return {-p.y, p.x};
}

auto rotate(const Point& p, ld rad) -> Point {
    auto c = cosl(rad), s = sinl(rad);
    return {p.x * c - p.y * s, p.x * s + p.y * c};
}

// 用法说明：
// Point 同时表示点和向量，b-a 表示从 a 指向 b 的向量。
// dot(a,b) 是点积；cross(a,b) 是叉积。
// cross(o,a,b) 的符号判断转向：>0 左转，=0 共线，<0 右转。
// norm2(v) 是长度平方，length(v) 是向量长度，dist(a,b) 是两点距离。
// perp(v) 将向量逆时针转 90°；rotate(v,rad) 按弧度旋转。
// same(a,b) 使用 EPS 判等；operator== 是精确判等，只用于排序去重。

// 整数坐标版本：坐标和基础运算均使用 i128，适合需要精确判断的场景。
// 需要开方的结果返回 ld；i128 来自 1.cpp。
struct PointI {
    i128 x = 0, y = 0;

    auto operator+(const PointI& p) const -> PointI {
        return {x + p.x, y + p.y};
    }

    auto operator-(const PointI& p) const -> PointI {
        return {x - p.x, y - p.y};
    }

    auto operator*(i128 k) const -> PointI {
        return {x * k, y * k};
    }

    auto operator<(const PointI& p) const -> bool {
        return x != p.x ? x < p.x : y < p.y;
    }

    auto operator==(const PointI& p) const -> bool {
        return x == p.x && y == p.y;
    }
};

auto operator*(i128 k, const PointI& p) -> PointI {
    return p * k;
}

auto toPoint(const PointI& p) -> Point {
    return {(ld)p.x, (ld)p.y};
}

auto dot(const PointI& a, const PointI& b) -> i128 {
    return a.x * b.x + a.y * b.y;
}

auto cross(const PointI& a, const PointI& b) -> i128 {
    return a.x * b.y - a.y * b.x;
}

auto cross(const PointI& o, const PointI& a, const PointI& b) -> i128 {
    return cross(a - o, b - o);
}

auto norm2(const PointI& p) -> i128 {
    return dot(p, p);
}

auto length(const PointI& p) -> ld {
    return sqrtl(max<ld>(0, (ld)norm2(p)));
}

auto dist(const PointI& a, const PointI& b) -> ld {
    return length(a - b);
}

auto dist2(const PointI& a, const PointI& b) -> i128 {
    return norm2(a - b);
}

auto same(const PointI& a, const PointI& b) -> bool {
    return a == b;
}

auto perp(const PointI& p) -> PointI {
    return {-p.y, p.x};
}

auto abs128(i128 x) -> i128 {
    return x < 0 ? -x : x;
}

auto rotate(const PointI& p, ld rad) -> Point {
    return rotate(toPoint(p), rad);
}

// rotate 的结果一般不是整数，因此返回 Point；整数版本使用 perp 进行 90° 旋转。

// 用法：PointI p{x,y}；dist2(a,b) 查询距离平方；其余点积、叉积和判等接口与 Point 对应。

// 极角排序，从正 x 轴开始逆时针，零向量在最前，同一射线上近点在前。
template <typename T>
auto polarLess(const T& a, const T& b) -> bool {
    auto half = [](const T& v) { return v.y < 0 || (v.y == 0 && v.x < 0); };
    bool ha = half(a), hb = half(b);
    if (ha != hb) return ha < hb;

    // 比较叉积的两项，整数乘积需在 i128 范围内。
    auto l = a.x * b.y, r = a.y * b.x;
    if (l != r) return l > r;
    if constexpr (is_floating_point_v<decltype(l)>) {
        // 浮点乘积舍入到同一值时，分开指数，并用 fma 取回尾数乘积的舍入误差。
        auto product = [](auto x, auto y) {
            int ex, ey, e;
            auto mx = frexpl(x, &ex), my = frexpl(y, &ey);
            auto z = mx * my, m = frexpl(z, &e);
            auto err = ldexpl(fmal(mx, my, -z), -e);
            int s = (z > 0) - (z < 0);
            return tuple{s, s * (ex + ey + e), m, err};
        };
        auto x = product(a.x, b.y), y = product(a.y, b.x);
        if (x != y) return x > y;
    }
    // 同向时上半平面按 (y,x) 递增，下半平面递减。
    auto x = tie(a.y, a.x), y = tie(b.y, b.x);
    return ha ? x > y : x < y;
}

// Point 和 PointI 均可用。polarSort(p) 绕原点排序，polarSort(p, o) 绕点 o 排序。
// 排下标时，比较器里用 polarLess(p[i] - o, p[j] - o)。
template <typename T>
auto polarSort(vector<T>& p, T o = {}) -> void {
    sort(all(p), [&](const T& a, const T& b) { return polarLess(a - o, b - o); });
}

// 比赛简版，p 是已读入的 vector<pll>，将下面这段贴进 solve()。
// 从正 x 轴逆时针排序，极点最先，同一射线由近到远。叉积的两项需在 i128 范围内。
/*
const pll o{0, 0};  // 绕其他点排序时，改这里
auto mid = tie(o.second, o.first);
sort(all(p), [&](const pll& a, const pll& b) {
    auto u = tie(a.second, a.first), v = tie(b.second, b.first);
    bool ha = u < mid, hb = v < mid;  // 下半平面包含负 x 轴
    if (ha != hb) return ha < hb;
    i128 l = ((i128)a.first - o.first) * ((i128)b.second - o.second);
    i128 r = ((i128)a.second - o.second) * ((i128)b.first - o.first);
    if (l != r) return l > r;
    return ha ? u > v : u < v;
});
*/
