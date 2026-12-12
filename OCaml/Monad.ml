module type Monad = sig
  type 'a t

  val return : 'a -> 'a t
  val ( >>= ) : 'a t -> ('a -> 'b t) -> 'b t
end

let bind (x : int option) (op : int -> int option) : int option =
  match x with None -> None | Some x -> op x

let ( >>= ) = bind
let return (x : int) : int option = Some x

let ( + ) x y =
  x >>= fun a ->
  y >>= fun b -> return (Stdlib.( + ) a b)

let ( - ) x y =
  x >>= fun a ->
  y >>= fun b -> return (Stdlib.( - ) a b)

let ( * ) x y =
  x >>= fun a ->
  y >>= fun b -> return (Stdlib.( * ) a b)

let ( / ) x y =
  x >>= fun a ->
  y >>= fun b -> if b = 0 then None else return (Stdlib.( / ) a b)

(** 这句话应该被解析为：
    - 从 x 中取出并提取值 a
    - 从 y 中取出并提取值 b
    - 用新的 a， b 组合并构造一个返回值 *)

module Maybe : Monad = struct
  type 'a t = 'a option

  let return x = Some x
  let ( >>= ) m f = match m with None -> None | Some x -> f x
end

let ( + ) = Stdlib.( + )
let ( - ) = Stdlib.( - )
let ( * ) = Stdlib.( * )
let ( / ) = Stdlib.( / )
let inc x = x + 1
let dec x = x - 1
let inc_log x = (x + 1, Printf.sprintf "Called inc on %i; " x)
let dec_log x = (x - 1, Printf.sprintf "Called dec on %i; " x)
let ( >> ) f g x = x |> f |> g
let id = inc >> dec

module Writer : Monad = struct
  type 'a t = 'a * string

  let return x = (x, "")

  let ( >>= ) m f =
    let x, s1 = m in
    let y, s2 = f x in
    (y, s1 ^ s2)
end
