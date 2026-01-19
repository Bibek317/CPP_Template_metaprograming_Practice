#include <iostream>
#include <type_traits>
#include <cstdio>
#include <concepts>
#include <ranges>
#include <vector>

template<typename T, typename... Ts>
constexpr auto add(const T& val, const Ts&... vals ){
    return (val + ... + vals);
}

template<typename T, typename... Args>
constexpr bool are_same_v = (std::is_same_v<T, Args> and ...);

template<typename... Args>
requires are_same_v<Args...>
Args... [0] Add(const Args&... args) noexcept {
    
    return (... + args);
}

template<typename... Args>
constexpr bool Arithmetic = (std::is_arithmetic_v<Args> and ...);

template<typename... Args>
requires Arithmetic<Args...>
constexpr auto sum(const Args&... args){
    
    return (... + args);
}

int main() {
    
    std::cout << "Hello, C++!" << std::endl;
    
    //static_assert(add(5,6,7,8) == 26,"Nice");
    printf("The value is %d\n",Add(5,6,7,8,9,10));
    
    std::vector<int> vec{1,2,3,4,5,6,7,8,9,10};
    auto even_vec = vec | std::views::filter([](int x){
        return x % 2  == 0;
    });
    
    printf("The results is %d\n",Add(50,60));

    auto square = [](int x ) -> int {
        return x * x;
    };
    
    
    return 0;
}