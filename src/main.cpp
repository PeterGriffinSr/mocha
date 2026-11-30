#include <exception>
#include <iostream>
#include <print>

int main(void) {
  try {
    std::println("Hello, world!");
  } catch (const std::exception &e) {
    std::cerr << "Error: " << e.what() << '\n';
    return 1;
  } catch (...) {
    std::cerr << "Unknown error" << '\n';
    return 1;
  }

  return 0;
}