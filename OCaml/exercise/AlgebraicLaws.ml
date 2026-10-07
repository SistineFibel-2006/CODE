let ( << ) f g x = f (g x)
let ( &&& ) p q x = p x && q x
let id x = x
let guard p f x = 
    if p x then f x else id

let map = List.map
let filter = List.filter
let foldr f z lst = List.fold_right f lst z

