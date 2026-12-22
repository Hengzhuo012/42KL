# Codexion implementation plan

The original checklist items are grouped below by implementation dependencies. Some requirements span groups; this is intentional so thread, resource, and shutdown behavior can be integrated without duplicating logic.

## 1. Foundation — original items 1–2 (complete)

- Parse coder count, burnout time, compile/debug/refactor durations, required compile count, dongle cooldown, and scheduler.
- Reject invalid integers, negative values, and schedulers other than `fifo` or `edf`.
- Store settings in the simulation object without using a global variable.
- Allocate the coder array and one dongle per coder.
- Initialize coder numbers, compile counts, initial deadlines, and dongle mutexes.

## 2. Thread model and shared control — original items 3 and 6

- Give every coder one worker thread. Keep the worker entry point separate from the coordinator that creates and joins workers.
- Make the coder's simulation context available to its worker.
- Model exactly the three activities in the subject: refactoring, compiling, and debugging.
- After refactoring, attempt to acquire dongles. Waiting for dongles is synchronization, not another coder phase or log event.
- Define shared stop/error handling so workers can be stopped and joined safely, including after partial thread creation.
- Decide which mutex protects each shared field and resource before workers access them.

## 3. Dongle acquisition and scheduling — original items 4–6

- Protect each dongle with a mutex and grant a coder both required dongles as one request.
- Handle the one-coder case, where left and right refer to the same dongle, without locking it twice.
- Release dongles after compiling, but keep each unavailable for its configured cooldown.
- Build a custom heap/priority queue for requests: FIFO serves arrival order; EDF serves the earliest `last_compile_start + time_to_burnout`.
- Break EDF ties deterministically by coder number.
- Use condition variables for resource waits and simulation changes. Always wait in a `while` loop and wake waiters when resources become available or the simulation stops.

Implement scheduling, acquisition, and condition-variable waits together: they jointly decide who gets a dongle and when a waiting worker wakes.

## 4. Worker lifecycle, counting, and logging — original items 3 and 8–9

- Connect the worker loop to the resource manager: refactor, attempt acquisition, compile only after a grant, release resources, debug, and repeat.
- Set `last_compile_start` when compilation actually begins.
- Choose whether a compile counts when it begins or completes, then apply that choice consistently. Keep per-coder counts as well as the shared total.
- Stop normally when every coder reaches `number_of_compiles_required`; also stop if a coder burns out.
- Use one logging mutex so output from different threads cannot interleave. Print exactly:
  - `timestamp coder_number has taken a dongle`
  - `timestamp coder_number is compiling`
  - `timestamp coder_number is debugging`
  - `timestamp coder_number is refactoring`
  - `timestamp coder_number burned out`
- Do not add a waiting phase or waiting log message.

## 5. Monitor, shutdown, and cleanup — original items 6–8 and 10

- Run a separate monitor thread that regularly checks every coder's burnout deadline.
- Use the simulation start time before a coder's first compile, then `last_compile_start` for later deadlines.
- On burnout, stop the simulation and print the burnout event within 10 ms.
- Wake workers blocked on condition variables when stopping.
- Join every coder and monitor thread before destroying shared resources. On partial thread-creation failure, stop and join every thread that did start.
- Destroy initialized mutexes and condition variables; free thread arguments and priority-queue storage.
- Keep the Makefile targets `NAME`, `all`, `clean`, `fclean`, and `re`.

Treat cleanup as part of each phase: every initialized resource needs a safe cleanup path if a later initialization or thread creation fails.

## 6. Verification and documentation — original item 11

- Build with `-Wall -Wextra -Werror -pthread` and run Norminette.
- Test one coder (same dongle on both sides), multiple coders, FIFO/EDF contention, cooldown, normal completion, burnout, and shutdown.
- Write the README with the project description, instructions, resources, blocking cases handled, and synchronization mechanisms used.
