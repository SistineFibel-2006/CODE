(* mystery operator 1 *)
let ( $ ) f x = f x
let sq n = n * n
(* f $ x ... y -> f (x ... y), f x ... y -> f x  ... y *)

(* mystery operator 2 *)
let ( @@ ) f g x = x |> g |> f

let wk t = (String.length @@ string_of_int) t

(* repeat *)

let rec repeat (f : 'a -> 'a) (n : int) (x : 'a) = 
  let rec re (f1 : 'a -> 'a) (n1 : int) (x1 : 'a) (p1 : int) = 
  if p1 = n1
  then x1
  else re f1 n1 (f1 x1) (p1 + 1)
in re f n x 0

(* product *)
let product_left (xs : int list) = 
  List.fold_left (fun x y -> x * y) 1 xs
let product_right (xs : int list) =
  List.fold_right (fun x y -> x * y) xs 1

(* terse product *)

let product_left' = List.fold_left ( * ) 1

(* sum_cube_odd *)
(* sum_cube_odd_pipeline *)
let rec ( -- ) i j = 
  if i = j - 1
  then []
  else i :: (i + 1) -- j

let map = List.map
let fold = List.fold_left
let filter = List.filter
let sum_cube_odd n = 
  0 -- (n + 1)
  |> filter (fun x -> x mod 2 = 1)
  |> map sq
  |> fold ( + ) 0

(* exists *)

let rec exists_rec (p : 'a -> bool) (xs : 'a list) : bool = match xs with
| [] -> false 
| h :: t -> p h || exists_rec p t

let exists_fold (p : 'a -> bool) xs = 
  fold (fun x y -> x || (p y)) xs

let exists_lib (p : 'a -> bool) xs = 
failwith "TODO"

(* account balance *)
let rec accba_rec m = function
| [] -> m
| h :: t -> accba_rec (m - h) t 

let accba_lft m = 
  fold (fun i x -> i - x) m

let accba_rht m xs =
  List.fold_right (fun i x -> i - x) xs m

(* library uncurried *)
let uncurried_append (l1, l0) = List.append l1 l0
let uncurried_compare (x, y) = Char.compare x y
let uncurried_max (x, y) = Stdlib.max x y

(* map composition *)
let ( << ) f g x = f (g x)
let ( &&& ) p q x = p x && q x
let mapfor2 (f : 'a -> 'a) (g : 'a -> 'a) (xs : 'a list) = begin
  (map f << map g) xs
end

(* more list fun *)
let morethan3 (xs : string list) = 
  filter (fun (s : string) -> String.length s > 3) xs

let plus1f (xs : float list) =
  map (fun x -> x +. 1.0) xs 

let combine2 (strs : string list) (sep : string) : string = match strs with
| [] -> ""
| h :: t ->  List.fold_left (fun x y -> x^sep^y) h t

(* association list keys *)
(* let keys (xs : ('a * 'b) list) : 'a list = begin
  let rec al acc (xs : ('a * 'b) list) = match xs with
  | [] -> [] 
  | h :: t -> al (acc@fst h) t
  in let xx = al [] xs in
  failwith "TODO"
  List.sort Stdlib.compare xx
end *)


(* Exercise: valid matrix *)
type mat = int list list
let rec is_valid_matrix (mat : mat) : bool = match mat with
| [] -> false
| h :: t -> let l = List.length h in
  l > 0 && List.for_all (fun x -> l = List.length x) t


let add_row_vectors xs ys : int list = 
  List.map2 (fun a b -> a + b) xs ys

let addrow_vectors = List.map2 (+)

let matrix_add =
  List.map2 add_row_vectors

let transpose ls =
  let rec transpose' acc = function
    | [] | [] :: _ -> List.rev acc
    | ls -> transpose' (List.map List.hd ls :: acc) (List.map List.tl ls)
  in transpose' [] ls

let dot = List.fold_left2 (fun acc x y -> acc + x * y) 0

let multiply_matrices m1 m2 =
  List.map (fun row -> List.map (dot row) (transpose m2)) m1

