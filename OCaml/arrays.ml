type vec = float array

let vec_print v =
  for i = 0 to Array.length v - 1 do
    print_float v.(i);
    print_newline ()
  done

let vec_print' v =
  Array.iter
    (fun x ->
      print_float x;
      print_newline ())
    v

let vec_print'' v = Array.iter (Printf.printf "%F\n") v

let vec_add v1 v2 =
  let len = Array.length v1 in
  let len2 = Array.length v2 in
  if len <> len2 then invalid_arg "different lengths"
  else
    let v3 = Array.make len 0. in
    for i = 0 to len - 1 do
      v3.(i) <- v1.(i) +. v2.(i)
    done;
    v3

let vec_add'' v2 v1 = Array.map2 ( +. ) v1 v2
