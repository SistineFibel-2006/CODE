#![allow(unused_imports, dead_code, unused_macros, non_snake_case, non_camel_case_types, non_upper_case_globals)]

// ==== begin user solution ====
use crate::templa::base::*;
use crate::templa::common::*;
use crate::templa::math::modint::*;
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
// ==== end user solution ====

#[doc(hidden)]
pub use crate::templa as __templa;

pub mod templa {
// ---- begin templa::base ----
pub mod base {
//! 基础竞赛工具、高速缓冲 I/O、类 C++ 声明读入宏、循环宏与黄色调试输出。
//! Base utilities, fast buffered I/O, C++-style input/loop/debug macros, and PRNG.

use std::cell::RefCell;
use std::cmp::Reverse;
use std::collections::{BTreeMap, BTreeSet, BinaryHeap, HashMap, HashSet, VecDeque};
use std::fmt::Debug;
use std::io::{self, BufWriter, Read, Write};
use std::ops::{Add, RangeBounds};

pub type ll = i64;
pub type ull = u64;
pub type ld = f64;
pub type pii = (i32, i32);
pub type pll = (ll, ll);
pub type pdd = (ld, ld);
/// 小根堆别名，对应 C++ `priority_queue<T, vector<T>, greater<T>>`。
pub type pq<T> = BinaryHeap<Reverse<T>>;

pub const inf: i32 = 1 << 30;
pub const INF: ll = 1i64 << 60;
pub const LINF: ll = 0x1fff_ffff_ffff_ffff;
pub const MINF: ll = 0x7fff_ffff_ffff;
pub const MOD: ll = 1_000_000_007;
pub const MODD: ll = 998_244_353;
pub const el: char = '\n';

#[inline]
pub fn chmax<T: PartialOrd>(a: &mut T, b: T) -> bool {
    if b > *a {
        *a = b;
        true
    } else {
        false
    }
}

#[inline]
pub fn chmin<T: PartialOrd>(a: &mut T, b: T) -> bool {
    if b < *a {
        *a = b;
        true
    } else {
        false
    }
}

pub trait HasLen {
    fn cp_len(&self) -> usize;
}

impl<T> HasLen for [T] {
    #[inline]
    fn cp_len(&self) -> usize {
        self.len()
    }
}
impl<T> HasLen for Vec<T> {
    #[inline]
    fn cp_len(&self) -> usize {
        self.len()
    }
}
impl<T, const N: usize> HasLen for [T; N] {
    #[inline]
    fn cp_len(&self) -> usize {
        N
    }
}
impl HasLen for str {
    #[inline]
    fn cp_len(&self) -> usize {
        self.len()
    }
}
impl HasLen for String {
    #[inline]
    fn cp_len(&self) -> usize {
        self.len()
    }
}
impl<T> HasLen for VecDeque<T> {
    #[inline]
    fn cp_len(&self) -> usize {
        self.len()
    }
}
impl<T> HasLen for BTreeSet<T> {
    #[inline]
    fn cp_len(&self) -> usize {
        self.len()
    }
}
impl<K, V> HasLen for BTreeMap<K, V> {
    #[inline]
    fn cp_len(&self) -> usize {
        self.len()
    }
}
impl<T> HasLen for HashSet<T> {
    #[inline]
    fn cp_len(&self) -> usize {
        self.len()
    }
}
impl<K, V> HasLen for HashMap<K, V> {
    #[inline]
    fn cp_len(&self) -> usize {
        self.len()
    }
}

#[inline]
pub fn sz<C: HasLen + ?Sized>(c: &C) -> ll {
    c.cp_len() as ll
}

/// 以 `ll` 累加整个切片（避免命名为宏导致与 `BIT::sum` 等方法名冲突）。
#[inline]
pub fn sum<T: Copy + Into<ll>>(values: &[T]) -> ll {
    values.iter().copied().map(Into::into).sum()
}

#[inline]
pub fn sum_prefix<T: Copy + Into<ll>>(values: &[T], n: usize) -> ll {
    values[..n].iter().copied().map(Into::into).sum()
}

#[inline]
pub fn sum_range<T: Copy + Into<ll>>(values: &[T], l: usize, r: usize) -> ll {
    values[l..r].iter().copied().map(Into::into).sum()
}

#[inline]
pub fn dsum<T: Copy + Into<f64>>(values: &[T]) -> f64 {
    values.iter().copied().map(Into::into).sum()
}

#[inline]
pub fn msum<T: Copy + Default + Add<Output = T>>(values: &[T]) -> T {
    let mut acc = T::default();
    for &v in values {
        acc = acc + v;
    }
    acc
}

#[inline]
pub const fn debug_const(judge_value: ll, debug_value: ll) -> ll {
    if cfg!(debug_assertions) {
        debug_value
    } else {
        judge_value
    }
}

/// 对应原 C++ `vec.hpp` 的链式与区间便捷方法扩展，直接作用于标准 `[T]` 与 `Vec<T>`。
pub trait SeqExt<T> {
    fn sort_asc(&mut self) -> &mut Self
    where
        T: Ord;
    fn sort_desc(&mut self) -> &mut Self
    where
        T: Ord;
    fn rev_inplace(&mut self) -> &mut Self;
    fn sorti(&self) -> Vec<usize>
    where
        T: Ord;
    fn sorti_by<F: FnMut(&T, &T) -> std::cmp::Ordering>(&self, cmp: F) -> Vec<usize>;
    fn rle(&self) -> Vec<(T, ll)>
    where
        T: PartialEq + Clone;
    fn lbi(&self, value: &T) -> usize
    where
        T: Ord;
    fn ubi(&self, value: &T) -> usize
    where
        T: Ord;
    fn sortunied(&self) -> Vec<T>
    where
        T: Ord + Clone;
}

impl<T> SeqExt<T> for [T] {
    #[inline]
    fn sort_asc(&mut self) -> &mut Self
    where
        T: Ord,
    {
        self.sort();
        self
    }

    #[inline]
    fn sort_desc(&mut self) -> &mut Self
    where
        T: Ord,
    {
        self.sort_by(|a, b| b.cmp(a));
        self
    }

    #[inline]
    fn rev_inplace(&mut self) -> &mut Self {
        self.reverse();
        self
    }

    fn sorti(&self) -> Vec<usize>
    where
        T: Ord,
    {
        let mut order: Vec<usize> = (0..self.len()).collect();
        order.sort_by(|&i, &j| self[i].cmp(&self[j]));
        order
    }

    fn sorti_by<F: FnMut(&T, &T) -> std::cmp::Ordering>(&self, mut cmp: F) -> Vec<usize> {
        let mut order: Vec<usize> = (0..self.len()).collect();
        order.sort_by(|&i, &j| cmp(&self[i], &self[j]));
        order
    }

    fn rle(&self) -> Vec<(T, ll)>
    where
        T: PartialEq + Clone,
    {
        let mut res: Vec<(T, ll)> = Vec::new();
        for x in self {
            if let Some(last) = res.last_mut() {
                if &last.0 == x {
                    last.1 += 1;
                    continue;
                }
            }
            res.push((x.clone(), 1));
        }
        res
    }

    #[inline]
    fn lbi(&self, value: &T) -> usize
    where
        T: Ord,
    {
        self.partition_point(|x| x < value)
    }

    #[inline]
    fn ubi(&self, value: &T) -> usize
    where
        T: Ord,
    {
        self.partition_point(|x| x <= value)
    }

    fn sortunied(&self) -> Vec<T>
    where
        T: Ord + Clone,
    {
        let mut res = self.to_vec();
        res.sort();
        res.dedup();
        res
    }
}

/// 零依赖高速 64 位随机数生成器（SplitMix64 + Xoshiro256**），替代 C++ `mt19937_64`。
#[derive(Clone, Debug)]
pub struct Rng64 {
    s: [u64; 4],
}

impl Rng64 {
    pub fn new(mut seed: u64) -> Self {
        let mut sm64 = || {
            seed = seed.wrapping_add(0x9e37_79b9_7f4a_7c15);
            let mut z = seed;
            z = (z ^ (z >> 30)).wrapping_mul(0xbf58_476d_1ce4_e5b9);
            z = (z ^ (z >> 27)).wrapping_mul(0x94d0_49bb_1331_11eb);
            z ^ (z >> 31)
        };
        Self {
            s: [sm64(), sm64(), sm64(), sm64()],
        }
    }

    pub fn from_time() -> Self {
        let nanos = std::time::SystemTime::now()
            .duration_since(std::time::UNIX_EPOCH)
            .map(|d| d.as_nanos() as u64)
            .unwrap_or(0x1234_5678_9abc_def0);
        let addr = (&nanos as *const u64 as usize) as u64;
        Self::new(nanos ^ addr.rotate_left(17))
    }

    #[inline]
    pub fn next_u64(&mut self) -> u64 {
        let result = (self.s[1].wrapping_mul(5)).rotate_left(7).wrapping_mul(9);
        let t = self.s[1] << 17;
        self.s[2] ^= self.s[0];
        self.s[3] ^= self.s[1];
        self.s[1] ^= self.s[2];
        self.s[0] ^= self.s[3];
        self.s[2] ^= t;
        self.s[3] = self.s[3].rotate_left(45);
        result
    }

    #[inline]
    pub fn gen_u64(&mut self, low: u64, high_inclusive: u64) -> u64 {
        assert!(low <= high_inclusive, "invalid Rng64 range");
        let span = high_inclusive - low;
        if span == u64::MAX {
            return self.next_u64();
        }
        let bound = span + 1;
        let threshold = bound.wrapping_neg() % bound;
        loop {
            let x = self.next_u64();
            let prod = (x as u128) * (bound as u128);
            if (prod as u64) >= threshold {
                return low + (prod >> 64) as u64;
            }
        }
    }

    #[inline]
    pub fn gen_i64(&mut self, low: i64, high_inclusive: i64) -> i64 {
        assert!(low <= high_inclusive, "invalid Rng64 range");
        let offset = (low as i128).wrapping_sub(i64::MIN as i128) as u64;
        let hi_off = (high_inclusive as i128).wrapping_sub(i64::MIN as i128) as u64;
        let picked = self.gen_u64(offset, hi_off);
        ((picked as i128) + (i64::MIN as i128)) as i64
    }

    #[inline]
    pub fn gen_usize(&mut self, range: impl RangeBounds<usize>) -> usize {
        use std::ops::Bound;
        let l = match range.start_bound() {
            Bound::Included(&x) => x,
            Bound::Excluded(&x) => x + 1,
            Bound::Unbounded => 0,
        };
        let r = match range.end_bound() {
            Bound::Included(&x) => x,
            Bound::Excluded(&x) => {
                assert!(x > 0, "empty Rng64 usize range");
                x - 1
            }
            Bound::Unbounded => usize::MAX,
        };
        self.gen_u64(l as u64, r as u64) as usize
    }

    pub fn shuffle<T>(&mut self, slice: &mut [T]) {
        for i in (1..slice.len()).rev() {
            let j = self.gen_u64(0, i as u64) as usize;
            slice.swap(i, j);
        }
    }
}

/// 分块高速流式 Scanner：64 KiB 缓冲，不阻塞等待 EOF（同时兼容传统题与交互题）。
pub struct FastScanner {
    reader: Box<dyn Read>,
    buf: Vec<u8>,
    pos: usize,
    cap: usize,
}

impl FastScanner {
    const BUF_SIZE: usize = 1 << 16;

    pub fn new_stdin() -> Self {
        Self {
            reader: Box::new(io::stdin()),
            buf: vec![0u8; Self::BUF_SIZE],
            pos: 0,
            cap: 0,
        }
    }

    pub fn from_bytes(bytes: &[u8]) -> Self {
        Self {
            reader: Box::new(io::empty()),
            buf: bytes.to_vec(),
            pos: 0,
            cap: bytes.len(),
        }
    }

    #[inline]
    fn fill_buf(&mut self) -> bool {
        if self.pos < self.cap {
            return true;
        }
        if self.buf.len() < Self::BUF_SIZE {
            self.buf.resize(Self::BUF_SIZE, 0);
        }
        self.pos = 0;
        loop {
            match self.reader.read(&mut self.buf) {
                Ok(0) => {
                    self.cap = 0;
                    return false;
                }
                Ok(n) => {
                    self.cap = n;
                    return true;
                }
                Err(ref e) if e.kind() == io::ErrorKind::Interrupted => continue,
                Err(e) => panic!("stdin read error: {e}"),
            }
        }
    }

    #[inline]
    pub fn skip_whitespace(&mut self) -> bool {
        loop {
            while self.pos < self.cap {
                if self.buf[self.pos] > b' ' {
                    return true;
                }
                self.pos += 1;
            }
            if !self.fill_buf() {
                return false;
            }
        }
    }

    #[inline]
    pub fn has_next(&mut self) -> bool {
        self.skip_whitespace()
    }

    #[inline]
    fn peek_byte(&mut self) -> Option<u8> {
        if self.pos < self.cap || self.fill_buf() {
            Some(self.buf[self.pos])
        } else {
            None
        }
    }

    #[inline]
    fn bump(&mut self) {
        self.pos += 1;
    }

    pub fn next_token_bytes(&mut self) -> Vec<u8> {
        assert!(self.skip_whitespace(), "unexpected EOF while reading token");
        let mut out = Vec::new();
        loop {
            let start = self.pos;
            while self.pos < self.cap && self.buf[self.pos] > b' ' {
                self.pos += 1;
            }
            out.extend_from_slice(&self.buf[start..self.pos]);
            if self.pos < self.cap || !self.fill_buf() {
                break;
            }
        }
        out
    }

    #[inline]
    pub fn next_string(&mut self) -> String {
        let bytes = self.next_token_bytes();
        String::from_utf8(bytes).expect("invalid UTF-8 token")
    }

    pub fn next_line(&mut self) -> String {
        let mut out = Vec::new();
        while let Some(b) = self.peek_byte() {
            self.bump();
            if b == b'\n' {
                break;
            }
            if b != b'\r' {
                out.push(b);
            }
        }
        String::from_utf8(out).expect("invalid UTF-8 line")
    }

    #[inline]
    pub fn next_u128(&mut self) -> u128 {
        assert!(self.skip_whitespace(), "unexpected EOF while reading uint");
        if self.peek_byte() == Some(b'+') {
            self.bump();
        }
        let mut val: u128 = 0;
        let mut digits = 0usize;
        while let Some(b) = self.peek_byte() {
            if b <= b' ' {
                break;
            }
            assert!(b.is_ascii_digit(), "expected digit, got {:?}", b as char);
            val = val
                .checked_mul(10)
                .and_then(|v| v.checked_add((b - b'0') as u128))
                .expect("unsigned integer overflow on input");
            self.bump();
            digits += 1;
        }
        assert!(digits > 0, "empty integer token");
        val
    }

    #[inline]
    pub fn next_i128(&mut self) -> i128 {
        assert!(self.skip_whitespace(), "unexpected EOF while reading int");
        let neg = match self.peek_byte() {
            Some(b'-') => {
                self.bump();
                true
            }
            Some(b'+') => {
                self.bump();
                false
            }
            _ => false,
        };
        let mag = self.next_unsigned_digits();
        if neg {
            if mag == (i128::MAX as u128) + 1 {
                i128::MIN
            } else {
                -(mag as i128)
            }
        } else {
            mag as i128
        }
    }

    #[inline]
    fn next_unsigned_digits(&mut self) -> u128 {
        let mut val: u128 = 0;
        let mut digits = 0usize;
        while let Some(b) = self.peek_byte() {
            if b <= b' ' {
                break;
            }
            assert!(b.is_ascii_digit(), "expected digit, got {:?}", b as char);
            val = val
                .checked_mul(10)
                .and_then(|v| v.checked_add((b - b'0') as u128))
                .expect("integer overflow on input");
            self.bump();
            digits += 1;
        }
        assert!(digits > 0, "empty integer token");
        val
    }
}

enum OutputSink {
    Stdout(BufWriter<io::Stdout>),
    Memory(Vec<u8>),
}

impl Write for OutputSink {
    #[inline]
    fn write(&mut self, buf: &[u8]) -> io::Result<usize> {
        match self {
            Self::Stdout(w) => w.write(buf),
            Self::Memory(v) => v.write(buf),
        }
    }

    #[inline]
    fn flush(&mut self) -> io::Result<()> {
        match self {
            Self::Stdout(w) => w.flush(),
            Self::Memory(_) => Ok(()),
        }
    }
}

thread_local! {
    static GLOBAL_SCANNER: RefCell<FastScanner> = RefCell::new(FastScanner::new_stdin());
    static GLOBAL_WRITER: RefCell<OutputSink> = RefCell::new(
        OutputSink::Stdout(BufWriter::with_capacity(1 << 16, io::stdout()))
    );
}

#[inline]
pub fn with_scanner<R>(f: impl FnOnce(&mut FastScanner) -> R) -> R {
    GLOBAL_SCANNER.with(|cell| f(&mut cell.borrow_mut()))
}

#[inline]
pub fn with_writer<R>(f: impl FnOnce(&mut dyn Write) -> R) -> R {
    GLOBAL_WRITER.with(|cell| {
        let mut sink = cell.borrow_mut();
        f(&mut *sink)
    })
}

#[inline]
pub fn flush_out() {
    with_writer(|w| {
        let _ = w.flush();
    });
}

#[inline]
pub fn has_next() -> bool {
    with_scanner(|sc| sc.has_next())
}

#[inline]
pub fn read_line() -> String {
    with_scanner(|sc| sc.next_line())
}

#[inline]
pub fn read_one<T: Readable>() -> T {
    with_scanner(T::read)
}

/// 在作用域退出（例如 `main` 结束或提前 `return`）时自动刷新缓冲输出。
pub struct IoFlushGuard;

impl Drop for IoFlushGuard {
    fn drop(&mut self) {
        flush_out();
    }
}

#[inline]
pub fn io_guard() -> IoFlushGuard {
    IoFlushGuard
}

/// 测试辅助：使用内存输入运行闭包并捕获全部标准输出字符串。
pub fn with_test_io(input: &str, f: impl FnOnce()) -> String {
    GLOBAL_SCANNER.with(|sc| {
        *sc.borrow_mut() = FastScanner::from_bytes(input.as_bytes());
    });
    GLOBAL_WRITER.with(|w| {
        *w.borrow_mut() = OutputSink::Memory(Vec::new());
    });
    f();
    let captured = GLOBAL_WRITER.with(|w| {
        let old = std::mem::replace(
            &mut *w.borrow_mut(),
            OutputSink::Stdout(BufWriter::with_capacity(1 << 16, io::stdout())),
        );
        match old {
            OutputSink::Memory(bytes) => String::from_utf8(bytes).expect("invalid UTF-8 output"),
            OutputSink::Stdout(_) => String::new(),
        }
    });
    GLOBAL_SCANNER.with(|sc| {
        *sc.borrow_mut() = FastScanner::new_stdin();
    });
    captured
}

/// 可新建读入的类型（标量、元组、定长数组、`ModInt` 等）。
pub trait Readable: Sized {
    fn read(sc: &mut FastScanner) -> Self;
}

/// 可原地递归读入已有容器/变量的类型（标量、元组、切片、`Vec`、多维 `Vec`）。
pub trait ReadInPlace {
    fn read_in_place(&mut self, sc: &mut FastScanner);
}

macro_rules! impl_readable_signed {
    ($($t:ty),* $(,)?) => {
        $(
            impl Readable for $t {
                #[inline]
                fn read(sc: &mut FastScanner) -> Self {
                    sc.next_i128() as $t
                }
            }
            impl ReadInPlace for $t {
                #[inline]
                fn read_in_place(&mut self, sc: &mut FastScanner) {
                    *self = Self::read(sc);
                }
            }
        )*
    };
}

macro_rules! impl_readable_unsigned {
    ($($t:ty),* $(,)?) => {
        $(
            impl Readable for $t {
                #[inline]
                fn read(sc: &mut FastScanner) -> Self {
                    sc.next_u128() as $t
                }
            }
            impl ReadInPlace for $t {
                #[inline]
                fn read_in_place(&mut self, sc: &mut FastScanner) {
                    *self = Self::read(sc);
                }
            }
        )*
    };
}

impl_readable_signed!(i8, i16, i32, i64, i128, isize);
impl_readable_unsigned!(u8, u16, u32, u64, u128, usize);

impl Readable for f32 {
    #[inline]
    fn read(sc: &mut FastScanner) -> Self {
        sc.next_string().parse::<f32>().expect("invalid f32")
    }
}
impl ReadInPlace for f32 {
    #[inline]
    fn read_in_place(&mut self, sc: &mut FastScanner) {
        *self = Self::read(sc);
    }
}

impl Readable for f64 {
    #[inline]
    fn read(sc: &mut FastScanner) -> Self {
        sc.next_string().parse::<f64>().expect("invalid f64")
    }
}
impl ReadInPlace for f64 {
    #[inline]
    fn read_in_place(&mut self, sc: &mut FastScanner) {
        *self = Self::read(sc);
    }
}

impl Readable for String {
    #[inline]
    fn read(sc: &mut FastScanner) -> Self {
        sc.next_string()
    }
}
impl ReadInPlace for String {
    #[inline]
    fn read_in_place(&mut self, sc: &mut FastScanner) {
        *self = Self::read(sc);
    }
}

impl Readable for char {
    #[inline]
    fn read(sc: &mut FastScanner) -> Self {
        let s = sc.next_string();
        s.chars().next().expect("empty char token")
    }
}
impl ReadInPlace for char {
    #[inline]
    fn read_in_place(&mut self, sc: &mut FastScanner) {
        *self = Self::read(sc);
    }
}

impl Readable for bool {
    #[inline]
    fn read(sc: &mut FastScanner) -> Self {
        match sc.next_string().as_str() {
            "1" | "true" | "True" | "TRUE" => true,
            "0" | "false" | "False" | "FALSE" => false,
            other => panic!("invalid bool token: {other}"),
        }
    }
}
impl ReadInPlace for bool {
    #[inline]
    fn read_in_place(&mut self, sc: &mut FastScanner) {
        *self = Self::read(sc);
    }
}

impl<T: Readable, const N: usize> Readable for [T; N] {
    #[inline]
    fn read(sc: &mut FastScanner) -> Self {
        std::array::from_fn(|_| T::read(sc))
    }
}

impl<T: ReadInPlace, const N: usize> ReadInPlace for [T; N] {
    #[inline]
    fn read_in_place(&mut self, sc: &mut FastScanner) {
        for item in self.iter_mut() {
            item.read_in_place(sc);
        }
    }
}

impl<T: ReadInPlace> ReadInPlace for [T] {
    #[inline]
    fn read_in_place(&mut self, sc: &mut FastScanner) {
        for item in self.iter_mut() {
            item.read_in_place(sc);
        }
    }
}

impl<T: ReadInPlace> ReadInPlace for Vec<T> {
    #[inline]
    fn read_in_place(&mut self, sc: &mut FastScanner) {
        for item in self.iter_mut() {
            item.read_in_place(sc);
        }
    }
}

macro_rules! impl_tuple_io {
    ($(($($name:ident : $idx:tt),+)),* $(,)?) => {
        $(
            impl<$($name: Readable),+> Readable for ($($name,)+) {
                #[inline]
                fn read(sc: &mut FastScanner) -> Self {
                    ($($name::read(sc),)+)
                }
            }
            impl<$($name: ReadInPlace),+> ReadInPlace for ($($name,)+) {
                #[inline]
                fn read_in_place(&mut self, sc: &mut FastScanner) {
                    $(self.$idx.read_in_place(sc);)+
                }
            }
            impl<$($name: Writable),+> Writable for ($($name,)+) {
                #[inline]
                fn write_to(&self, out: &mut dyn Write) {
                    let mut first = true;
                    $(
                        if !first {
                            let _ = out.write_all(b" ");
                        }
                        first = false;
                        let _ = first;
                        self.$idx.write_to(out);
                    )+
                }
            }
        )*
    };
}

impl_tuple_io!(
    (A: 0, B: 1),
    (A: 0, B: 1, C: 2),
    (A: 0, B: 1, C: 2, D: 3),
    (A: 0, B: 1, C: 2, D: 3, E: 4),
    (A: 0, B: 1, C: 2, D: 3, E: 4, F: 5),
);

/// 递归空格分隔输出类型（标量、字符串、元组、切片、`Vec`、集合、`ModInt` 等）。
pub trait Writable {
    fn write_to(&self, out: &mut dyn Write);
}

impl<T: Writable + ?Sized> Writable for &T {
    #[inline]
    fn write_to(&self, out: &mut dyn Write) {
        (**self).write_to(out);
    }
}

impl<T: Writable + ?Sized> Writable for &mut T {
    #[inline]
    fn write_to(&self, out: &mut dyn Write) {
        (**self).write_to(out);
    }
}

macro_rules! impl_writable_display {
    ($($t:ty),* $(,)?) => {
        $(
            impl Writable for $t {
                #[inline]
                fn write_to(&self, out: &mut dyn Write) {
                    let _ = write!(out, "{}", self);
                }
            }
        )*
    };
}

impl_writable_display!(
    i8, i16, i32, i64, i128, isize, u8, u16, u32, u64, u128, usize, f32, f64, char
);

impl Writable for bool {
    #[inline]
    fn write_to(&self, out: &mut dyn Write) {
        let _ = out.write_all(if *self { b"1" } else { b"0" });
    }
}

impl Writable for str {
    #[inline]
    fn write_to(&self, out: &mut dyn Write) {
        let _ = out.write_all(self.as_bytes());
    }
}

impl Writable for String {
    #[inline]
    fn write_to(&self, out: &mut dyn Write) {
        let _ = out.write_all(self.as_bytes());
    }
}

impl<T: Writable> Writable for [T] {
    #[inline]
    fn write_to(&self, out: &mut dyn Write) {
        for (i, item) in self.iter().enumerate() {
            if i > 0 {
                let _ = out.write_all(b" ");
            }
            item.write_to(out);
        }
    }
}

impl<T: Writable> Writable for Vec<T> {
    #[inline]
    fn write_to(&self, out: &mut dyn Write) {
        self.as_slice().write_to(out);
    }
}

impl<T: Writable, const N: usize> Writable for [T; N] {
    #[inline]
    fn write_to(&self, out: &mut dyn Write) {
        self.as_slice().write_to(out);
    }
}

impl<T: Writable> Writable for VecDeque<T> {
    #[inline]
    fn write_to(&self, out: &mut dyn Write) {
        for (i, item) in self.iter().enumerate() {
            if i > 0 {
                let _ = out.write_all(b" ");
            }
            item.write_to(out);
        }
    }
}

impl<T: Writable> Writable for BTreeSet<T> {
    #[inline]
    fn write_to(&self, out: &mut dyn Write) {
        for (i, item) in self.iter().enumerate() {
            if i > 0 {
                let _ = out.write_all(b" ");
            }
            item.write_to(out);
        }
    }
}

#[inline]
pub fn debug_enabled() -> bool {
    if cfg!(debug_assertions) {
        return std::env::var_os("DEBUG").map_or(true, |v| v != "0");
    }
    false
}

#[doc(hidden)]
pub fn emit_debug(names: &str, values: &[&dyn Debug]) {
    if !debug_enabled() {
        return;
    }
    let mut stderr = io::stderr().lock();
    let _ = write!(stderr, "\x1b[33m[debug] {names} = ");
    for (i, v) in values.iter().enumerate() {
        if i > 0 {
            let _ = write!(stderr, " | ");
        }
        let _ = write!(stderr, "{:?}", v);
    }
    let _ = writeln!(stderr, "\x1b[0m");
}

/// 生成类似 C++ `YESNO(Yes, No)` 的条件输出函数。
#[macro_export]
macro_rules! YESNO {
    ($yes_name:ident, $no_name:ident) => {
        #[inline]
        #[allow(non_snake_case)]
        pub fn $yes_name(value: bool) {
            $crate::wt!(if value {
                stringify!($yes_name)
            } else {
                stringify!($no_name)
            });
        }
        #[inline]
        #[allow(non_snake_case)]
        pub fn $no_name() {
            $crate::wt!(stringify!($no_name));
        }
    };
}

YESNO!(first, second);
YESNO!(First, Second);
YESNO!(Yes, No);
YESNO!(YES, NO);
YESNO!(possible, impossible);
YESNO!(Possible, Impossible);
YESNO!(POSSIBLE, IMPOSSIBLE);

/// 循环宏：`rep!(n, body)`、`rep!(i, n, body)`、`rep!(i, l, r, body)`、`rep!(i, l, r, step, body)`。
#[macro_export]
macro_rules! rep {
    ($n:expr, $body:expr $(,)?) => {
        for _ in 0..($n) {
            let _ = $body;
        }
    };
    ($i:ident, $n:expr, $body:expr $(,)?) => {
        for $i in 0..($n) {
            let _ = $body;
        }
    };
    ($i:ident, $a:expr, $b:expr, $body:expr $(,)?) => {
        for $i in ($a)..($b) {
            let _ = $body;
        }
    };
    ($i:ident, $a:expr, $b:expr, $step:expr, $body:expr $(,)?) => {
        for $i in (($a)..($b)).step_by(($step) as usize) {
            let _ = $body;
        }
    };
}

#[macro_export]
macro_rules! REP {
    ($($tt:tt)*) => {
        $crate::rep!($($tt)*)
    };
}

/// 倒序半开区间循环宏：`rrep!(n, body)`、`rrep!(i, n, body)`、`rrep!(i, l, r, body)`。
#[macro_export]
macro_rules! rrep {
    ($n:expr, $body:expr $(,)?) => {
        for _ in (0..($n)).rev() {
            let _ = $body;
        }
    };
    ($i:ident, $n:expr, $body:expr $(,)?) => {
        for $i in (0..($n)).rev() {
            let _ = $body;
        }
    };
    ($i:ident, $a:expr, $b:expr, $body:expr $(,)?) => {
        for $i in (($a)..($b)).rev() {
            let _ = $body;
        }
    };
}

#[macro_export]
macro_rules! RREP {
    ($($tt:tt)*) => {
        $crate::rrep!($($tt)*)
    };
}

/// 元素与元组解构遍历宏：`each!(x, range, body)`、`each!(k, v, range, body)` 等。
#[macro_export]
macro_rules! each {
    ($x:pat_param, $range:expr, $body:expr $(,)?) => {
        for $x in $range {
            let _ = $body;
        }
    };
    ($x:pat_param, $y:pat_param, $range:expr, $body:expr $(,)?) => {
        for ($x, $y) in $range {
            let _ = $body;
        }
    };
    ($x:pat_param, $y:pat_param, $z:pat_param, $range:expr, $body:expr $(,)?) => {
        for ($x, $y, $z) in $range {
            let _ = $body;
        }
    };
    ($w:pat_param, $x:pat_param, $y:pat_param, $z:pat_param, $range:expr, $body:expr $(,)?) => {
        for ($w, $x, $y, $z) in $range {
            let _ = $body;
        }
    };
}

/// 递归读取一个或多个已有可变变量（标量、元组、数组、`Vec`、多维 `Vec`）。
#[macro_export]
macro_rules! rd {
    ($($x:expr),+ $(,)?) => {
        $crate::__templa::base::with_scanner(|__sc| {
            $(
                $crate::__templa::base::ReadInPlace::read_in_place(&mut ($x), __sc);
            )+
        })
    };
}

/// `rd!` 的同义宏（因 `in` 为 Rust 关键字，提供 `in_!` 与 `input!`）。
#[macro_export]
macro_rules! in_ {
    ($($tt:tt)*) => {
        $crate::rd!($($tt)*)
    };
}

#[macro_export]
macro_rules! input {
    ($($tt:tt)*) => {
        $crate::rd!($($tt)*)
    };
}

/// 递归输出一个或多个值（空格分隔，末尾自动换行；按引用借用不转移所有权）。
#[macro_export]
macro_rules! wt {
    () => {
        $crate::__templa::base::with_writer(|__out| {
            let _ = __out.write_all(b"\n");
        })
    };
    ($first:expr $(, $rest:expr)* $(,)?) => {
        $crate::__templa::base::with_writer(|__out| {
            $crate::__templa::base::Writable::write_to(&($first), __out);
            $(
                let _ = __out.write_all(b" ");
                $crate::__templa::base::Writable::write_to(&($rest), __out);
            )*
            let _ = __out.write_all(b"\n");
        })
    };
}

/// `wt!` 的同义宏。
#[macro_export]
macro_rules! out {
    ($($tt:tt)*) => {
        $crate::wt!($($tt)*)
    };
}

/// 输出并立即刷新缓冲区（用于交互题）。
#[macro_export]
macro_rules! wt_flush {
    ($($tt:tt)*) => {{
        $crate::wt!($($tt)*);
        $crate::__templa::base::flush_out();
    }};
}

/// 黄色终端调试输出（`DEBUG=0` 或 OJ Release 编译下自动关闭）。
#[macro_export]
macro_rules! debug {
    ($($x:expr),+ $(,)?) => {{
        if $crate::__templa::base::debug_enabled() {
            $crate::__templa::base::emit_debug(
                stringify!($($x),+),
                &[$(&($x) as &dyn ::std::fmt::Debug),+],
            );
        }
    }};
}

#[macro_export]
macro_rules! dbg {
    ($($tt:tt)*) => {
        $crate::debug!($($tt)*)
    };
}

#[macro_export]
macro_rules! cp_dbg {
    ($($tt:tt)*) => {
        $crate::debug!($($tt)*)
    };
}

#[macro_export]
macro_rules! as_ {
    ($($tt:tt)*) => {
        assert!($($tt)*)
    };
}

#[macro_export]
macro_rules! INT {
    ($($name:ident),+ $(,)?) => {
        $(
            #[allow(unused_mut)]
            let mut $name: i32 = $crate::__templa::base::read_one::<i32>();
        )+
    };
}

#[macro_export]
macro_rules! LL {
    ($($name:ident),+ $(,)?) => {
        $(
            #[allow(unused_mut)]
            let mut $name: $crate::__templa::base::ll =
                $crate::__templa::base::read_one::<$crate::__templa::base::ll>();
        )+
    };
}

#[macro_export]
macro_rules! ULL {
    ($($name:ident),+ $(,)?) => {
        $(
            #[allow(unused_mut)]
            let mut $name: $crate::__templa::base::ull =
                $crate::__templa::base::read_one::<$crate::__templa::base::ull>();
        )+
    };
}

#[macro_export]
macro_rules! USIZE {
    ($($name:ident),+ $(,)?) => {
        $(
            #[allow(unused_mut)]
            let mut $name: usize = $crate::__templa::base::read_one::<usize>();
        )+
    };
}

#[macro_export]
macro_rules! I128 {
    ($($name:ident),+ $(,)?) => {
        $(
            #[allow(unused_mut)]
            let mut $name: i128 = $crate::__templa::base::read_one::<i128>();
        )+
    };
}

#[macro_export]
macro_rules! STR {
    ($($name:ident),+ $(,)?) => {
        $(
            #[allow(unused_mut)]
            let mut $name: String = $crate::__templa::base::read_one::<String>();
        )+
    };
}

#[macro_export]
macro_rules! BYTES {
    ($($name:ident),+ $(,)?) => {
        $(
            #[allow(unused_mut)]
            let mut $name: Vec<u8> = $crate::__templa::base::with_scanner(|__sc| __sc.next_token_bytes());
        )+
    };
}

#[macro_export]
macro_rules! CHR {
    ($($name:ident),+ $(,)?) => {
        $(
            #[allow(unused_mut)]
            let mut $name: char = $crate::__templa::base::read_one::<char>();
        )+
    };
}

#[macro_export]
macro_rules! DBL {
    ($($name:ident),+ $(,)?) => {
        $(
            #[allow(unused_mut)]
            let mut $name: f64 = $crate::__templa::base::read_one::<f64>();
        )+
    };
}

#[macro_export]
macro_rules! LD {
    ($($name:ident),+ $(,)?) => {
        $(
            #[allow(unused_mut)]
            let mut $name: $crate::__templa::base::ld =
                $crate::__templa::base::read_one::<$crate::__templa::base::ld>();
        )+
    };
}

/// 声明含 `n` 个元素的 `Vec<T>` 并从输入递归读入。
#[macro_export]
macro_rules! VEC {
    ($t:ty, $name:ident, $n:expr $(,)?) => {
        #[allow(unused_mut)]
        let mut $name: Vec<$t> = {
            let __len = ($n) as usize;
            $crate::__templa::base::with_scanner(|__sc| {
                (0..__len)
                    .map(|_| <$t as $crate::__templa::base::Readable>::read(__sc))
                    .collect()
            })
        };
    };
}

/// 声明含 `n` 个元素的 0-based `Vec<T>`（读入 1-based 下标后自动减 1）。
#[macro_export]
macro_rules! VEC1 {
    ($t:ty, $name:ident, $n:expr $(,)?) => {
        #[allow(unused_mut)]
        let mut $name: Vec<$t> = {
            let __len = ($n) as usize;
            $crate::__templa::base::with_scanner(|__sc| {
                (0..__len)
                    .map(|_| <$t as $crate::__templa::base::Readable>::read(__sc) - (1 as $t))
                    .collect()
            })
        };
    };
}

/// 声明固定长度数组 `[T; N]` 并递归读取所有元素。
#[macro_export]
macro_rules! ARR {
    ($t:ty, $name:ident, $n:expr $(,)?) => {
        #[allow(unused_mut)]
        let mut $name: [$t; $n] =
            $crate::__templa::base::read_one::<[$t; $n]>();
    };
}

/// 声明固定长度数组 `[T; N]` 并以默认值或给定初值填充，不读取输入。
#[macro_export]
macro_rules! arr {
    ($t:ty, $name:ident, $n:expr $(,)?) => {
        #[allow(unused_mut)]
        let mut $name: [$t; $n] = ::std::array::from_fn(|_| <$t>::default());
    };
    ($t:ty, $name:ident, $n:expr, $val:expr $(,)?) => {
        #[allow(unused_mut)]
        let mut $name: [$t; $n] = [$val; $n];
    };
}

/// 声明二维 `Vec<Vec<T>>`（不读入输入），对应 C++ `vv(type, name, h, w, val)`。
#[macro_export]
macro_rules! vv {
    ($t:ty, $name:ident, $h:expr, $w:expr $(,)?) => {
        #[allow(unused_mut)]
        let mut $name: Vec<Vec<$t>> = vec![vec![<$t>::default(); ($w) as usize]; ($h) as usize];
    };
    ($t:ty, $name:ident, $h:expr, $w:expr, $val:expr $(,)?) => {
        #[allow(unused_mut)]
        let mut $name: Vec<Vec<$t>> = vec![vec![$val; ($w) as usize]; ($h) as usize];
    };
}

/// 声明三维 `Vec<Vec<Vec<T>>>`（不读入输入），对应 C++ `vvv(type, name, h, w, d, val)`。
#[macro_export]
macro_rules! vvv {
    ($t:ty, $name:ident, $h:expr, $w:expr, $d:expr $(,)?) => {
        #[allow(unused_mut)]
        let mut $name: Vec<Vec<Vec<$t>>> =
            vec![vec![vec![<$t>::default(); ($d) as usize]; ($w) as usize]; ($h) as usize];
    };
    ($t:ty, $name:ident, $h:expr, $w:expr, $d:expr, $val:expr $(,)?) => {
        #[allow(unused_mut)]
        let mut $name: Vec<Vec<Vec<$t>>> =
            vec![vec![vec![$val; ($d) as usize]; ($w) as usize]; ($h) as usize];
    };
}

/// 声明 `h x w` 二维 `Vec<Vec<T>>` 并从输入递归读取所有元素。
#[macro_export]
macro_rules! VV {
    ($t:ty, $name:ident, $h:expr, $w:expr $(,)?) => {
        #[allow(unused_mut)]
        let mut $name: Vec<Vec<$t>> = {
            let (__h, __w) = (($h) as usize, ($w) as usize);
            $crate::__templa::base::with_scanner(|__sc| {
                (0..__h)
                    .map(|_| {
                        (0..__w)
                            .map(|_| <$t as $crate::__templa::base::Readable>::read(__sc))
                            .collect()
                    })
                    .collect()
            })
        };
    };
}

/// 声明 `h x w x d` 三维 `Vec<Vec<Vec<T>>>` 并从输入递归读取所有元素。
#[macro_export]
macro_rules! VVV {
    ($t:ty, $name:ident, $h:expr, $w:expr, $d:expr $(,)?) => {
        #[allow(unused_mut)]
        let mut $name: Vec<Vec<Vec<$t>>> = {
            let (__h, __w, __d) = (($h) as usize, ($w) as usize, ($d) as usize);
            $crate::__templa::base::with_scanner(|__sc| {
                (0..__h)
                    .map(|_| {
                        (0..__w)
                            .map(|_| {
                                (0..__d)
                                    .map(|_| <$t as $crate::__templa::base::Readable>::read(__sc))
                                    .collect()
                            })
                            .collect()
                    })
                    .collect()
            })
        };
    };
}

pub use crate::{
    arr, as_, cp_dbg, debug, each, in_, input, out, rd, rep, rrep, vv, vvv, wt, wt_flush, ARR,
    BYTES, CHR, DBL, I128, INT, LD, LL, REP, RREP, STR, ULL, USIZE, VEC, VEC1, VV, VVV, YESNO,
};
}
// ---- end templa::base ----
// ---- begin templa::common ----
pub mod common {
//! 常用预处理、二分查找、前缀和、离散化与基础数论工具。
//! Common precomputation, binary search, prefix sums, compression, and basic number theory.

use crate::templa::base::ll;
use std::cmp::Reverse;
use std::collections::{BinaryHeap, VecDeque};
use std::ops::Add;

/// 整数单调谓词二分查找：`check(ok) == true` 且 `check(ng) == false`。
/// 支持 `ok < ng` 或 `ok > ng`，两端点相邻时返回 `ok`。
pub fn binary_search<F: FnMut(ll) -> bool>(
    mut check: F,
    mut ok: ll,
    mut ng: ll,
    check_ok: bool,
) -> ll {
    if check_ok {
        assert!(check(ok) && !check(ng), "binary_search endpoint contract violated");
    }
    while (ok as i128 - ng as i128).abs() > 1 {
        let sum = ok as i128 + ng as i128;
        let mid = (sum / 2) as ll;
        if check(mid) {
            ok = mid;
        } else {
            ng = mid;
        }
    }
    ok
}

/// 默认开启端点校验的快捷整数二分。
#[inline]
pub fn bsearch<F: FnMut(ll) -> bool>(check: F, ok: ll, ng: ll) -> ll {
    binary_search(check, ok, ng, true)
}

/// 实数范围单调谓词二分搜索，默认建议 `iterations = 100`。
pub fn binary_search_real<F: FnMut(f64) -> bool>(
    mut check: F,
    mut ok: f64,
    mut ng: f64,
    iterations: usize,
) -> f64 {
    assert!(check(ok) && !check(ng), "binary_search_real endpoint contract violated");
    for _ in 0..iterations {
        let mid = 0.5 * (ok + ng);
        if check(mid) {
            ok = mid;
        } else {
            ng = mid;
        }
    }
    0.5 * (ok + ng)
}

#[inline]
pub fn bsearch_real<F: FnMut(f64) -> bool>(check: F, ok: f64, ng: f64) -> f64 {
    binary_search_real(check, ok, ng, 100)
}

/// 有序切片上的 `lower_bound` 下标（第一个 `>= target` 的位置）。
#[inline]
pub fn lb<T: Ord>(values: &[T], target: &T) -> usize {
    values.partition_point(|x| x < target)
}

/// 返回 `ll` 的 `LB`，与原 C++ `xk::LB` 一致。
#[inline]
#[allow(non_snake_case)]
pub fn LB<T: Ord>(values: &[T], target: &T) -> ll {
    lb(values, target) as ll
}

/// 有序切片上的 `upper_bound` 下标（第一个 `> target` 的位置）。
#[inline]
pub fn ub<T: Ord>(values: &[T], target: &T) -> usize {
    values.partition_point(|x| x <= target)
}

/// 返回 `ll` 的 `UB`，与原 C++ `xk::UB` 一致。
#[inline]
#[allow(non_snake_case)]
pub fn UB<T: Ord>(values: &[T], target: &T) -> ll {
    ub(values, target) as ll
}

/// 构造前缀和：`leading_zero = true` 时长度为 `n + 1` 且首项为 `T::default()`。
pub fn cumsum<T: Clone + Default + Add<Output = T>>(values: &[T], leading_zero: bool) -> Vec<T> {
    let mut prefix = Vec::with_capacity(values.len() + usize::from(leading_zero));
    if leading_zero {
        prefix.push(T::default());
    }
    for v in values {
        let next = match prefix.last() {
            Some(prev) => prev.clone() + v.clone(),
            None => v.clone(),
        };
        prefix.push(next);
    }
    prefix
}

/// 默认带前导零的前缀和：`prefix[i + 1] = sum(values[0..=i])`。
#[inline]
pub fn prefix_sums<T: Clone + Default + Add<Output = T>>(values: &[T]) -> Vec<T> {
    cumsum(values, true)
}

/// 排序并去重。
#[inline]
pub fn sort_unique<T: Ord>(values: &mut Vec<T>) {
    values.sort();
    values.dedup();
}

/// 连续相同元素的游程编码，返回 `(值, 连续长度)`。
pub fn run_length_encode<T: PartialEq + Clone>(values: &[T]) -> Vec<(T, ll)> {
    let mut result: Vec<(T, ll)> = Vec::new();
    for v in values {
        if let Some(last) = result.last_mut() {
            if &last.0 == v {
                last.1 += 1;
                continue;
            }
        }
        result.push((v.clone(), 1));
    }
    result
}

/// 坐标压缩（离散化），返回 `(排序去重后的值, 每个输入元素的 0-based 排名)`。
pub fn coordinate_compress<T: Ord + Clone>(input: &[T]) -> (Vec<T>, Vec<usize>) {
    let mut values = input.to_vec();
    sort_unique(&mut values);
    let rank = input.iter().map(|x| lb(&values, x)).collect();
    (values, rank)
}

/// 统计切片中等于 `target` 的元素个数。
#[inline]
pub fn count_value<T: PartialEq>(values: &[T], target: &T) -> ll {
    values.iter().filter(|&x| x == target).count() as ll
}

/// 统计满足谓词的元素个数。
#[inline]
pub fn count_if_value<T, F: FnMut(&T) -> bool>(values: &[T], mut predicate: F) -> ll {
    values.iter().filter(|x| predicate(x)).count() as ll
}

/// 从 `Vec` 中删除所有满足 `predicate` 的元素（与原 C++ `filter_inplace` 语义一致）。
#[inline]
pub fn filter_inplace<T, F: FnMut(&T) -> bool>(values: &mut Vec<T>, mut predicate: F) {
    values.retain(|x| !predicate(x));
}

/// 生成 `[first, first + n)` 的 `Vec<ll>`。
#[inline]
pub fn iota_vector(n: usize, first: ll) -> Vec<ll> {
    (0..n).map(|i| first + i as ll).collect()
}

#[inline]
pub fn pop_front<T>(values: &mut VecDeque<T>) -> T {
    values.pop_front().expect("pop_front on empty VecDeque")
}

#[inline]
pub fn pop_back<T>(values: &mut Vec<T>) -> T {
    values.pop().expect("pop_back on empty Vec")
}

#[inline]
pub fn pop_heap<T: Ord>(values: &mut BinaryHeap<T>) -> T {
    values.pop().expect("pop_heap on empty BinaryHeap")
}

#[inline]
pub fn pop_min_heap<T: Ord>(values: &mut BinaryHeap<Reverse<T>>) -> T {
    values.pop().expect("pop_min_heap on empty min-heap").0
}

/// 向负无穷方向取整 `floor(a / b)`；要求 `b != 0`。
#[inline]
pub fn floor_div(a: ll, b: ll) -> ll {
    assert!(b != 0, "division by zero in floor_div");
    let q = a / b;
    let r = a % b;
    if r != 0 && ((a < 0) != (b < 0)) {
        q - 1
    } else {
        q
    }
}

/// 向正无穷方向取整 `ceil(a / b)`；要求 `b != 0`。
#[inline]
pub fn ceil_div(a: ll, b: ll) -> ll {
    assert!(b != 0, "division by zero in ceil_div");
    let q = a / b;
    let r = a % b;
    if r != 0 && ((a < 0) == (b < 0)) {
        q + 1
    } else {
        q
    }
}

#[inline]
pub fn gcd(mut a: ll, mut b: ll) -> ll {
    a = a.wrapping_abs();
    b = b.wrapping_abs();
    while b != 0 {
        let t = a % b;
        a = b;
        b = t;
    }
    a
}

#[inline]
pub fn lcm(a: ll, b: ll) -> ll {
    if a == 0 || b == 0 {
        0
    } else {
        (a / gcd(a, b)).checked_mul(b.abs()).expect("lcm overflow")
    }
}

/// 计算 `a^exponent mod modulo`；要求 `exponent >= 0` 且 `modulo > 0`。
#[inline]
pub fn mod_pow(a: ll, mut exponent: ll, modulo: ll) -> ll {
    assert!(modulo > 0 && exponent >= 0, "invalid mod_pow arguments");
    let m = modulo as i128;
    let mut base = (a as i128).rem_euclid(m);
    let mut result = 1i128 % m;
    while exponent > 0 {
        if exponent & 1 == 1 {
            result = result * base % m;
        }
        base = base * base % m;
        exponent >>= 1;
    }
    result as ll
}

/// 正整数试除质因数分解，返回升序 `(质因数, 指数)`。
pub fn factorize(mut n: ll) -> Vec<(ll, ll)> {
    assert!(n > 0, "factorize requires n > 0");
    let mut factors = Vec::new();
    let mut p: ll = 2;
    while p <= n / p {
        if n % p == 0 {
            let mut exp: ll = 0;
            while n % p == 0 {
                n /= p;
                exp += 1;
            }
            factors.push((p, exp));
        }
        p += if p == 2 { 1 } else { 2 };
    }
    if n > 1 {
        factors.push((n, 1));
    }
    factors
}

/// 按升序返回正整数 `n` 的所有正因数。
pub fn divisors(n: ll) -> Vec<ll> {
    assert!(n > 0, "divisors requires n > 0");
    let mut low = Vec::new();
    let mut high = Vec::new();
    let mut d: ll = 1;
    while d <= n / d {
        if n % d == 0 {
            low.push(d);
            if d != n / d {
                high.push(n / d);
            }
        }
        d += 1;
    }
    low.extend(high.into_iter().rev());
    low
}

/// 埃氏布尔质数筛，`result[x]` 表示 `x` 是否为质数（`0..=n`）。
pub fn prime_sieve(n: usize) -> Vec<bool> {
    let mut prime = vec![true; n + 1];
    prime[0] = false;
    if n >= 1 {
        prime[1] = false;
    }
    let mut p = 2usize;
    while p <= n / p {
        if prime[p] {
            let mut x = p * p;
            while x <= n {
                prime[x] = false;
                x += p;
            }
        }
        p += 1;
    }
    prime
}
}
// ---- end templa::common ----
// ---- begin templa::math ----
pub mod math {
// -- module templa::math::modint --
pub mod modint {
//! 轻量统一模整数模块：`StaticModInt<M>` 与 `DynamicModInt<ID>`，无全局大表预分配。
//! Unified lightweight modular arithmetic (`StaticModInt<M>` & `DynamicModInt<ID>`).

use crate::templa::base::{FastScanner, ReadInPlace, Readable, Writable};
use std::fmt::{self, Debug, Display};
use std::io::Write;
use std::iter::{Product, Sum};
use std::ops::{Add, AddAssign, Div, DivAssign, Mul, MulAssign, Neg, Sub, SubAssign};
use std::sync::atomic::{AtomicU32, Ordering};

#[inline]
fn mod_inv_u32(a: u32, m: u32) -> u32 {
    assert!(m > 0, "modulus must be positive");
    let mut r = m as i64;
    let mut s = (a % m) as i64;
    let mut x = 0i64;
    let mut y = 1i64;
    while s != 0 {
        let q = r / s;
        let nr = r - q * s;
        r = s;
        s = nr;
        let nx = x - q * y;
        x = y;
        y = nx;
    }
    assert!(r == 1, "modular inverse does not exist for a={a}, m={m}");
    x.rem_euclid(m as i64) as u32
}

#[inline]
fn mod_pow_u32(a: u32, mut n: u64, m: u32) -> u32 {
    if m == 1 {
        return 0;
    }
    let m64 = m as u64;
    let mut base = (a as u64) % m64;
    let mut res = 1u64;
    while n > 0 {
        if n & 1 == 1 {
            res = res * base % m64;
        }
        base = base * base % m64;
        n >>= 1;
    }
    res as u32
}

/// 模整数通用 Trait，供组合数、NTT、形式幂级数、矩阵、BM、计数 DP 统一泛型调用。
pub trait ModIntBase:
    Copy
    + Clone
    + Default
    + PartialEq
    + Eq
    + Debug
    + Display
    + Add<Output = Self>
    + Sub<Output = Self>
    + Mul<Output = Self>
    + Div<Output = Self>
    + Neg<Output = Self>
    + AddAssign
    + SubAssign
    + MulAssign
    + DivAssign
    + Sum
    + Product
    + From<i64>
    + From<i32>
    + From<usize>
    + From<u32>
    + From<u64>
{
    fn modulus() -> u32;
    fn raw(val: u32) -> Self;
    fn val(self) -> u32;
    fn new<T: Into<i128>>(x: T) -> Self;
    fn pow(self, exp: u64) -> Self;
    fn inv(self) -> Self;
    #[inline]
    fn zero() -> Self {
        Self::raw(0)
    }
    #[inline]
    fn one() -> Self {
        Self::from(1i32)
    }
}

/// 编译期固定正模数 `1 <= M <= i32::MAX as u32`。
#[derive(Copy, Clone, Default, PartialEq, Eq, Hash)]
pub struct StaticModInt<const M: u32> {
    value: u32,
}

impl<const M: u32> StaticModInt<M> {
    #[inline]
    pub const fn mod_val() -> u32 {
        assert!(M >= 1, "StaticModInt modulus must be >= 1");
        M
    }

    #[inline]
    pub fn new<T: Into<i128>>(x: T) -> Self {
        let m = Self::mod_val() as i128;
        Self {
            value: x.into().rem_euclid(m) as u32,
        }
    }

    #[inline]
    pub const fn raw(x: u32) -> Self {
        assert!(x < M, "StaticModInt::raw out of range");
        Self { value: x }
    }

    #[inline]
    pub const fn val(self) -> u32 {
        self.value
    }

    #[inline]
    pub fn pow(self, n: u64) -> Self {
        Self {
            value: mod_pow_u32(self.value, n, M),
        }
    }

    #[inline]
    pub fn inv(self) -> Self {
        Self {
            value: mod_inv_u32(self.value, M),
        }
    }
}

/// 按 `ID` 隔离的运行期动态正模数（默认初始值 `998244353`，支持 `0..16` 独立通道）。
#[derive(Copy, Clone, Default, PartialEq, Eq, Hash)]
pub struct DynamicModInt<const ID: usize = 0> {
    value: u32,
}

const MAX_DYN_MOD_IDS: usize = 16;
static DYN_MODULI: [AtomicU32; MAX_DYN_MOD_IDS] = [
    AtomicU32::new(998_244_353),
    AtomicU32::new(998_244_353),
    AtomicU32::new(998_244_353),
    AtomicU32::new(998_244_353),
    AtomicU32::new(998_244_353),
    AtomicU32::new(998_244_353),
    AtomicU32::new(998_244_353),
    AtomicU32::new(998_244_353),
    AtomicU32::new(998_244_353),
    AtomicU32::new(998_244_353),
    AtomicU32::new(998_244_353),
    AtomicU32::new(998_244_353),
    AtomicU32::new(998_244_353),
    AtomicU32::new(998_244_353),
    AtomicU32::new(998_244_353),
    AtomicU32::new(998_244_353),
];

impl<const ID: usize> DynamicModInt<ID> {
    #[inline]
    pub fn mod_val() -> u32 {
        assert!(ID < MAX_DYN_MOD_IDS, "DynamicModInt ID must be < 16");
        DYN_MODULI[ID].load(Ordering::Relaxed)
    }

    /// 设置动态模数（`1 <= m <= i32::MAX`）；修改后必须重建所有已有数值与组合数表。
    #[inline]
    pub fn set_mod(m: u32) {
        assert!(ID < MAX_DYN_MOD_IDS, "DynamicModInt ID must be < 16");
        assert!(
            (1..=i32::MAX as u32).contains(&m),
            "DynamicModInt modulus must be in 1..=i32::MAX"
        );
        DYN_MODULI[ID].store(m, Ordering::Relaxed);
    }

    #[inline]
    pub fn new<T: Into<i128>>(x: T) -> Self {
        let m = Self::mod_val() as i128;
        Self {
            value: x.into().rem_euclid(m) as u32,
        }
    }

    #[inline]
    pub fn raw(x: u32) -> Self {
        assert!(x < Self::mod_val(), "DynamicModInt::raw out of range");
        Self { value: x }
    }

    #[inline]
    pub const fn val(self) -> u32 {
        self.value
    }

    #[inline]
    pub fn pow(self, n: u64) -> Self {
        Self {
            value: mod_pow_u32(self.value, n, Self::mod_val()),
        }
    }

    #[inline]
    pub fn inv(self) -> Self {
        Self {
            value: mod_inv_u32(self.value, Self::mod_val()),
        }
    }
}

macro_rules! impl_modint_common {
    ($ty:ident < const $param:ident : $pty:ty >) => {
        impl<const $param: $pty> ModIntBase for $ty<$param> {
            #[inline]
            fn modulus() -> u32 {
                Self::mod_val()
            }
            #[inline]
            fn raw(val: u32) -> Self {
                Self::raw(val)
            }
            #[inline]
            fn val(self) -> u32 {
                self.val()
            }
            #[inline]
            fn new<T: Into<i128>>(x: T) -> Self {
                Self::new(x)
            }
            #[inline]
            fn pow(self, exp: u64) -> Self {
                self.pow(exp)
            }
            #[inline]
            fn inv(self) -> Self {
                self.inv()
            }
        }

        impl<const $param: $pty> Display for $ty<$param> {
            fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
                write!(f, "{}", self.value)
            }
        }

        impl<const $param: $pty> Debug for $ty<$param> {
            fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
                write!(f, "{}", self.value)
            }
        }

        impl<const $param: $pty> Readable for $ty<$param> {
            #[inline]
            fn read(sc: &mut FastScanner) -> Self {
                Self::new(sc.next_i128())
            }
        }

        impl<const $param: $pty> ReadInPlace for $ty<$param> {
            #[inline]
            fn read_in_place(&mut self, sc: &mut FastScanner) {
                *self = Self::read(sc);
            }
        }

        impl<const $param: $pty> Writable for $ty<$param> {
            #[inline]
            fn write_to(&self, out: &mut dyn Write) {
                let _ = write!(out, "{}", self.value);
            }
        }

        impl<const $param: $pty> From<i64> for $ty<$param> {
            #[inline]
            fn from(x: i64) -> Self {
                Self::new(x)
            }
        }
        impl<const $param: $pty> From<i32> for $ty<$param> {
            #[inline]
            fn from(x: i32) -> Self {
                Self::new(x)
            }
        }
        impl<const $param: $pty> From<i128> for $ty<$param> {
            #[inline]
            fn from(x: i128) -> Self {
                Self::new(x)
            }
        }
        impl<const $param: $pty> From<u32> for $ty<$param> {
            #[inline]
            fn from(x: u32) -> Self {
                let m = Self::mod_val();
                Self { value: x % m }
            }
        }
        impl<const $param: $pty> From<u64> for $ty<$param> {
            #[inline]
            fn from(x: u64) -> Self {
                let m = Self::mod_val() as u64;
                Self {
                    value: (x % m) as u32,
                }
            }
        }
        impl<const $param: $pty> From<usize> for $ty<$param> {
            #[inline]
            fn from(x: usize) -> Self {
                Self::from(x as u64)
            }
        }

        impl<const $param: $pty> AddAssign for $ty<$param> {
            #[inline]
            fn add_assign(&mut self, rhs: Self) {
                let m = Self::mod_val();
                let (mut s, over) = self.value.overflowing_add(rhs.value);
                if over || s >= m {
                    s = s.wrapping_sub(m);
                }
                self.value = s;
            }
        }

        impl<const $param: $pty> SubAssign for $ty<$param> {
            #[inline]
            fn sub_assign(&mut self, rhs: Self) {
                let m = Self::mod_val();
                self.value = if self.value >= rhs.value {
                    self.value - rhs.value
                } else {
                    self.value.wrapping_add(m).wrapping_sub(rhs.value)
                };
            }
        }

        impl<const $param: $pty> MulAssign for $ty<$param> {
            #[inline]
            fn mul_assign(&mut self, rhs: Self) {
                let m = Self::mod_val() as u64;
                self.value = ((self.value as u64) * (rhs.value as u64) % m) as u32;
            }
        }

        impl<const $param: $pty> DivAssign for $ty<$param> {
            #[inline]
            fn div_assign(&mut self, rhs: Self) {
                *self *= rhs.inv();
            }
        }

        impl<const $param: $pty> Add for $ty<$param> {
            type Output = Self;
            #[inline]
            fn add(mut self, rhs: Self) -> Self {
                self += rhs;
                self
            }
        }

        impl<const $param: $pty> Sub for $ty<$param> {
            type Output = Self;
            #[inline]
            fn sub(mut self, rhs: Self) -> Self {
                self -= rhs;
                self
            }
        }

        impl<const $param: $pty> Mul for $ty<$param> {
            type Output = Self;
            #[inline]
            fn mul(mut self, rhs: Self) -> Self {
                self *= rhs;
                self
            }
        }

        impl<const $param: $pty> Div for $ty<$param> {
            type Output = Self;
            #[inline]
            fn div(mut self, rhs: Self) -> Self {
                self /= rhs;
                self
            }
        }

        impl<const $param: $pty> Neg for $ty<$param> {
            type Output = Self;
            #[inline]
            fn neg(self) -> Self {
                if self.value == 0 {
                    self
                } else {
                    Self {
                        value: Self::mod_val() - self.value,
                    }
                }
            }
        }

        impl<const $param: $pty> Sum for $ty<$param> {
            fn sum<I: Iterator<Item = Self>>(iter: I) -> Self {
                let mut acc = Self::default();
                for x in iter {
                    acc += x;
                }
                acc
            }
        }

        impl<const $param: $pty> Product for $ty<$param> {
            fn product<I: Iterator<Item = Self>>(iter: I) -> Self {
                let mut acc = Self::from(1i32);
                for x in iter {
                    acc *= x;
                }
                acc
            }
        }
    };
}

impl_modint_common!(StaticModInt<const M: u32>);
impl_modint_common!(DynamicModInt<const ID: usize>);

pub type ModInt998244353 = StaticModInt<998_244_353>;
pub type ModInt1000000007 = StaticModInt<1_000_000_007>;
}
}
// ---- end templa::math ----
pub use crate::dbg;
}
