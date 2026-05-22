#include <iostream>
#include <memory>
#include <stdexcept>
#include <string_view>
#include <vector>

/*class Money{};
Money operator*(Money money, double factor);
Money operator+(Money lhs, Money rhs);*/
class Money {
public:
  double value;

  Money(double v = 0) : value(v) {}

  friend Money operator+(Money a, Money b) { return Money(a.value + b.value); }

  friend Money operator*(Money m, double f) { return Money(m.value * f); }
};

class Item {
public:
  virtual ~Item() = default;
  virtual Money price() const = 0;
};

class DecoratedItem : public Item {
public:
  explicit DecoratedItem(std::unique_ptr<Item> item) : item_(std::move(item)) {
    if (!item_) {
      throw std::invalid_argument("Invalid item\n");
    }
  }

protected:
  Item &item() { return *item_; }
  Item const &item() const { return *item_; }

private:
  std::unique_ptr<Item> item_;
};

class CppBook : public Item {
public:
  CppBook(std::string_view title, Money price)
      : title_(std::move(title)), price_(price) {}

  std::string const &title() const { return title_; }
  Money price() const override { return price_; }

private:
  std::string title_;
  Money price_;
};

class DiscountDecorator : public DecoratedItem {
public:
  DiscountDecorator(std::unique_ptr<Item> item, double percent)
      : DecoratedItem(std::move(item)), percent_(percent) {}

  Money price() const override {
    Money base = item().price();
    return base * (1.0 - percent_ / 100.0);
  }

private:
  double percent_;
};

class TaxDecorator : public DecoratedItem {
public:
  TaxDecorator(std::unique_ptr<Item> item, double taxRate)
      : DecoratedItem(std::move(item)), taxRate_(taxRate) {}

  Money price() const override {
    Money base = item().price();
    return base * (1.0 + taxRate_ / 100.0);
  }

private:
  double taxRate_;
};

int main() {

  std::cout << std::string(10, '=')
            << "Decorator design patterns implementation "
            << std::string(10, '=') << "\n ";
  std::unique_ptr<Item> book =
      std::make_unique<CppBook>("Effective C++", Money(100));

  // Apply discount first (10%)
  book = std::make_unique<DiscountDecorator>(std::move(book), 10);

  // Then apply tax (13%)
  book = std::make_unique<TaxDecorator>(std::move(book), 13);

  std::cout << "Final price: " << book->price().value << "\n";

  return 0;
}
