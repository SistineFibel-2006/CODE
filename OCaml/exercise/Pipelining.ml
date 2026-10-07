let rec ( -- ) i j =  (* ×ó±ÕÓÒ¿ª *)
    if i > j - 1
    then []
    else i :: (i + 1 -- j)

let square x = x * x
let sum = List.fold_left ( + ) 0

let sum_of_sq n = 
    0 -- (n + 1)
    |> List.map square
    |> sum

let sumofsq n = 
    sum (List.map square (0 -- (n + 1)))

    