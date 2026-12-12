(* Mutable singly-linked lists *)

type 'a node = { value : 'a; mutable next : 'a node option }
type 'a mlist = { mutable first : 'a node option }

let create_node v = { next = None; value = v }
let singleton v = { first = Some (create_node v) }

let insert_first lst v =
  match lst.first with
  | None -> lst.first <- Some (create_node v)
  | x ->
      let newf = create_node v in
      newf.next <- x;
      lst.first <- Some newf

let empty () = { first = None }
