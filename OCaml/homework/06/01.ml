type stu = { name : string; mutable gpa : float }

let a = { name = "alice"; gpa = 3.7 }
let () = a.gpa <- 4.0
let inc = ref (fun x -> x + 1)
let v = ref 0
let () = v := !inc 3109
let ( +:= ) (x : int ref) (y : int) : unit = x := y

type vector = float array

let norm (v : vector) : float =
  Array.fold_left (fun x y -> x +. y) 0. (Array.map (fun x -> x *. x) v) |> sqrt

let normalize v =
  let n = norm v in
  Array.iteri (fun i x -> v.(i) <- x /. n) v

let norm' v =
  let x = ref 0. in
  for i = 0 to Array.length v - 1 do
    x := !x +. (v.(i) ** 2.)
  done;
  sqrt !x

let init_matrix (n : int) (m : int) (f : int -> int -> 'a) : 'a array array =
  let a = Array.make_matrix n m (f 0 0) in
  for i = 0 to n - 1 do
    for j = 0 to m - 1 do
      a.(i).(j) <- f i j
    done
  done;
  a
