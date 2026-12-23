# A short guide to `<chrono>` and sleeping

**This is an AI-generated guide**

This guide covers the parts of `std::chrono` and `std::this_thread` you need for timing work:
measuring elapsed time, converting units, and sleeping until a moment. The examples are
deliberately generic.

## 1. Three types to know

| Type | What it is | Analogy |
|---|---|---|
| **clock** | A source of "now" (`steady_clock`, `system_clock`, `high_resolution_clock`) | A wall clock |
| **`time_point<Clock, Duration>`** | A specific moment, measured on one clock | "3:15 pm" |
| **`duration<Rep, Period>`** | An amount of time, with units | "20 minutes" |

Most chrono bugs come from mixing up the last two. A **time point is a place on a timeline**,
and a **duration is a distance between two places**.

```cpp
#include <chrono>
using namespace std::chrono;

steady_clock::time_point t = steady_clock::now();   // a moment
milliseconds d{250};                                // an amount of time
```

### Which clock?

- **`steady_clock`**: never jumps backwards and isn't affected by the user changing the system
  time or by NTP adjustments. **Use this for measuring intervals and scheduling.**
- **`system_clock`**: the real calendar time. It can jump. Use it for timestamps people read
  ("recorded at 14:02").
- **`high_resolution_clock`**: usually just an alias for one of the other two. It's best avoided,
  because you don't know which one you get.

## 2. Arithmetic: what you can combine

The type system enforces timeline logic for you:

| Expression | Result | Makes sense? |
|---|---|---|
| `time_point - time_point` | `duration` | Yes: the distance between two moments |
| `time_point + duration` | `time_point` | Yes: "a moment, 5 s later" |
| `time_point - duration` | `time_point` | Yes |
| `duration + duration` | `duration` | Yes |
| `duration * number` | `duration` | Yes: "3 × 20 minutes" |
| `duration / duration` | plain number | Yes: "how many 20-minute blocks fit in an hour?" |
| `time_point + time_point` | **compile error** | No: "3 pm + 4 pm" is meaningless |

```cpp
auto start   = steady_clock::now();
do_some_work();
auto elapsed = steady_clock::now() - start;   // duration
auto later   = start + seconds{5};            // time_point
```

When the compiler rejects something, it's usually telling you that you mixed up a moment and an
amount of time.

## 3. Units and conversions

A duration stores a **count** and a **unit** (the `Period`, a compile-time ratio of seconds).
`milliseconds{5}` is "count 5, unit 1/1000 s".

The standard aliases are `nanoseconds`, `microseconds`, `milliseconds`, `seconds`, `minutes` and
`hours`. With `using namespace std::chrono_literals;` you can also write `5ms`, `250us`, `2s`.

### Lossless conversions are implicit

If the conversion can't lose information, chrono just does it:

```cpp
milliseconds ms{5};
microseconds us = ms;      // us.count() == 5000. No manual "* 1000"!
```

### Lossy conversions need `duration_cast`

Going from finer to coarser units truncates, so chrono makes you say so explicitly:

```cpp
microseconds us{5208};
milliseconds ms = duration_cast<milliseconds>(us);   // 5 ms (the .208 is dropped)
```

C++17 also has `floor`, `ceil` and `round`, if truncation toward zero isn't what you want.

### Fractional durations

The `Rep` (count type) doesn't have to be an integer. A `double` rep lets you hold exact
fractional amounts:

```cpp
duration<double, std::milli> fracMs{5.208};       // 5.208 ms, nothing lost
auto asMicro = duration_cast<microseconds>(fracMs); // 5208 us, when you need an integer type
```

Converting **into** a floating-point duration is always implicit, because it's considered
lossless.

### Pitfall: don't do unit math by hand

If you write `* 1000` or `/ 1000` on a duration, stop and check. Multiplying a duration by 1000
doesn't convert it. It makes it **1000 times longer**:

```cpp
milliseconds ms{5};
auto wrong = ms * 1000;            // milliseconds{5000}: five SECONDS
microseconds right = ms;           // microseconds{5000}: five milliseconds
```

Let the type system do conversions. The arithmetic operators are for actually scaling time.

## 4. `.count()` and `time_since_epoch()`: escape hatches

- **`d.count()`** strips the units and gives you a bare number. Once you call it, chrono can no
  longer check your units. Call it only at the edges: printing, or handing a number to an API
  that doesn't speak chrono.
- **`tp.time_since_epoch()`** turns a time point into a duration measured from the clock's
  epoch. For `steady_clock` the epoch is arbitrary (often system boot), so the value isn't
  meaningful by itself. You rarely need it: if you hold on to `time_point`s, subtraction gives
  you durations directly.

Rule of thumb: **store time points as `time_point`s and amounts as `duration`s.** If you're
storing a "start time" as a duration or a raw integer, you've probably given up type safety you
will want back later.

`time_point_cast` is the time-point version of `duration_cast`. It changes the precision of a
time point but keeps it a time point.

```cpp
auto now   = steady_clock::now();
auto nowMs = time_point_cast<milliseconds>(now);   // still a time_point, ms precision
```

## 5. Sleeping: `sleep_for` vs `sleep_until`

`#include <thread>`, then:

| Function | Argument | Meaning |
|---|---|---|
| `std::this_thread::sleep_for(d)` | a **duration** | "Sleep for about this long, starting now" |
| `std::this_thread::sleep_until(tp)` | a **time point** | "Sleep until this moment" |

```cpp
std::this_thread::sleep_for(milliseconds{100});

auto wakeAt = steady_clock::now() + seconds{2};
std::this_thread::sleep_until(wakeAt);
```

If you pass a duration to `sleep_until`, you get an error like *"could not match
'chrono::time_point' against 'duration'"*. The function wants a moment, not an amount of time.

### Why `sleep_until` is better for repeating schedules

Both functions can wake **late** (never early, by more than a rounding error), because the OS
scheduler decides when your thread runs again. The difference is what happens to that lateness:

- With **`sleep_for`** in a loop, each sleep starts from whenever the last one happened to end.
  Lateness **adds up**: after many iterations the schedule has drifted.
- With **`sleep_until`**, each target moment is computed from a fixed reference point, not from
  when you woke up. A late wake-up only affects that one iteration, and the next target is still
  in the right place. Lateness **doesn't add up**.

So for anything periodic, the idea is: keep one fixed reference `time_point`, work out each
target as "reference + some multiple of the period", and `sleep_until` it.

If the target time has already passed, `sleep_until` returns immediately. That's useful for
catching up after a stall, but if your target never moves forward, your loop becomes a busy-wait.

### How precise is sleeping?

You can typically expect tens to a few hundred microseconds of wake-up latency on a desktop OS
when it's lightly loaded, and worse under load. That's fine at millisecond scale. For
sub-millisecond precision, the common technique is a **hybrid wait**: `sleep_until` a little
before the target, then spin on `steady_clock::now()` for the last stretch.

## 6. Printing durations

C++20 adds `operator<<` and `std::format` support for durations, which print with their unit
suffix (for example `5208us`). On older standards, convert explicitly and print `.count()`:

```cpp
auto elapsed = steady_clock::now() - start;
std::cout << duration_cast<microseconds>(elapsed).count() << " us\n";
```

## 7. Quick checklist

- [ ] Using `steady_clock` for intervals and scheduling?
- [ ] Moments stored as `time_point`, amounts as `duration`?
- [ ] No manual `* 1000` / `/ 1000` on durations?
- [ ] `.count()` only at the edges (printing, non-chrono APIs)?
- [ ] `sleep_until` with a time point for anything periodic?
- [ ] Fractional periods kept in a `double`-rep duration, not truncated early?

## References

- cppreference, [Date and time library](https://en.cppreference.com/w/cpp/chrono): the full API
- cppreference, [`std::chrono::duration`](https://en.cppreference.com/w/cpp/chrono/duration) and
  [`std::chrono::time_point`](https://en.cppreference.com/w/cpp/chrono/time_point)
- cppreference, [`std::this_thread::sleep_until`](https://en.cppreference.com/w/cpp/thread/sleep_until)
- Howard Hinnant (chrono's designer), [*A `<chrono>` Tutorial*, CppCon 2016](https://www.youtube.com/watch?v=P32hvk8b13M):
  the best single explanation of why the types are designed this way
