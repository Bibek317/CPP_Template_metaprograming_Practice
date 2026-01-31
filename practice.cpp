#include <iostream>
#include <ranges>
#include <vector>
#include <algorithm>

struct Vec2 {
    int x;
    int y;
};

template <>
struct std::formatter<Vec2> {
    constexpr auto parse(std::format_parse_context& ctx) {
        return ctx.begin();
    }

    auto format(const Vec2& v, std::format_context& ctx) const {
        return std::format_to(ctx.out(), "({}, {})", v.x, v.y*5);
    }
};

namespace view = std::views;
namespace ranges = std::ranges;


int main() {
    std::cout << "Hello, C++!" << std::endl;
    
    std::vector<int> vec{1,2,3,4,5,6,7,8,9,10};
    ranges::transform(vec, vec.begin(), [](int x){return x*x;});
    
    std::println("{}", vec);
    
    Vec2 v{1,2};
    std::println("{}", v);
    
    return 0;
}