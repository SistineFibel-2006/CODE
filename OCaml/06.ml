let next =
  let cnt = ref 0 in
  fun () ->
    cnt := !cnt + 1;
    !cnt

let nn =
  let cnt = ref 0 in
  let wk x () =
    x := !x + 1;
    !x
  in
  wk cnt

type 'a pointer = 'a ref option

let null : 'a pointer = None
let malloc (x : 'a) : 'a pointer = Some (ref x)

exception Segfault

let deref (p : 'a pointer) : 'a =
  match p with None -> raise Segfault | Some x -> !x

let ( ~* ) = deref

let assign (p : 'a pointer) (x : 'a) : unit =
  match p with None -> raise Segfault | Some r -> r := x

let ( =* ) = assign
let fun1 = ref (fun x -> x)
let f1 x = if x = 0 then 1 else x * !fun1 (x - 1)

let () =
  ();
  fun1 := f1

(** Mutable list *)

type 'a node = { next : 'a mlist; value : 'a ref }
and 'a mlist = 'a node option ref

let empty () : 'a mlist = ref None

let insert_first (lst : 'a mlist) (v : 'a) : unit =
  lst := Some { next = ref !lst; value = ref v }

let rec set (lst : 'a mlist) (n : int) (v : 'a) : unit =
  match (!lst, n) with
  | None, _ -> invalid_arg "out_of_bounds"
  | Some { value }, 0 -> value := v
  | Some { next }, _ -> set next (n - 1) v

let rec to_list (lst : 'a mlist) : 'a list =
  match !lst with None -> [] | Some { next; value } -> !value :: to_list next
