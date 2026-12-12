module type RingRep = sig
  type t

  val zero : t
  val one : t
  val ( + ) : t -> t -> t
  val ( ~- ) : t -> t
  val ( * ) : t -> t -> t
  val to_string : t -> string
end

module type Ring = sig
  include RingRep

  val of_int : int -> t
end

module type Field = sig
  include Ring

  val ( / ) : t -> t -> t
end

module MakeRing (R : RingRep) : Ring with type t = R.t = struct
  include R

  let rec of_int = function
    | 0 -> zero
    | 1 -> one
    | n when n < 0 -> ~-(of_int (Stdlib.( ~- ) n))
    | n ->
        let half = of_int (n / 2) in
        let doubled = half + half in
        if n mod 2 = 0 then doubled else doubled + one
end

module IntRingRep = struct
  type t = int

  let zero = 0
  let one = 1
  let ( + ) = Stdlib.( + )
  let ( ~- ) = Stdlib.( ~- )
  let ( * ) = Stdlib.( * )
  let to_string = string_of_int
end

module IntRing : Ring = MakeRing (IntRingRep)

module IntField : Field = struct
  include MakeRing (IntRingRep)

  let ( / ) = Stdlib.( / )
end

module FloatRingRep = struct
  type t = float

  let zero = 0.
  let one = 1.
  let ( + ) = ( +. )
  let ( ~- ) = ( ~-. )
  let ( * ) = ( *. )
  let to_string = string_of_float
end

module FloatRing : Ring = MakeRing (FloatRingRep)

module FloatField : Field = struct
  include MakeRing (FloatRingRep)

  let ( / ) = ( /. )
end

module MakeRational (R : Ring) : Field = struct
  module RationalRingRep = struct
    type t = R.t * R.t

    let zero = (R.zero, R.one)
    let one = (R.one, R.one)
    let ( + ) (a, b) (c, d) = R.((a * d) + (c * b), b * d)
    let ( ~- ) (a, b) = (R.( ~- ) a, b)
    let ( * ) (a, b) (c, d) = R.(a * c, b * d)
    let to_string (a, b) = R.to_string a ^ "/" ^ R.to_string b
  end

  include MakeRing (RationalRingRep)

  let ( / ) (a, b) (c, d) = R.(a * d, b * c)
end

module IntRational = MakeRational (IntRing)
module FloatRational = MakeRational (FloatRing)
