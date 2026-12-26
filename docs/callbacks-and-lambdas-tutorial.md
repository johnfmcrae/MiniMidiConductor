# A guide to callbacks, lambdas and inversion of control

**This is an AI-generated document**

This guide covers how to pass behavior around in C++: what a callback is, how lambdas and
`std::function` work, which way data flows when someone else calls your code, and the
*inversion of control* pattern that ties it all together. The examples are deliberately
generic: timers, buttons and downloads.

## 1. What a callback is

A **callback** is a function you hand to someone else, so that *they* can call it later.

Normally you are in charge: you call a function, it runs, it returns a value to you. With a
callback, you give up that control. You say "here's what to do when X happens", and the other
code decides *when* (and on which thread) it runs, and how often.

You use callbacks whenever the timing of an event is decided by something outside your code:

- a user clicks a button
- a network download finishes
- a timer fires
- a device sends data

Your code can't know *when* any of these will happen, so it can't sit in a normal function
waiting for the result. It leaves instructions instead.

## 2. Things you can call

C++ has several kinds of "callable" values:

| Kind | Example | Notes |
|---|---|---|
| Plain function | `void onTick(int n);` | Passed as a function pointer. Can't carry any state with it. |
| Function object (functor) | a class with `operator()` | Can carry state in its members. |
| Lambda | `[](int n) { ... }` | Short syntax for a function object. The compiler writes the class for you. |
| Member function | `&Widget::refresh` | Needs an object to call it on. Usually you wrap it in a lambda instead. |

### `std::function`: one type for all of them

Every lambda has its own unique, unnamed type, so you can't write that type in a function
parameter or a class member. [`std::function`](https://en.cppreference.com/w/cpp/utility/functional/function)
(`#include <functional>`) solves this. It's a wrapper that can hold *any* callable with a given
signature:

```cpp
std::function<void(int)>          f;   // takes an int, returns nothing
std::function<bool(const Event&)> g;   // takes an Event, returns bool
```

The part in angle brackets is the **signature**: the return type, then the parameter types in
parentheses. Whoever holds the `std::function` only knows this signature. It doesn't know or
care whether a free function, a functor or a lambda is inside.

Useful facts:

- An empty `std::function` converts to `false`. Calling an empty one throws
  `std::bad_function_call`, so check it first if it might be empty.
- It **copies** what you put in it. That means the callable must be copyable. A lambda that
  holds a `std::unique_ptr` can't go in a `std::function`. (C++23 adds
  `std::move_only_function` for that case.)
- It has a small cost: type erasure, and possibly a heap allocation for large captures. That's
  irrelevant for events that happen hundreds of times a second, but worth knowing about.

## 3. Lambdas, taken apart

```cpp
[captures](parameters) -> ReturnType { body }
```

- **captures**: which outside variables the lambda may use (more in section 4)
- **parameters**: same as a normal function's
- **`-> ReturnType`**: optional. Usually the compiler deduces it from the `return` statements.
- **body**: the code

### What the compiler actually makes

A lambda is **shorthand for a class**. This:

```cpp
int step = 5;
auto addStep = [step](int x) { return x + step; };
```

means roughly the same as this:

```cpp
class __SomeUniqueName {
    int step;                                  // the capture becomes a member
public:
    __SomeUniqueName(int s) : step(s) {}
    int operator()(int x) const { return x + step; }
};
auto addStep = __SomeUniqueName{step};
```

That explains the rule you may have run into: **the body of a lambda is a different function
from the one it's written in.** The local variables of the surrounding function aren't in its
scope. The lambda can only use what it was given: its parameters, its captures, and globals or
`static` variables. The compiler error *"variable 'x' cannot be implicitly captured"* (or
*"local variable 'x' is not captured"*) means you used something you didn't hand over.

It also explains why `operator()` is `const` by default: a by-copy capture can't be modified
inside the body unless you mark the lambda `mutable`.

## 4. Captures

| Capture | Meaning |
|---|---|
| `[]` | Nothing. |
| `[x]` | A **copy** of `x`, taken when the lambda is created. |
| `[&x]` | A **reference** to `x`. |
| `[x = expr]` | An init-capture: a new member named `x`, initialized from any expression. For example, `[p = std::move(ptr)]` moves a value in. |
| `[this]` | The `this` **pointer**. Gives access to all the members of the enclosing object. |
| `[*this]` | A **copy** of the entire enclosing object (C++17). |
| `[=]` | Copy whatever the body uses. |
| `[&]` | Reference whatever the body uses. |

### Members and `this`

A lambda written inside a member function **doesn't automatically** see the object's members.
Member access always goes through `this` (`count` really means `this->count`), and `this` is
captured under the same rules as everything else. Capture `[this]` and you can use the members
in the body as usual.

```cpp
class Counter {
    int clicks = 0;
public:
    void attachTo(Button& b) {
        b.setOnClick([this]() { ++clicks; });   // modifies this Counter's member
    }
};
```

Three traps:

1. **`[this]` is a pointer, so the object must outlive the lambda.** If the `Counter` is
   destroyed while the button still holds the lambda, the next click writes to freed memory.
2. **`[*this]` copies the whole object.** The lambda then updates its *own private copy*, and
   the real object never changes. It compiles cleanly and fails silently.
3. **Implicitly capturing `this` through `[=]` is deprecated in C++20.** Write `[=, this]` or
   just `[this]`, so the dependency is visible.

### Copy or reference?

Capturing by reference (`[&x]`, `[&]`) is safe only if the lambda **runs before the variable
goes away**. That's fine for a lambda used immediately, for example as a comparator in
`std::sort`. For a callback that's stored and called *later*, reference captures to local
variables are almost always a bug: the function returns, its locals are destroyed, and the
callback is left holding dangling references.

**Rule of thumb: stored callbacks capture by value, or capture `this` for an object whose
lifetime you control.**

## 5. Data flow: arguments carry the data

This is the part that's easiest to get backwards.

In a normal call, **you** call the function, and its **return value** comes back to you:

```
you  --call-->  function
you  <--return--  function
```

With a callback, the roles flip. Someone else (call it the *source*) calls your function:

```
source  --call(data)-->  your callback
source  <--return--      your callback
```

So:

- **The data reaches you as the callback's arguments.** When the source calls your function,
  the data is delivered. You don't have to fetch it.
- **A return value goes to the source, not to you.** Most callbacks return `void`, because the
  source has no use for a result. Use a return value only when the source asks a question,
  for example "should I keep going?" as a `bool`.
- **The callback's body is where "doing something with the data" happens.** Store it, forward
  it, update state. There's no later step where you "get it out"; the delivery is the event.

This is called a **push** model: data is pushed to you as it arrives. The alternative, **pull**,
means you keep asking "is there anything yet?" (polling). Push is the natural fit for events
whose timing you don't control.

### How to pass the data

| Parameter style | When to use it |
|---|---|
| By value: `void(Event e)` | Small types (a few ints, a small `std::array`). The callback owns its own copy and there are no lifetime questions. |
| By const reference: `void(const Event& e)` | Larger types. Valid only *during* the call; copy anything you want to keep. |
| By rvalue reference: `void(Event&& e)` | The source is giving the data away, so you can move from it. |
| By pointer or non-const reference | Avoid for events. It suggests the callee keeps or changes the source's memory, and if it keeps it, that memory may soon be gone. |

A `const T&` parameter also binds to a temporary, so a callback that takes `const Event&` can
still go into a `std::function<void(Event&&)>`.

## 6. Inversion of control

**Inversion of control** (IoC) is the name for the role flip in section 5: instead of your code
calling a library, the library (or framework, or lower layer) calls your code. It's often
summed up as the *Hollywood principle*: "don't call us, we'll call you."

### Registration goes down, calls come up

In a layered program, the two directions are worth keeping separate in your head:

```
          Registration (setup, once)        Invocation (per event, repeatedly)

 High     App        hands its callback      App's callback runs
 level     |  down                                ^  up
           v                                      |
          Service    hands its own lambda     Service's lambda translates,
           |  down                            then calls the App's callback
           v                                      ^  up
 Low      Library    stores the lambda        Library calls Service's lambda
 level                                            when the event happens
```

- **Registration** flows *down*: each layer hands a callable to the layer below it.
- **Invocation** flows *up*: when the event happens, each layer's callable calls the one above.

Notice that the middle layer **doesn't pass the app's callback straight through.** It hands the
library its *own* lambda, an **adapter**, which converts the library's types to the types the
app wants, and only then calls the app's callback. Adapters at layer boundaries keep a library's
types from leaking up into the rest of your program. If you swap the library, only the adapter
changes.

### Why the dependency direction matters

The lower layer only knows a **signature** (`std::function<void(Reading)>`). It doesn't know
the class above it exists. The higher layer depends on the lower one, never the reverse. So:

- you can test the lower layer with any lambda (a test that just records what it received)
- you can reuse it with a completely different caller
- there are no circular `#include`s or ownership loops

### Relation to the Observer pattern

The [Observer pattern](https://refactoring.guru/design-patterns/observer) is the same idea
generalized: a *subject* keeps a **list** of subscribers and notifies all of them. A single
stored `std::function` is effectively an observer with exactly one subscriber. Start with one;
move to a list (often a `std::vector<std::function<...>>`) only when a second listener actually
appears.

## 7. Callbacks and threads

A callback runs **on whatever thread the source calls it from.** Many libraries (GUI toolkits,
networking, audio and device APIs) call you from their own internal thread. That has
consequences:

- **Any data the callback touches that another thread also touches must be synchronized:** a
  [`std::mutex`](https://en.cppreference.com/w/cpp/thread/mutex) with a `std::lock_guard` for
  containers and compound state, or [`std::atomic`](https://en.cppreference.com/w/cpp/atomic/atomic)
  for single flags and counters.
- **Keep the callback short.** While it runs, the library's thread can't deliver the next event.
  Don't sleep, block on I/O, or do heavy work inside it. Record the event and return.
- **Don't assume the order** of a callback against code on your own thread unless something
  (a lock, an atomic, a join) guarantees it.

## 8. Lifetime: unregister before you go

A stored callback is a promise: "it's safe to call this at any time." Anything it captured by
pointer or reference (including `this`) has to stay alive for as long as the source can call it.

The robust approach is to make "stop calling me" an explicit step: unregister, close, or destroy
the source **before** destroying what the callback points to. Wrapping the source in an object
whose destructor does this (see [RAII](https://en.cppreference.com/w/cpp/language/raii)) makes
the step hard to forget.

## 9. Checklist

- [ ] Does the callback signature say exactly what data is delivered, with a `void` return unless the source needs an answer?
- [ ] Are stored lambdas capturing by value or `[this]`, not by reference to locals?
- [ ] If you capture `this`, is the object guaranteed to outlive the registration?
- [ ] Is there an adapter at each layer boundary, so library types stay in their own layer?
- [ ] Do you know which thread the callback runs on, and is shared data protected?
- [ ] Is the callback short and non-blocking?
- [ ] Is there an explicit "stop calling me" step before teardown?

## References

- cppreference, [Lambda expressions](https://en.cppreference.com/w/cpp/language/lambda): the
  full rules, including the capture table
- cppreference, [`std::function`](https://en.cppreference.com/w/cpp/utility/functional/function)
  and [`std::move_only_function`](https://en.cppreference.com/w/cpp/utility/functional/move_only_function)
- Martin Fowler, [Inversion of Control](https://martinfowler.com/bliki/InversionOfControl.html):
  a short explanation of the idea and where the name comes from
- Refactoring.Guru, [Observer](https://refactoring.guru/design-patterns/observer)
- Arthur O'Dwyer, *Back to Basics: Lambdas from Scratch* (CppCon 2019): builds a lambda up from
  a hand-written class, the same way as section 3
