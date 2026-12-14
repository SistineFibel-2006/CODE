#pragma once
#include "../base.hpp"
#include <optional>
#include <stdexcept>

namespace xk::dp {
namespace detail {
inline ll checked_add(ll a,ll b){i128 x=(i128)a+b;if(x<numeric_limits<ll>::min() || x>numeric_limits<ll>::max())throw overflow_error("DP value overflow");return (ll)x;}
inline ll checked_mul(ll a,ll b){i128 x=(i128)a*b;if(x<numeric_limits<ll>::min() || x>numeric_limits<ll>::max())throw overflow_error("DP value overflow");return (ll)x;}
inline void maximize(optional<ll>& a,ll b){if(!a || b>*a)a=b;}
inline void minimize(optional<ll>& a,ll b){if(!a || b<*a)a=b;}
inline void capacity(int c){if(c<0)throw invalid_argument("negative capacity");}
}
}
