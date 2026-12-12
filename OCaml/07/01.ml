module type Promise = sig
  type 'a state = Pending | Fulfilled of 'a | Rejected of exn
  type 'a promise
  type 'a resolver

  val make : unit -> 'a promise * 'a resolver
  (** [make ()] is a new promise and resolver. The promise is pending. *)

  val return : 'a -> 'a promise
  (** [return x] is a new promise that is already fulfilled with value [x]. *)

  val state : 'a promise -> 'a state
  (** [state p] is the state of the promise *)

  val resolve : 'a resolver -> 'a -> unit
  (** [resolve r x] fulfills the promise [p] associated with [r] with value [x],
      meaning that [state p] will become [Fulfilled x]. Requires: [p] is
      pending. *)

  val reject : 'a resolver -> exn -> unit
  (** [reject r x] rejects the promise [p] associated with [r] with exception
      [x], meaning that [state p] will become [Rejected x]. Requires: [p] is
      pending. *)

  val bind : 'a promise -> ('a -> 'b promise) -> 'b promise
  (** [p >>= c] registers callback [c] with promise [p]. When the promise is
      fulfilled, the callback will be run on the promises's contents. If the
      promise is never fulfilled, the callback will never run. *)
end

module Promise : Promise = struct
  type 'a state = Pending | Fulfilled of 'a | Rejected of exn

  (* RI: if [state <> Pending] then [callbacks = []]. *)
  type 'a promise = {
    mutable state : 'a state;
    mutable callbacks : ('a -> unit) list;
  }

  type 'a resolver = 'a promise

  (** [write_once p s] changes the state of [p] to be [s]. If [p] and [s] are
      both pending, that has no effect. Raises: [Invalid_arg] if the state of
      [p] is not pending. *)
  let write_once p s =
    if p.state = Pending then p.state <- s else invalid_arg "cannot write twice"

  let make () =
    let p = { state = Pending; callbacks = [] } in
    (p, p)

  let return x = { state = Fulfilled x; callbacks = [] }
  let state p = p.state

  let reject r x =
    write_once r (Rejected x);
    r.callbacks <- []

  let run_callbacks callbacks x = List.iter (fun f -> f x) callbacks

  let resolve r x =
    write_once r (Fulfilled x);
    let callbacks = r.callbacks in
    r.callbacks <- [];
    run_callbacks callbacks x

  let bind (p : 'a promise) (c : 'a -> 'b promise) : 'b promise =
    match p.state with
    | Fulfilled x -> c x
    | Rejected x -> { state = Rejected x; callbacks = [] }
    | Pending ->
        let bind_promise, bind_resolver = make () in
        let f x : unit =
          let callback_promise = c x in
          match callback_promise.state with
          | Fulfilled x -> resolve bind_resolver x
          | Rejected x -> reject bind_resolver x
          | Pending -> failwith "impossible"
        in
        p.callbacks <- f :: p.callbacks;
        bind_promise
end

let _ =
  let open Promise in
  let p, r = make () in
  let _ =
    bind p (fun i ->
        Printf.printf "%i\n" i;
        return ())
  in
  resolve r 42

module MapViaBind = struct
  open Promise

  let map callback input = bind input (fun x -> return (callback x))
end
