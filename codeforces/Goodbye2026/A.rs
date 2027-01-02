#![allow(
    unused_imports,
    dead_code,
    non_snake_case,
    non_camel_case_types,
    non_upper_case_globals
)]

use templa::base::*;
use templa::common::*;
use templa::dbg;
use templa::math::modint::*;

type mm = ModInt1000000007;
// type mm = ModInt998244353;
// type mm = DynamicModInt<0>;

const __MULTI__: bool = true;

fn __INIT__() {
    // mm::set_mod(MOD as u32);
}

#[derive(Default)]
struct XK;

impl XK {
    fn solve(&mut self) {
        LL!(N);
        VEC!(i64, a, N as usize);
        let mut vis = vec![false; N as usize];
        rep!(i, N, {
            rep!(j, N, {
                rep!(k, N, {
                    if a[i as usize] + a[j as usize] == a[k as usize] {
                        vis[k as usize] = true;
                    }
                });
            });
        });
        let mut ans = 0;
        rep!(i, N, {
            if vis[i as usize] == false {
                ans += 1;
            }
        });
        wt!(N - ans);
    }

    fn __init__(&mut self) {}

    fn run() {
        let mut solver = Self::default();
        solver.__init__();
        solver.solve();
    }
}

fn main() {
    let _flush = io_guard();
    __INIT__();
    let t: usize = if __MULTI__ { read_one() } else { 1 };
    rep!(t, {
        XK::run();
    });
}
