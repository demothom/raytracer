// from: http://cg.ibds.kit.edu

#pragma once

template <typename T, int N>
struct vector;

#define __READ_SWIZZLE2(a, b)		             \
    inline vector<T, 2> __##a##b() const {       \
    return vector<T, 2>(a, b);                   \
}

#define __READ_SWIZZLE3(a, b, c)		         \
    inline vector<T, 3> __##a##b##c() const {    \
    return vector<T, 3>(a, b, c);                \
}

#define __READ_SWIZZLE4(a, b, c, d)		         \
    inline vector<T, 4> __##a##b##c##d() const { \
    return vector<T, 4>(a, b, c, d);             \
}

//#define RGBA_SWIZZLE

#define xx				__xx()
#define xy				__xy()
#define xz				__xz()
#define xw				__xw()
#define yx				__yx()
#define yy				__yy()
#define yz				__yz()
#define yw				__yw()
#define zx				__zx()
#define zy				__zy()
#define zz				__zz()
#define zw				__zw()
#define wx				__wx()
#define wy				__wy()
#define wz				__wz()
#define ww				__ww()

#ifdef RGBA_SWIZZLE

#define rr				__xx()
#define rg				__xy()
#define rb				__xz()
#define ra				__xw()
#define gr				__yx()
#define gg				__yy()
#define gb				__yz()
#define ga				__yw()
#define br				__zx()
#define bg				__zy()
#define bb				__zz()
#define ba				__zw()
#define ar				__wx()
#define ag				__wy()
#define ab				__wz()
#define aa				__ww()

#endif

#define xxx				__xxx()
#define xxy				__xxy()
#define xxz				__xxz()
#define xxw				__xxw()
#define xyx				__xyx()
#define xyy				__xyy()
#define xyz				__xyz()
#define xyw				__xyw()
#define xzx				__xzx()
#define xzy				__xzy()
#define xzz				__xzz()
#define xzw				__xzw()
#define xwx				__xwx()
#define xwy				__xwy()
#define xwz				__xwz()
#define xww				__xww()
#define yxx				__yxx()
#define yxy				__yxy()
#define yxz				__yxz()
#define yxw				__yxw()
#define yyx				__yyx()
#define yyy				__yyy()
#define yyz				__yyz()
#define yyw				__yyw()
#define yzx				__yzx()
#define yzy				__yzy()
#define yzz				__yzz()
#define yzw				__yzw()
#define ywx				__ywx()
#define ywy				__ywy()
#define ywz				__ywz()
#define yww				__yww()
#define zxx				__zxx()
#define zxy				__zxy()
#define zxz				__zxz()
#define zxw				__zxw()
#define zyx				__zyx()
#define zyy				__zyy()
#define zyz				__zyz()
#define zyw				__zyw()
#define zzx				__zzx()
#define zzy				__zzy()
#define zzz				__zzz()
#define zzw				__zzw()
#define zwx				__zwx()
#define zwy				__zwy()
#define zwz				__zwz()
#define zww				__zww()
#define wxx				__wxx()
#define wxy				__wxy()
#define wxz				__wxz()
#define wxw				__wxw()
#define wyx				__wyx()
#define wyy				__wyy()
#define wyz				__wyz()
#define wyw				__wyw()
#define wzx				__wzx()
#define wzy				__wzy()
#define wzz				__wzz()
#define wzw				__wzw()
#define wwx				__wwx()
#define wwy				__wwy()
#define wwz				__wwz()
#define www				__www()

#ifdef RGBA_SWIZZLE

#define rrr				__xxx()
#define rrg				__xxy()
#define rrb				__xxz()
#define rra				__xxw()
#define rgr				__xyx()
#define rgg				__xyy()
#define rgb				__xyz()
#define rga				__xyw()
#define rbr				__xzx()
#define rbg				__xzy()
#define rbb				__xzz()
#define rba				__xzw()
#define rar				__xwx()
#define rag				__xwy()
#define rab				__xwz()
#define raa				__xww()
#define grr				__yxx()
#define grg				__yxy()
#define grb				__yxz()
#define gra				__yxw()
#define ggr				__yyx()
#define ggg				__yyy()
#define ggb				__yyz()
#define gga				__yyw()
#define gbr				__yzx()
#define gbg				__yzy()
#define gbb				__yzz()
#define gba				__yzw()
#define gar				__ywx()
#define gag				__ywy()
#define gab				__ywz()
#define gaa				__yww()
#define brr				__zxx()
#define brg				__zxy()
#define brb				__zxz()
#define bra				__zxw()
#define bgr				__zyx()
#define bgg				__zyy()
#define bgb				__zyz()
#define bga				__zyw()
#define bbr				__zzx()
#define bbg				__zzy()
#define bbb				__zzz()
#define bba				__zzw()
#define bar				__zwx()
#define bag				__zwy()
#define bab				__zwz()
#define baa				__zww()
#define arr				__wxx()
#define arg				__wxy()
#define arb				__wxz()
#define ara				__wxw()
#define agr				__wyx()
#define agg				__wyy()
#define agb				__wyz()
#define aga				__wyw()
#define abr				__wzx()
#define abg				__wzy()
#define abb				__wzz()
#define aba				__wzw()
#define aar				__wwx()
#define aag				__wwy()
#define aab				__wwz()
#define aaa				__www()

#endif

#define xxxx			__xxxx()
#define xxxy			__xxxy()
#define xxxz			__xxxz()
#define xxxw			__xxxw()
#define xxyx			__xxyx()
#define xxyy			__xxyy()
#define xxyz			__xxyz()
#define xxyw			__xxyw()
#define xxzx			__xxzx()
#define xxzy			__xxzy()
#define xxzz			__xxzz()
#define xxzw			__xxzw()
#define xxwx			__xxwx()
#define xxwy			__xxwy()
#define xxwz			__xxwz()
#define xxww			__xxww()
#define xyxx			__xyxx()
#define xyxy			__xyxy()
#define xyxz			__xyxz()
#define xyxw			__xyxw()
#define xyyx			__xyyx()
#define xyyy			__xyyy()
#define xyyz			__xyyz()
#define xyyw			__xyyw()
#define xyzx			__xyzx()
#define xyzy			__xyzy()
#define xyzz			__xyzz()
#define xyzw			__xyzw()
#define xywx			__xywx()
#define xywy			__xywy()
#define xywz			__xywz()
#define xyww			__xyww()
#define xzxx			__xzxx()
#define xzxy			__xzxy()
#define xzxz			__xzxz()
#define xzxw			__xzxw()
#define xzyx			__xzyx()
#define xzyy			__xzyy()
#define xzyz			__xzyz()
#define xzyw			__xzyw()
#define xzzx			__xzzx()
#define xzzy			__xzzy()
#define xzzz			__xzzz()
#define xzzw			__xzzw()
#define xzwx			__xzwx()
#define xzwy			__xzwy()
#define xzwz			__xzwz()
#define xzww			__xzww()
#define xwxx			__xwxx()
#define xwxy			__xwxy()
#define xwxz			__xwxz()
#define xwxw			__xwxw()
#define xwyx			__xwyx()
#define xwyy			__xwyy()
#define xwyz			__xwyz()
#define xwyw			__xwyw()
#define xwzx			__xwzx()
#define xwzy			__xwzy()
#define xwzz			__xwzz()
#define xwzw			__xwzw()
#define xwwx			__xwwx()
#define xwwy			__xwwy()
#define xwwz			__xwwz()
#define xwww			__xwww()
#define yxxx			__yxxx()
#define yxxy			__yxxy()
#define yxxz			__yxxz()
#define yxxw			__yxxw()
#define yxyx			__yxyx()
#define yxyy			__yxyy()
#define yxyz			__yxyz()
#define yxyw			__yxyw()
#define yxzx			__yxzx()
#define yxzy			__yxzy()
#define yxzz			__yxzz()
#define yxzw			__yxzw()
#define yxwx			__yxwx()
#define yxwy			__yxwy()
#define yxwz			__yxwz()
#define yxww			__yxww()
#define yyxx			__yyxx()
#define yyxy			__yyxy()
#define yyxz			__yyxz()
#define yyxw			__yyxw()
#define yyyx			__yyyx()
#define yyyy			__yyyy()
#define yyyz			__yyyz()
#define yyyw			__yyyw()
#define yyzx			__yyzx()
#define yyzy			__yyzy()
#define yyzz			__yyzz()
#define yyzw			__yyzw()
#define yywx			__yywx()
#define yywy			__yywy()
#define yywz			__yywz()
#define yyww			__yyww()
#define yzxx			__yzxx()
#define yzxy			__yzxy()
#define yzxz			__yzxz()
#define yzxw			__yzxw()
#define yzyx			__yzyx()
#define yzyy			__yzyy()
#define yzyz			__yzyz()
#define yzyw			__yzyw()
#define yzzx			__yzzx()
#define yzzy			__yzzy()
#define yzzz			__yzzz()
#define yzzw			__yzzw()
#define yzwx			__yzwx()
#define yzwy			__yzwy()
#define yzwz			__yzwz()
#define yzww			__yzww()
#define ywxx			__ywxx()
#define ywxy			__ywxy()
#define ywxz			__ywxz()
#define ywxw			__ywxw()
#define ywyx			__ywyx()
#define ywyy			__ywyy()
#define ywyz			__ywyz()
#define ywyw			__ywyw()
#define ywzx			__ywzx()
#define ywzy			__ywzy()
#define ywzz			__ywzz()
#define ywzw			__ywzw()
#define ywwx			__ywwx()
#define ywwy			__ywwy()
#define ywwz			__ywwz()
#define ywww			__ywww()
#define zxxx			__zxxx()
#define zxxy			__zxxy()
#define zxxz			__zxxz()
#define zxxw			__zxxw()
#define zxyx			__zxyx()
#define zxyy			__zxyy()
#define zxyz			__zxyz()
#define zxyw			__zxyw()
#define zxzx			__zxzx()
#define zxzy			__zxzy()
#define zxzz			__zxzz()
#define zxzw			__zxzw()
#define zxwx			__zxwx()
#define zxwy			__zxwy()
#define zxwz			__zxwz()
#define zxww			__zxww()
#define zyxx			__zyxx()
#define zyxy			__zyxy()
#define zyxz			__zyxz()
#define zyxw			__zyxw()
#define zyyx			__zyyx()
#define zyyy			__zyyy()
#define zyyz			__zyyz()
#define zyyw			__zyyw()
#define zyzx			__zyzx()
#define zyzy			__zyzy()
#define zyzz			__zyzz()
#define zyzw			__zyzw()
#define zywx			__zywx()
#define zywy			__zywy()
#define zywz			__zywz()
#define zyww			__zyww()
#define zzxx			__zzxx()
#define zzxy			__zzxy()
#define zzxz			__zzxz()
#define zzxw			__zzxw()
#define zzyx			__zzyx()
#define zzyy			__zzyy()
#define zzyz			__zzyz()
#define zzyw			__zzyw()
#define zzzx			__zzzx()
#define zzzy			__zzzy()
#define zzzz			__zzzz()
#define zzzw			__zzzw()
#define zzwx			__zzwx()
#define zzwy			__zzwy()
#define zzwz			__zzwz()
#define zzww			__zzww()
#define zwxx			__zwxx()
#define zwxy			__zwxy()
#define zwxz			__zwxz()
#define zwxw			__zwxw()
#define zwyx			__zwyx()
#define zwyy			__zwyy()
#define zwyz			__zwyz()
#define zwyw			__zwyw()
#define zwzx			__zwzx()
#define zwzy			__zwzy()
#define zwzz			__zwzz()
#define zwzw			__zwzw()
#define zwwx			__zwwx()
#define zwwy			__zwwy()
#define zwwz			__zwwz()
#define zwww			__zwww()
#define wxxx			__wxxx()
#define wxxy			__wxxy()
#define wxxz			__wxxz()
#define wxxw			__wxxw()
#define wxyx			__wxyx()
#define wxyy			__wxyy()
#define wxyz			__wxyz()
#define wxyw			__wxyw()
#define wxzx			__wxzx()
#define wxzy			__wxzy()
#define wxzz			__wxzz()
#define wxzw			__wxzw()
#define wxwx			__wxwx()
#define wxwy			__wxwy()
#define wxwz			__wxwz()
#define wxww			__wxww()
#define wyxx			__wyxx()
#define wyxy			__wyxy()
#define wyxz			__wyxz()
#define wyxw			__wyxw()
#define wyyx			__wyyx()
#define wyyy			__wyyy()
#define wyyz			__wyyz()
#define wyyw			__wyyw()
#define wyzx			__wyzx()
#define wyzy			__wyzy()
#define wyzz			__wyzz()
#define wyzw			__wyzw()
#define wywx			__wywx()
#define wywy			__wywy()
#define wywz			__wywz()
#define wyww			__wyww()
#define wzxx			__wzxx()
#define wzxy			__wzxy()
#define wzxz			__wzxz()
#define wzxw			__wzxw()
#define wzyx			__wzyx()
#define wzyy			__wzyy()
#define wzyz			__wzyz()
#define wzyw			__wzyw()
#define wzzx			__wzzx()
#define wzzy			__wzzy()
#define wzzz			__wzzz()
#define wzzw			__wzzw()
#define wzwx			__wzwx()
#define wzwy			__wzwy()
#define wzwz			__wzwz()
#define wzww			__wzww()
#define wwxx			__wwxx()
#define wwxy			__wwxy()
#define wwxz			__wwxz()
#define wwxw			__wwxw()
#define wwyx			__wwyx()
#define wwyy			__wwyy()
#define wwyz			__wwyz()
#define wwyw			__wwyw()
#define wwzx			__wwzx()
#define wwzy			__wwzy()
#define wwzz			__wwzz()
#define wwzw			__wwzw()
#define wwwx			__wwwx()
#define wwwy			__wwwy()
#define wwwz			__wwwz()
#define wwww			__wwww()

#ifdef RGBA_SWIZZLE

#define rrrr			__xxxx()
#define rrrg			__xxxy()
#define rrrb			__xxxz()
#define rrra			__xxxw()
#define rrgr			__xxyx()
#define rrgg			__xxyy()
#define rrgb			__xxyz()
#define rrga			__xxyw()
#define rrbr			__xxzx()
#define rrbg			__xxzy()
#define rrbb			__xxzz()
#define rrba			__xxzw()
#define rrar			__xxwx()
#define rrag			__xxwy()
#define rrab			__xxwz()
#define rraa			__xxww()
#define rgrr			__xyxx()
#define rgrg			__xyxy()
#define rgrb			__xyxz()
#define rgra			__xyxw()
#define rggr			__xyyx()
#define rggg			__xyyy()
#define rggb			__xyyz()
#define rgga			__xyyw()
#define rgbr			__xyzx()
#define rgbg			__xyzy()
#define rgbb			__xyzz()
#define rgba			__xyzw()
#define rgar			__xywx()
#define rgag			__xywy()
#define rgab			__xywz()
#define rgaa			__xyww()
#define rbrr			__xzxx()
#define rbrg			__xzxy()
#define rbrb			__xzxz()
#define rbra			__xzxw()
#define rbgr			__xzyx()
#define rbgg			__xzyy()
#define rbgb			__xzyz()
#define rbga			__xzyw()
#define rbbr			__xzzx()
#define rbbg			__xzzy()
#define rbbb			__xzzz()
#define rbba			__xzzw()
#define rbar			__xzwx()
#define rbag			__xzwy()
#define rbab			__xzwz()
#define rbaa			__xzww()
#define rarr			__xwxx()
#define rarg			__xwxy()
#define rarb			__xwxz()
#define rara			__xwxw()
#define ragr			__xwyx()
#define ragg			__xwyy()
#define ragb			__xwyz()
#define raga			__xwyw()
#define rabr			__xwzx()
#define rabg			__xwzy()
#define rabb			__xwzz()
#define raba			__xwzw()
#define raar			__xwwx()
#define raag			__xwwy()
#define raab			__xwwz()
#define raaa			__xwww()
#define grrr			__yxxx()
#define grrg			__yxxy()
#define grrb			__yxxz()
#define grra			__yxxw()
#define grgr			__yxyx()
#define grgg			__yxyy()
#define grgb			__yxyz()
#define grga			__yxyw()
#define grbr			__yxzx()
#define grbg			__yxzy()
#define grbb			__yxzz()
#define grba			__yxzw()
#define grar			__yxwx()
#define grag			__yxwy()
#define grab			__yxwz()
#define graa			__yxww()
#define ggrr			__yyxx()
#define ggrg			__yyxy()
#define ggrb			__yyxz()
#define ggra			__yyxw()
#define gggr			__yyyx()
#define gggg			__yyyy()
#define gggb			__yyyz()
#define ggga			__yyyw()
#define ggbr			__yyzx()
#define ggbg			__yyzy()
#define ggbb			__yyzz()
#define ggba			__yyzw()
#define ggar			__yywx()
#define ggag			__yywy()
#define ggab			__yywz()
#define ggaa			__yyww()
#define gbrr			__yzxx()
#define gbrg			__yzxy()
#define gbrb			__yzxz()
#define gbra			__yzxw()
#define gbgr			__yzyx()
#define gbgg			__yzyy()
#define gbgb			__yzyz()
#define gbga			__yzyw()
#define gbbr			__yzzx()
#define gbbg			__yzzy()
#define gbbb			__yzzz()
#define gbba			__yzzw()
#define gbar			__yzwx()
#define gbag			__yzwy()
#define gbab			__yzwz()
#define gbaa			__yzww()
#define garr			__ywxx()
#define garg			__ywxy()
#define garb			__ywxz()
#define gara			__ywxw()
#define gagr			__ywyx()
#define gagg			__ywyy()
#define gagb			__ywyz()
#define gaga			__ywyw()
#define gabr			__ywzx()
#define gabg			__ywzy()
#define gabb			__ywzz()
#define gaba			__ywzw()
#define gaar			__ywwx()
#define gaag			__ywwy()
#define gaab			__ywwz()
#define gaaa			__ywww()
#define brrr			__zxxx()
#define brrg			__zxxy()
#define brrb			__zxxz()
#define brra			__zxxw()
#define brgr			__zxyx()
#define brgg			__zxyy()
#define brgb			__zxyz()
#define brga			__zxyw()
#define brbr			__zxzx()
#define brbg			__zxzy()
#define brbb			__zxzz()
#define brba			__zxzw()
#define brar			__zxwx()
#define brag			__zxwy()
#define brab			__zxwz()
#define braa			__zxww()
#define bgrr			__zyxx()
#define bgrg			__zyxy()
#define bgrb			__zyxz()
#define bgra			__zyxw()
#define bggr			__zyyx()
#define bggg			__zyyy()
#define bggb			__zyyz()
#define bgga			__zyyw()
#define bgbr			__zyzx()
#define bgbg			__zyzy()
#define bgbb			__zyzz()
#define bgba			__zyzw()
#define bgar			__zywx()
#define bgag			__zywy()
#define bgab			__zywz()
#define bgaa			__zyww()
#define bbrr			__zzxx()
#define bbrg			__zzxy()
#define bbrb			__zzxz()
#define bbra			__zzxw()
#define bbgr			__zzyx()
#define bbgg			__zzyy()
#define bbgb			__zzyz()
#define bbga			__zzyw()
#define bbbr			__zzzx()
#define bbbg			__zzzy()
#define bbbb			__zzzz()
#define bbba			__zzzw()
#define bbar			__zzwx()
#define bbag			__zzwy()
#define bbab			__zzwz()
#define bbaa			__zzww()
#define barr			__zwxx()
#define barg			__zwxy()
#define barb			__zwxz()
#define bara			__zwxw()
#define bagr			__zwyx()
#define bagg			__zwyy()
#define bagb			__zwyz()
#define baga			__zwyw()
#define babr			__zwzx()
#define babg			__zwzy()
#define babb			__zwzz()
#define baba			__zwzw()
#define baar			__zwwx()
#define baag			__zwwy()
#define baab			__zwwz()
#define baaa			__zwww()
#define arrr			__wxxx()
#define arrg			__wxxy()
#define arrb			__wxxz()
#define arra			__wxxw()
#define argr			__wxyx()
#define argg			__wxyy()
#define argb			__wxyz()
#define arga			__wxyw()
#define arbr			__wxzx()
#define arbg			__wxzy()
#define arbb			__wxzz()
#define arba			__wxzw()
#define arar			__wxwx()
#define arag			__wxwy()
#define arab			__wxwz()
#define araa			__wxww()
#define agrr			__wyxx()
#define agrg			__wyxy()
#define agrb			__wyxz()
#define agra			__wyxw()
#define aggr			__wyyx()
#define aggg			__wyyy()
#define aggb			__wyyz()
#define agga			__wyyw()
#define agbr			__wyzx()
#define agbg			__wyzy()
#define agbb			__wyzz()
#define agba			__wyzw()
#define agar			__wywx()
#define agag			__wywy()
#define agab			__wywz()
#define agaa			__wyww()
#define abrr			__wzxx()
#define abrg			__wzxy()
#define abrb			__wzxz()
#define abra			__wzxw()
#define abgr			__wzyx()
#define abgg			__wzyy()
#define abgb			__wzyz()
#define abga			__wzyw()
#define abbr			__wzzx()
#define abbg			__wzzy()
#define abbb			__wzzz()
#define abba			__wzzw()
#define abar			__wzwx()
#define abag			__wzwy()
#define abab			__wzwz()
#define abaa			__wzww()
#define aarr			__wwxx()
#define aarg			__wwxy()
#define aarb			__wwxz()
#define aara			__wwxw()
#define aagr			__wwyx()
#define aagg			__wwyy()
#define aagb			__wwyz()
#define aaga			__wwyw()
#define aabr			__wwzx()
#define aabg			__wwzy()
#define aabb			__wwzz()
#define aaba			__wwzw()
#define aaar			__wwwx()
#define aaag			__wwwy()
#define aaab			__wwwz()
#define aaaa			__wwww()

#endif

#define __READ_SWIZZLE_VEC2 __READ_SWIZZLE2(x, x)       \
                            __READ_SWIZZLE2(x, y)       \
                            __READ_SWIZZLE2(y, x)       \
                            __READ_SWIZZLE2(y, y)       \
                                                        \
                            __READ_SWIZZLE3(x, x, x)    \
                            __READ_SWIZZLE3(x, x, y)    \
                            __READ_SWIZZLE3(x, y, x)    \
                            __READ_SWIZZLE3(x, y, y)    \
                            __READ_SWIZZLE3(y, x, x)    \
                            __READ_SWIZZLE3(y, x, y)    \
                            __READ_SWIZZLE3(y, y, x)    \
                            __READ_SWIZZLE3(y, y, y)    \
                                                        \
                            __READ_SWIZZLE4(x, x, x, x) \
                            __READ_SWIZZLE4(x, x, x, y) \
                            __READ_SWIZZLE4(x, x, y, x) \
                            __READ_SWIZZLE4(x, x, y, y) \
                            __READ_SWIZZLE4(x, y, x, x) \
                            __READ_SWIZZLE4(x, y, x, y) \
                            __READ_SWIZZLE4(x, y, y, x) \
                            __READ_SWIZZLE4(x, y, y, y) \
                            __READ_SWIZZLE4(y, x, x, x) \
                            __READ_SWIZZLE4(y, x, x, y) \
                            __READ_SWIZZLE4(y, x, y, x) \
                            __READ_SWIZZLE4(y, x, y, y) \
                            __READ_SWIZZLE4(y, y, x, x) \
                            __READ_SWIZZLE4(y, y, x, y) \
                            __READ_SWIZZLE4(y, y, y, x) \
                            __READ_SWIZZLE4(y, y, y, y) \

#define __READ_SWIZZLE_VEC3 __READ_SWIZZLE2(x, x)       \
                            __READ_SWIZZLE2(x, y)       \
                            __READ_SWIZZLE2(x, z)       \
                            __READ_SWIZZLE2(y, x)       \
                            __READ_SWIZZLE2(y, y)       \
                            __READ_SWIZZLE2(y, z)       \
                            __READ_SWIZZLE2(z, x)       \
                            __READ_SWIZZLE2(z, y)       \
                            __READ_SWIZZLE2(z, z)       \
                                                        \
                            __READ_SWIZZLE3(x, x, x)    \
                            __READ_SWIZZLE3(x, x, y)    \
                            __READ_SWIZZLE3(x, x, z)    \
                            __READ_SWIZZLE3(x, y, x)    \
                            __READ_SWIZZLE3(x, y, y)    \
                            __READ_SWIZZLE3(x, y, z)    \
                            __READ_SWIZZLE3(x, z, x)    \
                            __READ_SWIZZLE3(x, z, y)    \
                            __READ_SWIZZLE3(x, z, z)    \
                            __READ_SWIZZLE3(y, x, x)    \
                            __READ_SWIZZLE3(y, x, y)    \
                            __READ_SWIZZLE3(y, x, z)    \
                            __READ_SWIZZLE3(y, y, x)    \
                            __READ_SWIZZLE3(y, y, y)    \
                            __READ_SWIZZLE3(y, y, z)    \
                            __READ_SWIZZLE3(y, z, x)    \
                            __READ_SWIZZLE3(y, z, y)    \
                            __READ_SWIZZLE3(y, z, z)    \
                            __READ_SWIZZLE3(z, x, x)    \
                            __READ_SWIZZLE3(z, x, y)    \
                            __READ_SWIZZLE3(z, x, z)    \
                            __READ_SWIZZLE3(z, y, x)    \
                            __READ_SWIZZLE3(z, y, y)    \
                            __READ_SWIZZLE3(z, y, z)    \
                            __READ_SWIZZLE3(z, z, x)    \
                            __READ_SWIZZLE3(z, z, y)    \
                            __READ_SWIZZLE3(z, z, z)    \
                                                        \
                            __READ_SWIZZLE4(x, x, x, x) \
                            __READ_SWIZZLE4(x, x, x, y) \
                            __READ_SWIZZLE4(x, x, x, z) \
                            __READ_SWIZZLE4(x, x, y, x) \
                            __READ_SWIZZLE4(x, x, y, y) \
                            __READ_SWIZZLE4(x, x, y, z) \
                            __READ_SWIZZLE4(x, x, z, x) \
                            __READ_SWIZZLE4(x, x, z, y) \
                            __READ_SWIZZLE4(x, x, z, z) \
                            __READ_SWIZZLE4(x, y, x, x) \
                            __READ_SWIZZLE4(x, y, x, y) \
                            __READ_SWIZZLE4(x, y, x, z) \
                            __READ_SWIZZLE4(x, y, y, x) \
                            __READ_SWIZZLE4(x, y, y, y) \
                            __READ_SWIZZLE4(x, y, y, z) \
                            __READ_SWIZZLE4(x, y, z, x) \
                            __READ_SWIZZLE4(x, y, z, y) \
                            __READ_SWIZZLE4(x, y, z, z) \
                            __READ_SWIZZLE4(x, z, x, x) \
                            __READ_SWIZZLE4(x, z, x, y) \
                            __READ_SWIZZLE4(x, z, x, z) \
                            __READ_SWIZZLE4(x, z, y, x) \
                            __READ_SWIZZLE4(x, z, y, y) \
                            __READ_SWIZZLE4(x, z, y, z) \
                            __READ_SWIZZLE4(x, z, z, x) \
                            __READ_SWIZZLE4(x, z, z, y) \
                            __READ_SWIZZLE4(x, z, z, z) \
                            __READ_SWIZZLE4(y, x, x, x) \
                            __READ_SWIZZLE4(y, x, x, y) \
                            __READ_SWIZZLE4(y, x, x, z) \
                            __READ_SWIZZLE4(y, x, y, x) \
                            __READ_SWIZZLE4(y, x, y, y) \
                            __READ_SWIZZLE4(y, x, y, z) \
                            __READ_SWIZZLE4(y, x, z, x) \
                            __READ_SWIZZLE4(y, x, z, y) \
                            __READ_SWIZZLE4(y, x, z, z) \
                            __READ_SWIZZLE4(y, y, x, x) \
                            __READ_SWIZZLE4(y, y, x, y) \
                            __READ_SWIZZLE4(y, y, x, z) \
                            __READ_SWIZZLE4(y, y, y, x) \
                            __READ_SWIZZLE4(y, y, y, y) \
                            __READ_SWIZZLE4(y, y, y, z) \
                            __READ_SWIZZLE4(y, y, z, x) \
                            __READ_SWIZZLE4(y, y, z, y) \
                            __READ_SWIZZLE4(y, y, z, z) \
                            __READ_SWIZZLE4(y, z, x, x) \
                            __READ_SWIZZLE4(y, z, x, y) \
                            __READ_SWIZZLE4(y, z, x, z) \
                            __READ_SWIZZLE4(y, z, y, x) \
                            __READ_SWIZZLE4(y, z, y, y) \
                            __READ_SWIZZLE4(y, z, y, z) \
                            __READ_SWIZZLE4(y, z, z, x) \
                            __READ_SWIZZLE4(y, z, z, y) \
                            __READ_SWIZZLE4(y, z, z, z) \
                            __READ_SWIZZLE4(z, x, x, x) \
                            __READ_SWIZZLE4(z, x, x, y) \
                            __READ_SWIZZLE4(z, x, x, z) \
                            __READ_SWIZZLE4(z, x, y, x) \
                            __READ_SWIZZLE4(z, x, y, y) \
                            __READ_SWIZZLE4(z, x, y, z) \
                            __READ_SWIZZLE4(z, x, z, x) \
                            __READ_SWIZZLE4(z, x, z, y) \
                            __READ_SWIZZLE4(z, x, z, z) \
                            __READ_SWIZZLE4(z, y, x, x) \
                            __READ_SWIZZLE4(z, y, x, y) \
                            __READ_SWIZZLE4(z, y, x, z) \
                            __READ_SWIZZLE4(z, y, y, x) \
                            __READ_SWIZZLE4(z, y, y, y) \
                            __READ_SWIZZLE4(z, y, y, z) \
                            __READ_SWIZZLE4(z, y, z, x) \
                            __READ_SWIZZLE4(z, y, z, y) \
                            __READ_SWIZZLE4(z, y, z, z) \
                            __READ_SWIZZLE4(z, z, x, x) \
                            __READ_SWIZZLE4(z, z, x, y) \
                            __READ_SWIZZLE4(z, z, x, z) \
                            __READ_SWIZZLE4(z, z, y, x) \
                            __READ_SWIZZLE4(z, z, y, y) \
                            __READ_SWIZZLE4(z, z, y, z) \
                            __READ_SWIZZLE4(z, z, z, x) \
                            __READ_SWIZZLE4(z, z, z, y) \
                            __READ_SWIZZLE4(z, z, z, z) \


#define __READ_SWIZZLE_VEC4 __READ_SWIZZLE2(x, x)       \
                            __READ_SWIZZLE2(x, y)       \
                            __READ_SWIZZLE2(x, z)       \
                            __READ_SWIZZLE2(x, w)       \
                            __READ_SWIZZLE2(y, x)       \
                            __READ_SWIZZLE2(y, y)       \
                            __READ_SWIZZLE2(y, z)       \
                            __READ_SWIZZLE2(y, w)       \
                            __READ_SWIZZLE2(z, x)       \
                            __READ_SWIZZLE2(z, y)       \
                            __READ_SWIZZLE2(z, z)       \
                            __READ_SWIZZLE2(z, w)       \
                            __READ_SWIZZLE2(w, x)       \
                            __READ_SWIZZLE2(w, y)       \
                            __READ_SWIZZLE2(w, z)       \
                            __READ_SWIZZLE2(w, w)       \
                                                        \
                            __READ_SWIZZLE3(x, x, x)    \
                            __READ_SWIZZLE3(x, x, y)    \
                            __READ_SWIZZLE3(x, x, z)    \
                            __READ_SWIZZLE3(x, x, w)    \
                            __READ_SWIZZLE3(x, y, x)    \
                            __READ_SWIZZLE3(x, y, y)    \
                            __READ_SWIZZLE3(x, y, z)    \
                            __READ_SWIZZLE3(x, y, w)    \
                            __READ_SWIZZLE3(x, z, x)    \
                            __READ_SWIZZLE3(x, z, y)    \
                            __READ_SWIZZLE3(x, z, z)    \
                            __READ_SWIZZLE3(x, z, w)    \
                            __READ_SWIZZLE3(x, w, x)    \
                            __READ_SWIZZLE3(x, w, y)    \
                            __READ_SWIZZLE3(x, w, z)    \
                            __READ_SWIZZLE3(x, w, w)    \
                            __READ_SWIZZLE3(y, x, x)    \
                            __READ_SWIZZLE3(y, x, y)    \
                            __READ_SWIZZLE3(y, x, z)    \
                            __READ_SWIZZLE3(y, x, w)    \
                            __READ_SWIZZLE3(y, y, x)    \
                            __READ_SWIZZLE3(y, y, y)    \
                            __READ_SWIZZLE3(y, y, z)    \
                            __READ_SWIZZLE3(y, y, w)    \
                            __READ_SWIZZLE3(y, z, x)    \
                            __READ_SWIZZLE3(y, z, y)    \
                            __READ_SWIZZLE3(y, z, z)    \
                            __READ_SWIZZLE3(y, z, w)    \
                            __READ_SWIZZLE3(y, w, x)    \
                            __READ_SWIZZLE3(y, w, y)    \
                            __READ_SWIZZLE3(y, w, z)    \
                            __READ_SWIZZLE3(y, w, w)    \
                            __READ_SWIZZLE3(z, x, x)    \
                            __READ_SWIZZLE3(z, x, y)    \
                            __READ_SWIZZLE3(z, x, z)    \
                            __READ_SWIZZLE3(z, x, w)    \
                            __READ_SWIZZLE3(z, y, x)    \
                            __READ_SWIZZLE3(z, y, y)    \
                            __READ_SWIZZLE3(z, y, z)    \
                            __READ_SWIZZLE3(z, y, w)    \
                            __READ_SWIZZLE3(z, z, x)    \
                            __READ_SWIZZLE3(z, z, y)    \
                            __READ_SWIZZLE3(z, z, z)    \
                            __READ_SWIZZLE3(z, z, w)    \
                            __READ_SWIZZLE3(z, w, x)    \
                            __READ_SWIZZLE3(z, w, y)    \
                            __READ_SWIZZLE3(z, w, z)    \
                            __READ_SWIZZLE3(z, w, w)    \
                            __READ_SWIZZLE3(w, x, x)    \
                            __READ_SWIZZLE3(w, x, y)    \
                            __READ_SWIZZLE3(w, x, z)    \
                            __READ_SWIZZLE3(w, x, w)    \
                            __READ_SWIZZLE3(w, y, x)    \
                            __READ_SWIZZLE3(w, y, y)    \
                            __READ_SWIZZLE3(w, y, z)    \
                            __READ_SWIZZLE3(w, y, w)    \
                            __READ_SWIZZLE3(w, z, x)    \
                            __READ_SWIZZLE3(w, z, y)    \
                            __READ_SWIZZLE3(w, z, z)    \
                            __READ_SWIZZLE3(w, z, w)    \
                            __READ_SWIZZLE3(w, w, x)    \
                            __READ_SWIZZLE3(w, w, y)    \
                            __READ_SWIZZLE3(w, w, z)    \
                            __READ_SWIZZLE3(w, w, w)    \
                                                        \
                            __READ_SWIZZLE4(x, x, x, x) \
                            __READ_SWIZZLE4(x, x, x, y) \
                            __READ_SWIZZLE4(x, x, x, z) \
                            __READ_SWIZZLE4(x, x, x, w) \
                            __READ_SWIZZLE4(x, x, y, x) \
                            __READ_SWIZZLE4(x, x, y, y) \
                            __READ_SWIZZLE4(x, x, y, z) \
                            __READ_SWIZZLE4(x, x, y, w) \
                            __READ_SWIZZLE4(x, x, z, x) \
                            __READ_SWIZZLE4(x, x, z, y) \
                            __READ_SWIZZLE4(x, x, z, z) \
                            __READ_SWIZZLE4(x, x, z, w) \
                            __READ_SWIZZLE4(x, x, w, x) \
                            __READ_SWIZZLE4(x, x, w, y) \
                            __READ_SWIZZLE4(x, x, w, z) \
                            __READ_SWIZZLE4(x, x, w, w) \
                            __READ_SWIZZLE4(x, y, x, x) \
                            __READ_SWIZZLE4(x, y, x, y) \
                            __READ_SWIZZLE4(x, y, x, z) \
                            __READ_SWIZZLE4(x, y, x, w) \
                            __READ_SWIZZLE4(x, y, y, x) \
                            __READ_SWIZZLE4(x, y, y, y) \
                            __READ_SWIZZLE4(x, y, y, z) \
                            __READ_SWIZZLE4(x, y, y, w) \
                            __READ_SWIZZLE4(x, y, z, x) \
                            __READ_SWIZZLE4(x, y, z, y) \
                            __READ_SWIZZLE4(x, y, z, z) \
                            __READ_SWIZZLE4(x, y, z, w) \
                            __READ_SWIZZLE4(x, y, w, x) \
                            __READ_SWIZZLE4(x, y, w, y) \
                            __READ_SWIZZLE4(x, y, w, z) \
                            __READ_SWIZZLE4(x, y, w, w) \
                            __READ_SWIZZLE4(x, z, x, x) \
                            __READ_SWIZZLE4(x, z, x, y) \
                            __READ_SWIZZLE4(x, z, x, z) \
                            __READ_SWIZZLE4(x, z, x, w) \
                            __READ_SWIZZLE4(x, z, y, x) \
                            __READ_SWIZZLE4(x, z, y, y) \
                            __READ_SWIZZLE4(x, z, y, z) \
                            __READ_SWIZZLE4(x, z, y, w) \
                            __READ_SWIZZLE4(x, z, z, x) \
                            __READ_SWIZZLE4(x, z, z, y) \
                            __READ_SWIZZLE4(x, z, z, z) \
                            __READ_SWIZZLE4(x, z, z, w) \
                            __READ_SWIZZLE4(x, z, w, x) \
                            __READ_SWIZZLE4(x, z, w, y) \
                            __READ_SWIZZLE4(x, z, w, z) \
                            __READ_SWIZZLE4(x, z, w, w) \
                            __READ_SWIZZLE4(x, w, x, x) \
                            __READ_SWIZZLE4(x, w, x, y) \
                            __READ_SWIZZLE4(x, w, x, z) \
                            __READ_SWIZZLE4(x, w, x, w) \
                            __READ_SWIZZLE4(x, w, y, x) \
                            __READ_SWIZZLE4(x, w, y, y) \
                            __READ_SWIZZLE4(x, w, y, z) \
                            __READ_SWIZZLE4(x, w, y, w) \
                            __READ_SWIZZLE4(x, w, z, x) \
                            __READ_SWIZZLE4(x, w, z, y) \
                            __READ_SWIZZLE4(x, w, z, z) \
                            __READ_SWIZZLE4(x, w, z, w) \
                            __READ_SWIZZLE4(x, w, w, x) \
                            __READ_SWIZZLE4(x, w, w, y) \
                            __READ_SWIZZLE4(x, w, w, z) \
                            __READ_SWIZZLE4(x, w, w, w) \
                            __READ_SWIZZLE4(y, x, x, x) \
                            __READ_SWIZZLE4(y, x, x, y) \
                            __READ_SWIZZLE4(y, x, x, z) \
                            __READ_SWIZZLE4(y, x, x, w) \
                            __READ_SWIZZLE4(y, x, y, x) \
                            __READ_SWIZZLE4(y, x, y, y) \
                            __READ_SWIZZLE4(y, x, y, z) \
                            __READ_SWIZZLE4(y, x, y, w) \
                            __READ_SWIZZLE4(y, x, z, x) \
                            __READ_SWIZZLE4(y, x, z, y) \
                            __READ_SWIZZLE4(y, x, z, z) \
                            __READ_SWIZZLE4(y, x, z, w) \
                            __READ_SWIZZLE4(y, x, w, x) \
                            __READ_SWIZZLE4(y, x, w, y) \
                            __READ_SWIZZLE4(y, x, w, z) \
                            __READ_SWIZZLE4(y, x, w, w) \
                            __READ_SWIZZLE4(y, y, x, x) \
                            __READ_SWIZZLE4(y, y, x, y) \
                            __READ_SWIZZLE4(y, y, x, z) \
                            __READ_SWIZZLE4(y, y, x, w) \
                            __READ_SWIZZLE4(y, y, y, x) \
                            __READ_SWIZZLE4(y, y, y, y) \
                            __READ_SWIZZLE4(y, y, y, z) \
                            __READ_SWIZZLE4(y, y, y, w) \
                            __READ_SWIZZLE4(y, y, z, x) \
                            __READ_SWIZZLE4(y, y, z, y) \
                            __READ_SWIZZLE4(y, y, z, z) \
                            __READ_SWIZZLE4(y, y, z, w) \
                            __READ_SWIZZLE4(y, y, w, x) \
                            __READ_SWIZZLE4(y, y, w, y) \
                            __READ_SWIZZLE4(y, y, w, z) \
                            __READ_SWIZZLE4(y, y, w, w) \
                            __READ_SWIZZLE4(y, z, x, x) \
                            __READ_SWIZZLE4(y, z, x, y) \
                            __READ_SWIZZLE4(y, z, x, z) \
                            __READ_SWIZZLE4(y, z, x, w) \
                            __READ_SWIZZLE4(y, z, y, x) \
                            __READ_SWIZZLE4(y, z, y, y) \
                            __READ_SWIZZLE4(y, z, y, z) \
                            __READ_SWIZZLE4(y, z, y, w) \
                            __READ_SWIZZLE4(y, z, z, x) \
                            __READ_SWIZZLE4(y, z, z, y) \
                            __READ_SWIZZLE4(y, z, z, z) \
                            __READ_SWIZZLE4(y, z, z, w) \
                            __READ_SWIZZLE4(y, z, w, x) \
                            __READ_SWIZZLE4(y, z, w, y) \
                            __READ_SWIZZLE4(y, z, w, z) \
                            __READ_SWIZZLE4(y, z, w, w) \
                            __READ_SWIZZLE4(y, w, x, x) \
                            __READ_SWIZZLE4(y, w, x, y) \
                            __READ_SWIZZLE4(y, w, x, z) \
                            __READ_SWIZZLE4(y, w, x, w) \
                            __READ_SWIZZLE4(y, w, y, x) \
                            __READ_SWIZZLE4(y, w, y, y) \
                            __READ_SWIZZLE4(y, w, y, z) \
                            __READ_SWIZZLE4(y, w, y, w) \
                            __READ_SWIZZLE4(y, w, z, x) \
                            __READ_SWIZZLE4(y, w, z, y) \
                            __READ_SWIZZLE4(y, w, z, z) \
                            __READ_SWIZZLE4(y, w, z, w) \
                            __READ_SWIZZLE4(y, w, w, x) \
                            __READ_SWIZZLE4(y, w, w, y) \
                            __READ_SWIZZLE4(y, w, w, z) \
                            __READ_SWIZZLE4(y, w, w, w) \
                            __READ_SWIZZLE4(z, x, x, x) \
                            __READ_SWIZZLE4(z, x, x, y) \
                            __READ_SWIZZLE4(z, x, x, z) \
                            __READ_SWIZZLE4(z, x, x, w) \
                            __READ_SWIZZLE4(z, x, y, x) \
                            __READ_SWIZZLE4(z, x, y, y) \
                            __READ_SWIZZLE4(z, x, y, z) \
                            __READ_SWIZZLE4(z, x, y, w) \
                            __READ_SWIZZLE4(z, x, z, x) \
                            __READ_SWIZZLE4(z, x, z, y) \
                            __READ_SWIZZLE4(z, x, z, z) \
                            __READ_SWIZZLE4(z, x, z, w) \
                            __READ_SWIZZLE4(z, x, w, x) \
                            __READ_SWIZZLE4(z, x, w, y) \
                            __READ_SWIZZLE4(z, x, w, z) \
                            __READ_SWIZZLE4(z, x, w, w) \
                            __READ_SWIZZLE4(z, y, x, x) \
                            __READ_SWIZZLE4(z, y, x, y) \
                            __READ_SWIZZLE4(z, y, x, z) \
                            __READ_SWIZZLE4(z, y, x, w) \
                            __READ_SWIZZLE4(z, y, y, x) \
                            __READ_SWIZZLE4(z, y, y, y) \
                            __READ_SWIZZLE4(z, y, y, z) \
                            __READ_SWIZZLE4(z, y, y, w) \
                            __READ_SWIZZLE4(z, y, z, x) \
                            __READ_SWIZZLE4(z, y, z, y) \
                            __READ_SWIZZLE4(z, y, z, z) \
                            __READ_SWIZZLE4(z, y, z, w) \
                            __READ_SWIZZLE4(z, y, w, x) \
                            __READ_SWIZZLE4(z, y, w, y) \
                            __READ_SWIZZLE4(z, y, w, z) \
                            __READ_SWIZZLE4(z, y, w, w) \
                            __READ_SWIZZLE4(z, z, x, x) \
                            __READ_SWIZZLE4(z, z, x, y) \
                            __READ_SWIZZLE4(z, z, x, z) \
                            __READ_SWIZZLE4(z, z, x, w) \
                            __READ_SWIZZLE4(z, z, y, x) \
                            __READ_SWIZZLE4(z, z, y, y) \
                            __READ_SWIZZLE4(z, z, y, z) \
                            __READ_SWIZZLE4(z, z, y, w) \
                            __READ_SWIZZLE4(z, z, z, x) \
                            __READ_SWIZZLE4(z, z, z, y) \
                            __READ_SWIZZLE4(z, z, z, z) \
                            __READ_SWIZZLE4(z, z, z, w) \
                            __READ_SWIZZLE4(z, z, w, x) \
                            __READ_SWIZZLE4(z, z, w, y) \
                            __READ_SWIZZLE4(z, z, w, z) \
                            __READ_SWIZZLE4(z, z, w, w) \
                            __READ_SWIZZLE4(z, w, x, x) \
                            __READ_SWIZZLE4(z, w, x, y) \
                            __READ_SWIZZLE4(z, w, x, z) \
                            __READ_SWIZZLE4(z, w, x, w) \
                            __READ_SWIZZLE4(z, w, y, x) \
                            __READ_SWIZZLE4(z, w, y, y) \
                            __READ_SWIZZLE4(z, w, y, z) \
                            __READ_SWIZZLE4(z, w, y, w) \
                            __READ_SWIZZLE4(z, w, z, x) \
                            __READ_SWIZZLE4(z, w, z, y) \
                            __READ_SWIZZLE4(z, w, z, z) \
                            __READ_SWIZZLE4(z, w, z, w) \
                            __READ_SWIZZLE4(z, w, w, x) \
                            __READ_SWIZZLE4(z, w, w, y) \
                            __READ_SWIZZLE4(z, w, w, z) \
                            __READ_SWIZZLE4(z, w, w, w) \
                            __READ_SWIZZLE4(w, x, x, x) \
                            __READ_SWIZZLE4(w, x, x, y) \
                            __READ_SWIZZLE4(w, x, x, z) \
                            __READ_SWIZZLE4(w, x, x, w) \
                            __READ_SWIZZLE4(w, x, y, x) \
                            __READ_SWIZZLE4(w, x, y, y) \
                            __READ_SWIZZLE4(w, x, y, z) \
                            __READ_SWIZZLE4(w, x, y, w) \
                            __READ_SWIZZLE4(w, x, z, x) \
                            __READ_SWIZZLE4(w, x, z, y) \
                            __READ_SWIZZLE4(w, x, z, z) \
                            __READ_SWIZZLE4(w, x, z, w) \
                            __READ_SWIZZLE4(w, x, w, x) \
                            __READ_SWIZZLE4(w, x, w, y) \
                            __READ_SWIZZLE4(w, x, w, z) \
                            __READ_SWIZZLE4(w, x, w, w) \
                            __READ_SWIZZLE4(w, y, x, x) \
                            __READ_SWIZZLE4(w, y, x, y) \
                            __READ_SWIZZLE4(w, y, x, z) \
                            __READ_SWIZZLE4(w, y, x, w) \
                            __READ_SWIZZLE4(w, y, y, x) \
                            __READ_SWIZZLE4(w, y, y, y) \
                            __READ_SWIZZLE4(w, y, y, z) \
                            __READ_SWIZZLE4(w, y, y, w) \
                            __READ_SWIZZLE4(w, y, z, x) \
                            __READ_SWIZZLE4(w, y, z, y) \
                            __READ_SWIZZLE4(w, y, z, z) \
                            __READ_SWIZZLE4(w, y, z, w) \
                            __READ_SWIZZLE4(w, y, w, x) \
                            __READ_SWIZZLE4(w, y, w, y) \
                            __READ_SWIZZLE4(w, y, w, z) \
                            __READ_SWIZZLE4(w, y, w, w) \
                            __READ_SWIZZLE4(w, z, x, x) \
                            __READ_SWIZZLE4(w, z, x, y) \
                            __READ_SWIZZLE4(w, z, x, z) \
                            __READ_SWIZZLE4(w, z, x, w) \
                            __READ_SWIZZLE4(w, z, y, x) \
                            __READ_SWIZZLE4(w, z, y, y) \
                            __READ_SWIZZLE4(w, z, y, z) \
                            __READ_SWIZZLE4(w, z, y, w) \
                            __READ_SWIZZLE4(w, z, z, x) \
                            __READ_SWIZZLE4(w, z, z, y) \
                            __READ_SWIZZLE4(w, z, z, z) \
                            __READ_SWIZZLE4(w, z, z, w) \
                            __READ_SWIZZLE4(w, z, w, x) \
                            __READ_SWIZZLE4(w, z, w, y) \
                            __READ_SWIZZLE4(w, z, w, z) \
                            __READ_SWIZZLE4(w, z, w, w) \
                            __READ_SWIZZLE4(w, w, x, x) \
                            __READ_SWIZZLE4(w, w, x, y) \
                            __READ_SWIZZLE4(w, w, x, z) \
                            __READ_SWIZZLE4(w, w, x, w) \
                            __READ_SWIZZLE4(w, w, y, x) \
                            __READ_SWIZZLE4(w, w, y, y) \
                            __READ_SWIZZLE4(w, w, y, z) \
                            __READ_SWIZZLE4(w, w, y, w) \
                            __READ_SWIZZLE4(w, w, z, x) \
                            __READ_SWIZZLE4(w, w, z, y) \
                            __READ_SWIZZLE4(w, w, z, z) \
                            __READ_SWIZZLE4(w, w, z, w) \
                            __READ_SWIZZLE4(w, w, w, x) \
                            __READ_SWIZZLE4(w, w, w, y) \
                            __READ_SWIZZLE4(w, w, w, z) \
                            __READ_SWIZZLE4(w, w, w, w) \

