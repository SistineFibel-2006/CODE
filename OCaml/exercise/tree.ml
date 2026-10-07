type 'a tree = 
| Leaf 
| Node of 'a * 'a tree * 'a tree

let rec size = function
| Leaf -> 0
| Node (_, l, r) -> 1 + size l + size r

let rec depth = function
| Leaf -> 0
| Node (_, l, r) -> max (depth l + 1) (depth r + 1)

let t = Node (0, 
    Node (1, Leaf, Leaf),
    Node (2, Leaf, Node(3, Leaf, Leaf)) )

let rec map f = function
| Leaf -> Leaf 
| Node (v, l, r) -> Node (f v, map f l, map f r)

let add1 t = map succ t

let rec fold acc f = function
| Leaf -> acc 
| Node (v, l, r) -> f v (fold acc f l) (fold acc f r)

let sum = fold 0 (fun x y z -> x + y + z)

let size' = fold 0 (fun x l r -> 1 + l + r)
let depth' = fold 0 (fun x l r -> 1 + max l r)
let preorder t = fold [] (fun v l r -> [v] @ l @ r) t
