#include <iostream>

class Money {
public:
  double value;

  Money(double v = 0) : value(v) {}

  friend Money operator+(Money a, Money b) { return Money(a.value + b.value); }

  friend Money operator*(Money m, double f) { return Money(m.value * f); }
};

auto discount(double percent) {
  return [=](Money m) { return m * (1.0 - percent / 100.0); };
}

auto tax(double rate) {
  return [=](Money m) { return m * (1.0 + rate / 100.0); };
}

template <typename F, typename G> auto compose(F f, G g) {
  return [=](auto x) { return f(g(x)); };
}

int main() {
  Money base(100);

  auto pipeline = compose(tax(13),     // applied LAST
                          discount(10) // applied FIRST
  );

  Money finals = pipeline(base);

  std::cout << "Final price: " << finals.value << "\n";
}
