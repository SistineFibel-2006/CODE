module Stack = struct
  type 'a t = 'a list

  let empty = []
  let is_empty stack = if stack = [] then true else false
  let push item stack = item :: stack
  let peek = function [] -> None | x :: _ -> Some x
  let pop = function [] -> None | _ :: remaining_stack -> Some remaining_stack
end

module Queue = struct
  type 'a t = 'a list

  let empty = []
  let is_empty queue = if queue = [] then true else false
  let enqueue item queue = queue @ [ item ]
  let peek = function [] -> None | item :: _ -> Some item
  let dequeue = function [] -> None | _ :: remain -> Some remain
end

module Browser = struct
  type t = {
    current : string;
    p_page : string Stack.t;
    n_page : string Stack.t;
  }

  let start (url : string) =
    { current = url; p_page = Stack.empty; n_page = Stack.empty }

  let current (browser : t) = browser.current

  let visit (url : string) (browser : t) : t =
    {
      current = url;
      p_page = Stack.push browser.current browser.p_page;
      n_page = Stack.empty;
    }

  let go_back (browser : t) : t option =
    match (Stack.peek browser.p_page, Stack.pop browser.p_page) with
    | Some page, Some n ->
        Some
          {
            current = page;
            p_page = n;
            n_page = Stack.push browser.current browser.n_page;
          }
    | _ -> None

  let go_forward (browser : t) : t option =
    let b = browser in
    match (Stack.peek b.n_page, Stack.pop b.n_page) with
    | Some page, Some p ->
        Some
          {
            current = page;
            p_page = Stack.(push b.current b.p_page);
            n_page = p;
          }
    | _ -> None
end

module HelpDesk = struct
  type t = { waiting : string Queue.t; helped : string Stack.t }

  let empty = { waiting = Queue.empty; helped = Stack.empty }

  let arrive name desk =
    { waiting = Queue.(enqueue name desk.waiting); helped = desk.helped }

  let serve desk =
    if desk.waiting = Queue.empty then None
    else
      match (Queue.(peek desk.waiting), Queue.(dequeue desk.waiting)) with
      | Some stu, Some q ->
          Some (stu, { waiting = q; helped = Stack.(push stu desk.helped) })
      | _ -> None

  let rec completed desk : string list =
    let rec go acc xs =
      match xs with [] -> acc | h :: t -> go (acc @ [ h ]) t
    in
    go [] desk
end

module type ComplexSig = sig
  type t = float * float

  val zero : t
  val add : t -> t -> t
end

module type Generator = sig
  type state

  val initial : state
  val next : state -> int * state
end

module Counter : Generator = struct
  type state = int

  let initial = 0
  let next n = (n, n + 1)
end

module Fibonacci : Generator = struct
  type state = int * int

  let initial = (0, 1)
  let next (a, b) = (a, (b, a + b))
end

let take (module G : Generator) x : int list =
  let rec go state re acc =
    if re <= 0 then List.rev acc
    else
      let v, ns = G.next state in
      go ns (re - 1) (v :: acc)
  in
  go G.initial x []

let generators : (string * (module Generator)) list =
  [ ("counter", (module Counter)); ("fibonacci", (module Fibonacci)) ]

let sample (name : string) (n : int) : int list option =
  match List.assoc_opt name generators with
  | None -> None
  | Some g -> Some (take g n)

module ListQueue = Queue

(** Creates a ListQueue filled with [n] elements. *)
let fill_listqueue n =
  let rec loop n q =
    if n = 0 then q else loop (n - 1) (ListQueue.enqueue n q)
  in
  loop n ListQueue.empty
(** like 20000 for 10sec *)

module type Queue = sig
  type 'a t
  (** An ['a t] is a queue whose elements have type ['a]. *)

  exception Empty
  (** Raised if [front] or [dequeue] is applied to the empty queue. *)

  val empty : 'a t
  (** [empty] is the empty queue. *)

  val is_empty : 'a t -> bool
  (** [is_empty q] is whether [q] is empty. *)

  val enqueue : 'a -> 'a t -> 'a t
  (** [enqueue x q] is the queue [q] with [x] added to the end. *)

  val front : 'a t -> 'a
  (** [front q] is the element at the front of the queue. Raises [Empty] if [q]
      is empty. *)

  val dequeue : 'a t -> 'a t
  (** [dequeue q] is the queue containing all the elements of [q] except the
      front of [q]. Raises [Empty] if [q] is empty. *)

  val size : 'a t -> int
  (** [size q] is the number of elements in [q]. *)

  val to_list : 'a t -> 'a list
  (** [to_list q] is a list containing the elements of [q] in order from front
      to back. *)
end

module BatchedQueue : Queue = struct
  type 'a t = { o : 'a list; i : 'a list }
  (** [{o; i}] represents the queue [o @ List.rev i]. For example,
      [{o = [1; 2]; i = [5; 4; 3]}] represents the queue [1, 2, 3, 4, 5], where
      [1] is the front element. To avoid ambiguity about emptiness, whenever
      only one of the lists is empty, it must be [i]. For example,
      [{o = [1]; i = []}] is a legal representation, but [{o = []; i = [1]}] is
      not. This implies that if [o] is empty, [i] must also be empty. *)

  exception Empty

  let empty = { o = []; i = [] }
  let is_empty = function { o = [] } -> true | _ -> false

  let enqueue x = function
    | { o = [] } -> { o = [ x ]; i = [] }
    | { o; i } -> { o; i = x :: i }

  let front = function { o = [] } -> raise Empty | { o = h :: _ } -> h

  let dequeue = function
    | { o = [] } -> raise Empty
    | { o = [ _ ]; i } -> { o = List.rev i; i = [] }
    | { o = _ :: t; i } -> { o = t; i }

  let size { o; i } = List.(length o + length i)
  let to_list { o; i } = o @ List.rev i
end

(** like 100000000 for 10sec *)
let fill_batchedqueue n =
  let rec loop n q =
    if n = 0 then q else loop (n - 1) (BatchedQueue.enqueue n q)
  in
  loop n BatchedQueue.empty

module type Map = sig
  type ('k, 'v) t

  val empty : ('k, 'v) t
  val insert : 'k -> 'v -> ('k, 'v) t -> ('k, 'v) t
  val lookup : 'k -> ('k, 'v) t -> 'v
end

module BstMap : Map = struct
  type 'a tree = Leaf | Node of 'a * 'a tree * 'a tree
  type ('k, 'v) t = ('k * 'v) tree

  let empty = Leaf

  let rec insert k v = function
    | Leaf -> Node ((k, v), Leaf, Leaf)
    | Node ((k', v'), l, r) ->
        if k = k' then Node ((k, v), l, r)
        else if k < k' then Node ((k', v'), insert k v l, r)
        else Node ((k', v'), l, insert k v r)

  let rec lookup k = function
    | Leaf -> failwith "ERROR"
    | Node ((k', v'), l, r) ->
        if k = k' then v' else if k < k' then lookup k l else lookup k r
end

module type Fraction = sig
  (* A fraction is a rational number p/q, where q != 0. *)
  type t

  val make : int -> int -> t
  (** [make n d] represents n/d, a fraction with numerator [n] and denominator
      [d]. Requires d <> 0. *)

  val numerator : t -> int
  val denominator : t -> int
  val to_string : t -> string
  val to_float : t -> float
  val add : t -> t -> t
  val mul : t -> t -> t
end

module IntFrac : Fraction = struct
  (** [gcd x y] is the greatest common divisor of [x] and [y]. Requires: [x] and
      [y] are positive. *)
  let rec gcd x y =
    if x = 0 then y else if x < y then gcd (y - x) x else gcd y (x - y)

  type t = int * int

  let rec reduce (p : t) : t =
    let x, y = p in
    if y < 0 then reduce (-x, -y)
    else if x < 0 then
      let g = gcd (-x) y in
      (x / g, y / g)
    else
      let g = gcd x y in
      (x / g, y / g)

  let make p = function
    | 0 -> failwith "divisor can not be 0"
    | q -> reduce (p, q)

  let numerator t = fst t
  let denominator t = snd t
  let to_string t = string_of_int (fst t) ^ "/" ^ string_of_int (snd t)
  let to_float t = float_of_int (fst t) /. float_of_int (snd t)

  let add x y =
    match snd x + snd y with
    | 0 -> failwith "divisor can not be 0"
    | q -> reduce (fst x + fst y, q)

  let mul x y = reduce (fst x * fst y, snd x * snd y)
end

module type CachedList = sig
  type 'a t

  val empty : 'a t
  val cons : 'a -> 'a t -> 'a t
  val tail : 'a t -> 'a t option
  val append : 'a t -> 'a t -> 'a t
  val length : 'a t -> int
  val to_list : 'a t -> 'a list
end

module PairCachedList : CachedList = struct
  type 'a t = int * 'a list

  let empty = (0, [])

  let cons item x =
    let len, xs = x in
    (len + 1, item :: xs)

  let tail = function
    | 0, [] -> None
    | len, _ :: t -> Some (len - 1, t)
    | _ -> None

  let append x y = (fst x + fst y, snd x @ snd y)
  let length x = fst x
  let to_list x = snd x
end

module NodeCachedList : CachedList = struct
  type 'a t = Empty | Node of int * 'a * 'a t

  let empty = Empty
  let length = function Empty -> 0 | Node (len, _, _) -> len
  let cons item xs = Node (1 + length xs, item, xs)
  let tail = function Empty -> None | Node (_, _, xs) -> Some xs

  let rec append xs ys =
    match xs with Empty -> ys | Node (_, x, rest) -> cons x (append rest ys)

  let rec to_list = function Empty -> [] | Node (_, x, xs) -> x :: to_list xs
end

module CharMap = Map.Make (Char)

let charmap =
  CharMap.(
    empty |> add 'A' "Alpha" |> add 'E' "Echo" |> add 'S' "Sierra"
    |> add 'V' "Victor")

let findE = CharMap.find 'E' charmap
let newmap = CharMap.(charmap |> remove 'A')
let findA = CharMap.mem 'A' newmap
let list_of_map = CharMap.bindings newmap

type date = { month : int; day : int }

module Date = struct
  type t = date

  let compare x y = (x.month * 31) + x.day - (y.month * 31) + y.day
end

module DateMap = Map.Make (Date)

type calendar = string DateMap.t

let my_cal =
  DateMap.(
    empty
    |> add { month = 3; day = 14 } "pi day"
    |> add { month = 2; day = 27 } "birthday")

let print_cal cal =
  DateMap.iter (fun x y -> Printf.printf "%d/%d: %s\n" x.month x.day y)

let is_for (map : string CharMap.t) : string CharMap.t =
  CharMap.mapi (fun ch str -> Printf.sprintf "%c is for %s" ch str) map

let first_after cal date =
  DateMap.find_first (fun k -> Date.compare k date > 0) cal |> snd

module CSet = Set.Make (struct
  type t = string

  let compare s1 s2 =
    String.compare (String.lowercase_ascii s1) (String.lowercase_ascii s2)
end)

module type ToString = sig
  type t

  val to_string : t -> string
end

module Print (M : ToString) = struct
  let print v = print_string (M.to_string v)
end

module Int : ToString = struct
  type t = int

  let to_string = string_of_int
end

module PrintInt = Print (Int)

module MyString : ToString = struct
  type t = string

  let to_string s = s
end

module PrintString = Print (MyString)
