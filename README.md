# Panoramix

> **Epitech Tek2 — Concurrent Programming (C)**  
> A POSIX multithreading and synchronization project solving the classic producer-consumer problem inspired by *Asterix & Obelix*.

---

## Overview

A Gaulish village consists of several **villagers** and a single **druid** sharing a cooking pot of magic potion:
- Each villager runs in its own thread (`pthread`) and needs a serving of magic potion before fighting Romans.
- When the pot is empty, the villager wakes up the druid to refill it and waits until the refill is complete.
- The druid refills the pot up to `nb_refills` times, then goes back to sleep permanently.
- Access to the shared pot and synchronization between villagers and the druid are strictly protected using **POSIX mutexes** and **semaphores** to prevent race conditions and deadlocks.

---

## Build & Usage

### Compile
```bash
make
```

### Run
```bash
./panoramix <nb_villagers> <pot_size> <nb_fights> <nb_refills>
```

All arguments must be strictly positive integers (`> 0`):
- `nb_villagers`: Number of villager threads.
- `pot_size`: Maximum number of servings the cooking pot can hold.
- `nb_fights`: Number of fights each villager must complete.
- `nb_refills`: Maximum number of times the druid can refill the pot.

### Example
```bash
./panoramix 3 5 3 1
```

---

## Project Structure

```text
.
├── include/
│   ├── concurrent.h          # Shared structures, mutexes, semaphores, thread routines
│   ├── parsing/parser.h      # CLI argument validation
│   └── robustness/usage.h    # Usage & error helpers
├── src/
│   ├── main.c
│   ├── concurrent.c
│   ├── parsing/parser.c
│   └── robustness/usage.c
├── Makefile
└── usage.txt
```

---

## Author

**Maëva Arroniz** ([@Maeva2630](https://github.com/Maeva2630))
