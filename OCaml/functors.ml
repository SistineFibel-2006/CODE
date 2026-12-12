module type X = sig
  val x : int
end

module A : X = struct
  let x = 0
end

module IncX =
  functor (M : X) -> struct
    let x = M.x + 1
  end

                       (* OR you could write in *)
module IncX' (M : X) = struct
  let x = M.x + 1
end

module B = IncX(A)

               (* OR in this way *)

(* it is not required to give module C a type X, because Ocaml will infer that type to X *)
module C = struct
  let x = 100
end

module D = IncX(C)
