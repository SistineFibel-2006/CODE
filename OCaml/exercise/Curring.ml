let add' (x, y) = x + y

let add x y = x + y

let add'' t = fst t + snd t

let curry f x y = f (x, y)
let uncurry f (x, y) = f x y

let uncadd = uncurry add
let cadd = curry add'

