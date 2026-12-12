module Mylist = struct
  type 'a mylist =
    | Nil
    | Cons of 'a * 'a mylist
  let rec map f = function
    | Nil -> Nil
    | Cons (h, t) -> Cons (f h, map f t)
end

module Tree = struct
  type 'a tree =
    | Leaf
    | Node of 'a * 'a tree * 'a tree

  let rec map f = function
    | Leaf -> Leaf
    | Node (v, l, r) -> Node (f v, map f l, map f r)
end

module MyStack = struct
  type 'a stack =
    | Empty
    | Entry of 'a * 'a stack

  let empty = Empty

  let push x s =
    Entry (x, s)

  let peek = function
    | Empty -> failwith "Empty"
    | Entry (x, _) -> x

  let pop = function
    | Empty -> failwith "Empty"
    | Entry (_, s) -> s
end

module ListStack = struct
  type 'a stack = 'a list

  let empty = []

  let push x s = x :: s

  let peek = function
    | [] -> failwith "Empty"
    | x :: _ -> x

  let pop = function
    | [] -> failwith "Empty"
    | _ :: t -> t
end

module ListQueue = struct
  type 'a listqueue = 'a list

  let empty = []

  let enqueue x q = q @ [x]

  let peek = function
    | [] -> None
    | x :: _ -> Some x

  let dequeue = function
    | [] -> None
    | _ :: q -> Some q
end

module TwoListQueue = struct

  type 'a queue = {
      front : 'a list;
      back : 'a list;
    }

  let empty = {
      front = [];
      back = [];
    }

  let peek = function
    | {front = []} -> None
    | {front = x :: _} -> Some x

  let enqueue x = function
    | {front = []} -> {front = [x]; back = []}
    | q -> {q with back = x :: q.back}

  let dequeue x = function
    | {front = []} -> None
    | {front = _ :: []; back} ->
       Some {front = List.rev back; back = []}
    | {front = _ :: t; back} -> Some {front = t; back}

end


let ( >>| ) opt f =
  match opt with
  | None -> None
  | Some x -> Some (f x)


let ( >>= ) opt f =
  match opt with
  | None -> None
  | Some x -> (f x)

module type Fact = sig
  val fact : int -> int
end

module Facts : Fact = struct
  let rec fact = function
    | 1 -> 1
    | x -> x * fact (x - 1)
end

                        (* https://www.youtube.com/watch?v=4yo-04VVzIw&list=PLre5AT9JnKShBOPeuiD9b-I4XROIJhkIU&index=66 *)
