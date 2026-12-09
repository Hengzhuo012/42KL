1. Parse and validate arguments

	- Number of coders, burnout time, compile/debug/refactor durations, required compile count, cooldown, and scheduler.
	- Reject invalid integers, negative values, and schedulers other than fifo or edf.
2. Initialize simulation state

	- Store global simulation settings without using a global variable.
	- Allocate an array of coders and one dongle per coder.
	- Initialize coder numbers, compile counts, deadlines, and mutexes.
3. Create coder threads

	- Each coder runs one thread.
	- Its states must alternate:
	`refactoring` → attempt to compile → `compiling` → `debugging` → `refactoring`.
	- Store the last compile start for EDF deadlines.
4. Implement dongle access

	- Protect every dongle with a mutex.
	- Each coder attempts to acquire its left and right dongles.
	- Acquire and release dongles carefully to reduce deadlocks.
	- A released dongle must remain unavailable during the configured cooldown.
5. Implement scheduling

	- Build your own heap/priority queue.
	- FIFO inserts by request arrival order.
	- EDF prioritizes the earliest last_compile_start + time_to_burnout.
	- Use a deterministic coder-number tie-breaker for EDF.
6. Implement synchronization

	- Use mutexes to protect dongles, shared simulation state, and printed logs.
	- Use condition variables for threads waiting for dongles or simulation changes.
	- Always wait using while, not if.
7. Implement the monitor

	- Run a separate thread that regularly checks every coder.
	- Detect a coder that exceeded its burnout deadline.
	- Stop the simulation and print X burned out within 10 ms.
8. Implement compilation counting

	- Increment a coder's count after it begins or completes a compile, according to your internal consistency.
	- Stop once every coder reaches number_of_compiles_required.
	- Notify and join all threads safely.
9. Serialize logging

	- Protect printf/write with a single mutex.
	- Print exactly:
		`timestamp coder_number has taken a dongle`
		`timestamp coder_number is compiling`
		`timestamp coder_number is debugging`
		`timestamp coder_number is refactoring`
		`timestamp coder_number burned out`
10. Clean up

	- Join every thread.
	- Destroy mutexes and condition variables.
	- Free thread arguments and any priority-queue data.
	- Use Makefile rules for NAME, all, clean, fclean, and re.
11. Write the README
	- Include description, instructions, resources, blocking cases handled, and thread synchronization mechanisms.