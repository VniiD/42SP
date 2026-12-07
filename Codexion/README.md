*This project has been created as part of the 42 curriculum by vde-alme.*

# Description

`codexion` is a POSIX threads simulation of coders competing for two USB dongles in a circular table. Coders compile, debug, and refactor until every coder reaches the required number of completed compilations or a coder burns out.

# Instructions

Compile the project with:

```sh
make
```

Run the simulation with:

```sh
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug time_to_refactor number_of_compiles_required dongle_cooldown scheduler
```

The scheduler must be `fifo`, `edf`, or `lifo`. `lifo` is provided for the
recode demonstration; it grants the most recent waiting request first.

```sh
./codexion 5 800 200 200 200 5 100 fifo
```

Clean build products with `make clean`, and remove the executable with `make fclean`.

# Resources

- POSIX threads documentation: https://pubs.opengroup.org/onlinepubs/9699919799/
- Linux `pthread_mutex`, `pthread_cond`, and timing documentation
- 42 Codexion subject
- Heap algorithms and earliest-deadline-first scheduling references

AI was used to help structure the implementation, identify synchronization issues, and prepare tests and documentation. All generated code was reviewed and adapted by the author.

# Blocking cases handled

- **Deadlock prevention:** Dongles are always requested in ascending dongle index order, so no circular wait chain is formed.
- **Mutual exclusion:** Every dongle is protected by a dedicated `pthread_mutex_t`.
- **Fair arbitration:** One custom binary heap per dongle implements FIFO or EDF requests; EDF uses deadline ties broken by coder ID and arrival.
- **Starvation prevention:** The EDF policy grants requests by the earliest burnout deadline, and FIFO grants waiting requests in arrival order.
- **Cooldown handling:** A released dongle remains unavailable until `dongle_cooldown` milliseconds have elapsed.
- **Precise burnout detection:** A separate monitor thread periodically checks every coder's compile deadline.
- **Log serialization:** A dedicated log mutex protects every printed state message.
- **Simulation termination:** Shared stop state is protected by a mutex and wakes blocked coder threads.
- **Single-coder case:** A single coder uses exactly one dongle and cannot duplicate shared resources.

# Thread synchronization mechanisms

- `pthread_mutex_t` on each dongle protects availability, cooldown state, and the per-dongle priority heap.
- `pthread_cond_t` on each dongle wakes waiters when a dongle becomes available or leaves cooldown.
- `pthread_cond_wait` wakes requesters when a dongle is released or cooldown availability changes.
- A custom event heap is used instead of a standard library priority queue.
- `pthread_mutex_t state_mutex` protects `stop`, burnout state, compile counts, compile starts, and all-coder completion detection.
- `pthread_mutex_t log_mutex` ensures that timestamped state messages are never interleaved.
- The monitor broadcasts stop state by signaling all dongle condition variables, allowing waiting coder threads to exit.
