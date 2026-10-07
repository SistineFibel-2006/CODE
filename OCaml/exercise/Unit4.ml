let rec add1 = function
| [] -> []
| h :: t ->
  let f x = x + 1 in 
  f h :: add1 t

let rec concat_bang = function
| [] -> []
| h :: t ->
  let f x = x ^ "!" in 
  f h :: concat_bang t

let rec map f = function
| [] -> []
| h :: t -> f h :: map f t 

let add1' lst = map (fun x -> x + 1) lst 
let concat_bang' = map (fun x -> x ^ "!")

let rec sum = function
| [] -> 0
| h :: t -> h + sum t 

let rec concat = function
| [] -> ""
| h :: t -> h ^ concat t

let rec combine init op = function
| [] -> init
| h :: t -> op h (combine init op t)

let sum' = combine 0 (fun a b -> a + b)
let concat' = combine "" ( ^ )

let rec fold_right op lst acc = match lst with
| [] -> acc
| h :: t -> op h (fold_right op t acc)

let rec fold_left op acc = function
| [] -> acc 
| h :: t -> fold_left op (op acc h) t

let rec evens = function
| [] -> []
| h :: t -> begin
    if h mod 2 = 0 
    then h :: evens t
    else evens t
  end

let rec odds = function
| [] -> []
| h :: t -> begin
    if h mod 2 = 1
    then h :: odds t
    else odds t
  end

(* let rec filter p = function
| [] -> []
| h :: t -> if p h then h :: filter p t else filter p t *)

(* let evens' = filter (fun x -> x mod 2 = 0)  *)

let rec filter_in p acc = function
| [] -> List.rev acc 
| h :: t -> filter_in p (if p h then h :: acc else acc) t

let rec filter p lst = filter_in p [] lst

let evens' = filter (fun x -> x mod 2 = 0)