#include <iostream>
#include "grimoire/core/id.hpp"

int main()
{
  //std::cout << "GRIMOIRE v0.1.0\n";

  using grimoire::core::Id;

  Id first = Id::generate();
  Id second = Id::generate();

  std::cout << "First ID: " << first.toString() << '\n';
  std::cout << "Second ID: " << second.toString() << '\n';

  std::cout << "Are equal? " << (first == second) << '\n';

  return 0;
}
