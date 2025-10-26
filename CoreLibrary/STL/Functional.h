#ifndef FUNCTIONAL_H
#define FUNCTIONAL_H

#include <functional>

namespace PeaNut {
template <typename... T> using PFunction = std::function<T...>;
}

#endif
