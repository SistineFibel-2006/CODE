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
use std::ptr::swap;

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
        USIZE!(N); LL!(k);
        VEC!(i64, a, N);
        let mut ans = 0;
        for bit in (0..20).rev() {
            let mut one = Vec::new();
            let mut zero = Vec::new();
            for &x in &a {
                if (x >> bit) & 1 == 1 {
                    one.push(x);
                } else {
                    zero.push(x);
                }
            }
            if one.len() >= k as usize {
                a = one;
            } else if zero.len() >= k as usize {
                a = zero;
            } else {
                ans |= 1 << bit;
            }
        }
        wt!(ans);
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
