# A guide to `std::optional`, `emplace` and object lifetime

**This is an AI-generated document**

This guide covers a common problem: a class needs to own an object, but that object can't be
built when the class is constructed, because its constructor needs information that only
arrives later. It explains how members are initialized, how
[`std::optional`](https://en.cppreference.com/w/cpp/utility/optional) works, how `emplace`
builds an object in place, and how to tie an object's lifetime to a "start / stop" session.
The examples are deliberately generic.

Throughout, `Connection` stands for a class with no default constructor:

```cpp
class Connection {
public:
    explicit Connection(std::string host, int port);   // the only constructor
    ~Connection();                                     // closes the connection
    Connection(const Connection&) = delete;            // not copyable
};
```

## 1. How members get initialized

Every member is constructed **before the constructor body runs**, in the order the members are
**declared in the class** (not the order you list them in the initializer list). It's
destroyed in the reverse order, after the destructor body runs.

There are three places a member can get its initial value:

```cpp
class Client {
    int retries = 3;          // (1) default member initializer
    Connection conn;
public:
    Client(std::string host)
        : conn(host, 443)     // (2) member initializer list
    {
        retries = 5;          // (3) assignment in the body: NOT initialization
    }
};
```

1. **A default member initializer** (`= 3` or `{3}` next to the declaration) is used when the
   constructor doesn't say otherwise.
2. **The member initializer list** (after the `:`) is where you pass constructor arguments.
3. **The constructor body** only *assigns*. By the time it runs, every member already exists.

That third point is why a member with **no default constructor** must appear in the
initializer list (or have a default member initializer). Otherwise the compiler has nothing to
construct it with before the body runs, and you get an error like *"constructor for 'Client'
must explicitly initialize the member 'conn' which does not have a default constructor"*.

So what if the constructor arguments **aren't known yet** when `Client` is built? For example,
the host only arrives when someone calls `client.start("example.com")`. A plain `Connection`
member can't express "not built yet". That's what `std::optional` is for.

## 2. `std::optional<T>`: a slot that may be empty

`std::optional<T>` (`#include <optional>`) holds **either a `T` or nothing.** Think of it as a
box with room for exactly one `T`, plus a flag saying whether the box is full.

- **The storage is inside the optional itself.** There's no heap allocation; the space for the
  `T` is reserved in place.
- **An empty optional has constructed nothing.** `T`'s constructor hasn't run, so `T` doesn't
  need a default constructor.
- **A default-constructed optional is empty**, so a `std::optional<Connection>` member needs no
  entry in the initializer list.

### The basic API

| Operation | What it does |
|---|---|
| `std::optional<T> o;` or `o = std::nullopt;` | Empty |
| `o.has_value()`, or `if (o)` | Is there a value? |
| `*o`, `o->member` | Access the value. **Undefined behavior if empty.** |
| `o.value()` | Access the value. **Throws** `std::bad_optional_access` if empty. |
| `o.value_or(fallback)` | The value, or `fallback` if empty (returns a copy) |
| `o.emplace(args...)` | Construct a `T` in place from `args` (section 3) |
| `o.reset()` | Destroy the contained `T` (if any); now empty |

```cpp
std::optional<int> port;            // empty
if (!port) { /* not set yet */ }
port = 8080;                        // now holds 8080
int p = port.value_or(80);          // 8080
port.reset();                       // empty again
```

`std::optional` is also a common **return type** for "this might not produce a result". A
function that looks something up can return `std::optional<Item>` instead of using a sentinel
value or an out-parameter. Some libraries return optional ports, devices or handles for exactly
this reason.

## 3. `emplace`: building the object inside the optional

There are two ways to put a `Connection` into an optional:

```cpp
std::optional<Connection> conn;

conn = Connection{"example.com", 443};   // (a) build a temporary, then move it in
conn.emplace("example.com", 443);        // (b) build it directly inside the optional
```

**(a) Assignment** creates a temporary `Connection`, then moves it into the optional's storage,
then destroys the temporary. That requires `Connection` to be **movable**. Even when it is
movable, you've created two objects to end up with one.

**(b) `emplace`** forwards its arguments straight to `Connection`'s constructor, which runs
**directly inside the optional's storage**. No temporary is made, and `Connection` doesn't need
to be copyable or movable at all. This is called **in-place construction**, and many containers
offer it (`std::vector::emplace_back`, `std::map::emplace`).

What `emplace` does, step by step:

1. **If the optional already holds a value, that value is destroyed first** (its destructor
   runs).
2. A new `T` is constructed in place from the arguments.
3. It returns a reference to the new object.

So **calling `emplace` again is how you re-initialize** an object with new constructor
arguments. You don't need a "reset this object's settings" method on `T`. You throw the old one
away and build a fresh one in the same storage.

If the constructor throws, the optional is left **empty**: the old value is already gone, and
the new one was never finished.

To build the value when the optional itself is created, use the `std::in_place` tag:

```cpp
std::optional<Connection> conn{std::in_place, "example.com", 443};
```

## 4. The session pattern: lifetime tied to start and stop

Put sections 1 to 3 together, and you get a clean way to model something that exists **only
between "start" and "stop"**:

| Moment | Optional's state | What happens to the object |
|---|---|---|
| Owner constructed | empty | nothing built yet |
| `start(...)` | `emplace(args)` | built with arguments known only now |
| while running | holds a value | the object does its work |
| `stop()` | `reset()` | destructor runs and cleans up (closes, releases) |
| `start(...)` again | `emplace(new args)` | a fresh object; nothing left over from last time |
| Owner destroyed | (whatever it was) | if still running, the optional's destructor destroys the object |

The design rests on [RAII](https://en.cppreference.com/w/cpp/language/raii): the contained
object's **destructor** does its cleanup, so "reset the optional" and "shut it down" are the
same operation. You never end up with an object that is half-configured, or one that was closed
but is still sitting around.

It also gives you a free "is it running?" check: `has_value()`.

Things to decide in a design like this:

- **What if `start` is called twice?** `emplace` will quietly destroy the running object and
  build a new one. That may be fine, or you may prefer to reject the second call. Decide on
  purpose.
- **Is `stop` safe when nothing is running?** `reset()` on an empty optional does nothing, so
  it is safe by default.
- **Does anything hold a reference or pointer to the contained object?** After `reset()` or
  another `emplace`, those references dangle. Get the object fresh through the optional each
  time you need it, instead of caching a pointer to it.
- **Does another thread use the contained object?** Destroying an object while another thread
  is inside one of its functions is a data race. If the object runs callbacks on its own thread,
  its destructor usually stops them before returning, but check the library's documentation for
  that guarantee.

## 5. Alternatives, and when to pick them

| Approach | How it works | Pros | Cons |
|---|---|---|---|
| **`std::optional<T>`** | In-place storage plus a flag | No heap allocation; value semantics; works with non-movable `T` | `T` must be a complete type in the header; the space is reserved even when empty |
| **`std::unique_ptr<T>`** with `std::make_unique` | Owns a heap-allocated `T` | Works with an incomplete (forward-declared) type; works with polymorphism (`unique_ptr<Base>` holding a `Derived`); moving the owner is cheap | A heap allocation; pointer semantics (`nullptr` checks) |
| **Plain member plus move-assignment** | `member = T{newArgs};` | No extra wrapper | `T` needs a default (or "empty") state *and* move-assignment |
| **Two-phase init** | Default-construct `T`, then call `t.init(args)` | Familiar from C APIs | Objects can exist in an unusable "not initialized" state, so every method must check for it |

Rule of thumb: **reach for `std::optional` when "maybe there's one `T`, owned by me" is the
whole story.** Reach for `unique_ptr` when you also need the heap: polymorphism, keeping a heavy
type out of a header, or a very large `T`.

## 6. Pitfalls

- **`*o` on an empty optional is undefined behavior,** not an exception. Use `value()` while
  you're developing, or check first.
- **`std::optional<T&>` isn't allowed** before C++26. To store an optional reference, use a
  pointer (which can be null) or `std::optional<std::reference_wrapper<T>>`.
- **`std::optional<bool>` and `std::optional<int*>` read confusingly in `if (o)`.** That checks
  whether there's a value, not whether the value is true or non-null.
- **Comparisons work.** `o == std::nullopt` and `o == 5` are both valid. An empty optional
  compares less than any value.
- **Copying an optional copies the `T`**, so `std::optional<T>` is copyable only when `T` is.
  An owner with a `std::optional<NonCopyable>` member becomes non-copyable too.

## 7. Checklist

- [ ] Does the member have no default constructor, or need arguments that only arrive later? That's a reason for `std::optional`.
- [ ] Are you building it with `emplace(args...)` instead of assigning a temporary?
- [ ] Does the contained type's destructor do its cleanup, so that `reset()` is the shutdown step?
- [ ] Have you decided what calling start twice should do?
- [ ] Is no one holding a pointer or reference into the optional across `reset()` or `emplace`?
- [ ] If another thread uses the object, is that thread finished with it before `reset()`?

## References

- cppreference, [`std::optional`](https://en.cppreference.com/w/cpp/utility/optional) and
  [`std::optional::emplace`](https://en.cppreference.com/w/cpp/utility/optional/emplace)
- cppreference, [Constructors and member initializer lists](https://en.cppreference.com/w/cpp/language/constructor):
  initialization order and rules
- cppreference, [RAII](https://en.cppreference.com/w/cpp/language/raii)
- cppreference, [`std::unique_ptr`](https://en.cppreference.com/w/cpp/memory/unique_ptr)
- C++ Core Guidelines, [C.41: A constructor should create a fully initialized object](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#Rc-complete):
  the case against two-phase init
